// VITRINE native C++17 CPU renderer.
// Pipeline: parametric mesh -> shadow map -> GGX direct light -> procedural IBL
// (irradiance + prefiltered specular) -> filmic tone map -> supersampled resolve.
// Input: little-endian indexed mesh, camera, exposure, sample factor.
// Output: straight-alpha sRGB RGBA8. Only the lossless PNG container is packed outside.
#define VITRINE_RENDERER
#include "vitrine.hpp"
#include <vector>
#include <algorithm>
#include <cstdint>
#include <cmath>
#include <cstring>

#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif

using namespace vitrine;
using namespace std;

// ---------------------------------------------------------------- primitives
struct Point { double x, y, z; };
struct Pixel { float r, g, b, d; };
struct Material { V color; double rough, metal; };
struct Vert { V p, n; double ao, tint; };
struct Surface { vector<Vert> v; vector<unsigned> idx; Material m; };

static inline double dotd(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline double sat(double x) { return x < 0 ? 0 : (x > 1 ? 1 : x); }
static inline V lerpv(V a, V b, double t) { return a * (1 - t) + b * t; }
static inline V mulv(V a, V b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
static inline V reflectv(V i, V n) { return i - n * (2 * dotd(i, n)); }
static inline V rotatev(V v, V a, double t) { return v * cos(t) + a.cross(v) * sin(t) + a * (dotd(v, a) * (1 - cos(t))); }

// ---------------------------------------------------------------- studio environment
// One procedural studio: gradient dome, broad fill, key softbox, rim strip.
// Everything is analytic, so the environment is identical on every run and machine.
static const V KEY = V{-0.62, 0.95, 0.55}.unit();
static const V FILL = V{0.55, 0.30, 0.85}.unit();
static const V RIM = V{0.88, 0.34, -0.42}.unit();

static inline V envRadiance(V d) {
    // Contrast, not brightness, is what makes a metal read as metal: a bright band
    // just above the horizon, a large soft overhead box, and a dark floor with a
    // hard-ish horizon line. A flat dome reflects as a flat tint, which is exactly
    // what a metal looks like when it has nothing to reflect.
    V zenith{0.26, 0.31, 0.42}, horizon{0.92, 0.92, 0.90}, ground{0.045, 0.043, 0.040};
    V c;
    if (d.y >= 0) {
        c = lerpv(horizon, zenith, pow(sat(d.y), 0.35));
        c = c + V{0.30, 0.31, 0.33} * pow(sat(1.0 - d.y * 5.0), 5.0);
        c = c + V{0.85, 0.83, 0.79} * (0.75 * pow(sat(d.y), 3.0));
    } else {
        c = lerpv(horizon * 0.42, ground, pow(sat(-d.y), 0.28));
    }
    double kd = sat(dotd(d, KEY));
    c = c + V{1.00, 0.97, 0.92} * (8.0 * pow(kd, 90.0));
    double fd = sat(dotd(d, FILL));
    c = c + V{0.52, 0.60, 0.74} * (1.3 * pow(fd, 3.0));
    double rd = sat(dotd(d, RIM));
    c = c + V{1.00, 0.93, 0.80} * (6.0 * pow(rd, 200.0));
    return c;
}

static inline V dirFromLatLong(double u, double v) {
    double theta = u * tau, phi = v * pi;
    double s = sin(phi);
    return V{s * cos(theta), cos(phi), -s * sin(theta)};
}

// Lat-long environment with a roughness mip chain. Level 0 is sharp; each level
// widens the lobe, which is what a prefiltered specular probe does.
struct Environment {
    static const int EW = 256, EH = 128, LEVELS = 5;
    vector<vector<float>> levels; // [level][y*W + x] * 3
    vector<int> lw, lh;
    vector<float> irradiance;     // 64 x 32 * 3, E for a normal in that direction
    static const int IW = 64, IH = 32;

    Environment() {
        lw.resize(LEVELS); lh.resize(LEVELS);
        for (int l = 0; l < LEVELS; l++) { lw[l] = EW >> l; lh[l] = EH >> l; if (lw[l] < 8) lw[l] = 8; if (lh[l] < 4) lh[l] = 4; }
        levels.resize(LEVELS);
        levels[0].resize(EW * EH * 3);
        for (int y = 0; y < EH; y++) for (int x = 0; x < EW; x++) {
            V d = dirFromLatLong((x + 0.5) / EW, (y + 0.5) / EH);
            V c = envRadiance(d);
            int o = (y * EW + x) * 3;
            levels[0][o] = (float)c.x; levels[0][o + 1] = (float)c.y; levels[0][o + 2] = (float)c.z;
        }
        for (int l = 1; l < LEVELS; l++) buildLevel(l);
        buildIrradiance();
    }

    void buildLevel(int l) {
        int w = lw[l], h = lh[l], pw = lw[l - 1], ph = lh[l - 1];
        const vector<float> &src = levels[l - 1];
        levels[l].assign(w * h * 3, 0.f);
        // 4x4 box downsample, then two separable blur passes: a cheap wide lobe.
        vector<float> tmp(w * h * 3, 0.f);
        for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) {
            float acc[3] = {0, 0, 0}; int n = 0;
            for (int j = 0; j < 2; j++) for (int i = 0; i < 2; i++) {
                int sx = min(pw - 1, x * 2 + i), sy = min(ph - 1, y * 2 + j);
                int o = (sy * pw + sx) * 3;
                acc[0] += src[o]; acc[1] += src[o + 1]; acc[2] += src[o + 2]; n++;
            }
            int o = (y * w + x) * 3;
            tmp[o] = acc[0] / n; tmp[o + 1] = acc[1] / n; tmp[o + 2] = acc[2] / n;
        }
        const float k[5] = {1.f / 16, 4.f / 16, 6.f / 16, 4.f / 16, 1.f / 16};
        vector<float> pass(w * h * 3, 0.f);
        for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) {
            float acc[3] = {0, 0, 0};
            for (int i = -2; i <= 2; i++) {
                int sx = ((x + i) % w + w) % w;
                int o = (y * w + sx) * 3;
                for (int c = 0; c < 3; c++) acc[c] += tmp[o + c] * k[i + 2];
            }
            int o = (y * w + x) * 3;
            for (int c = 0; c < 3; c++) pass[o + c] = acc[c];
        }
        for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) {
            float acc[3] = {0, 0, 0};
            for (int j = -2; j <= 2; j++) {
                int sy = min(h - 1, max(0, y + j));
                int o = (sy * w + x) * 3;
                for (int c = 0; c < 3; c++) acc[c] += pass[o + c] * k[j + 2];
            }
            int o = (y * w + x) * 3;
            for (int c = 0; c < 3; c++) levels[l][o + c] = acc[c];
        }
    }

    // Cosine-weighted irradiance table: diffuse response for any normal.
    void buildIrradiance() {
        const int SW = 32, SH = 16;
        vector<V> src(SW * SH);
        for (int y = 0; y < SH; y++) for (int x = 0; x < SW; x++)
            src[y * SW + x] = envRadiance(dirFromLatLong((x + 0.5) / SW, (y + 0.5) / SH));
        irradiance.assign(IW * IH * 3, 0.f);
        for (int y = 0; y < IH; y++) for (int x = 0; x < IW; x++) {
            V n = dirFromLatLong((x + 0.5) / IW, (y + 0.5) / IH);
            V sum{0, 0, 0}; double wsum = 0;
            for (int sy = 0; sy < SH; sy++) {
                double phi = (sy + 0.5) / SH * pi;
                double dw = sin(phi) * (pi / SH) * (tau / SW);
                for (int sx = 0; sx < SW; sx++) {
                    V d = dirFromLatLong((sx + 0.5) / SW, (sy + 0.5) / SH);
                    double c = dotd(n, d);
                    if (c <= 0) continue;
                    sum = sum + src[sy * SW + sx] * (c * dw);
                    wsum += c * dw;
                }
            }
            V e = wsum > 0 ? sum * (1.0 / wsum) * pi : V{0, 0, 0};
            int o = (y * IW + x) * 3;
            irradiance[o] = (float)e.x; irradiance[o + 1] = (float)e.y; irradiance[o + 2] = (float)e.z;
        }
    }

    V sampleLevel(int l, V d) const {
        int w = lw[l], h = lh[l];
        double u = atan2(-d.z, d.x) / tau; if (u < 0) u += 1;
        double v = acos(max(-1.0, min(1.0, d.y))) / pi;
        double fx = u * w - 0.5, fy = v * h - 0.5;
        int x0 = (int)floor(fx), y0 = (int)floor(fy);
        double tx = fx - x0, ty = fy - y0;
        V c{0, 0, 0};
        for (int j = 0; j < 2; j++) for (int i = 0; i < 2; i++) {
            int sx = ((x0 + i) % w + w) % w;
            int sy = max(0, min(h - 1, y0 + j));
            int o = (sy * w + sx) * 3;
            double wgt = (i ? tx : 1 - tx) * (j ? ty : 1 - ty);
            c = c + V{levels[l][o], levels[l][o + 1], levels[l][o + 2]} * wgt;
        }
        return c;
    }

    V specular(V d, double rough) const {
        double f = sat(rough) * (LEVELS - 1);
        int l0 = (int)floor(f); if (l0 >= LEVELS - 1) l0 = LEVELS - 2;
        double t = f - l0;
        return lerpv(sampleLevel(l0, d), sampleLevel(l0 + 1, d), t);
    }

    V irradianceAt(V n) const {
        double u = atan2(-n.z, n.x) / tau; if (u < 0) u += 1;
        double v = acos(max(-1.0, min(1.0, n.y))) / pi;
        double fx = u * IW - 0.5, fy = v * IH - 0.5;
        int x0 = (int)floor(fx), y0 = (int)floor(fy);
        double tx = fx - x0, ty = fy - y0;
        V c{0, 0, 0};
        for (int j = 0; j < 2; j++) for (int i = 0; i < 2; i++) {
            int sx = ((x0 + i) % IW + IW) % IW;
            int sy = max(0, min(IH - 1, y0 + j));
            int o = (sy * IW + sx) * 3;
            double wgt = (i ? tx : 1 - tx) * (j ? ty : 1 - ty);
            c = c + V{irradiance[o], irradiance[o + 1], irradiance[o + 2]} * wgt;
        }
        return c;
    }
};

// ---------------------------------------------------------------- BRDF
static inline double distributionGGX(double NoH, double a) {
    double a2 = a * a, d = NoH * NoH * (a2 - 1) + 1;
    return a2 / (pi * d * d + 1e-12);
}
static inline double geometrySmith(double NoV, double NoL, double a) {
    double k = a * 0.5;
    return (NoV / (NoV * (1 - k) + k)) * (NoL / (NoL * (1 - k) + k));
}
static inline V fresnelSchlick(V f0, double u) {
    double m = pow(1 - sat(u), 5);
    return f0 + (V{1, 1, 1} - f0) * m;
}
// Split-sum environment BRDF, Karis' analytic fit. No lookup texture needed.
static inline void envBRDF(double NoV, double rough, double &scale, double &bias) {
    const double c0x = -1, c0y = -0.0275, c0z = -0.572, c0w = 0.022;
    const double c1x = 1, c1y = 0.0425, c1z = 1.04, c1w = -0.04;
    double rx = rough * c0x + c1x, ry = rough * c0y + c1y, rz = rough * c0z + c1z, rw = rough * c0w + c1w;
    double a004 = min(rx * rx, exp2(-9.28 * NoV)) * rx + ry;
    scale = -1.04 * a004 + rz;
    bias = 1.04 * a004 + rw;
}

// Filmic tone map (ACES fitted, Narkowicz) then sRGB transfer.
static inline double aces(double x) {
    const double a = 2.51, b = 0.03, c = 2.43, d = 0.59, e = 0.14;
    return sat((x * (a * x + b)) / (x * (c * x + d) + e));
}
static inline double srgb(double c) {
    c = sat(c);
    return c <= 0.0031308 ? 12.92 * c : 1.055 * pow(c, 1 / 2.4) - 0.055;
}
static const double BAYER[4][4] = {{0, 8, 2, 10}, {12, 4, 14, 6}, {3, 11, 1, 9}, {15, 7, 13, 5}};

// ---------------------------------------------------------------- rasteriser
template <class Draw>
static void triangle(Point a, Point b, Point c, int W, int H, Draw draw) {
    double bx = b.x - a.x, by = b.y - a.y, cx = c.x - a.x, cy = c.y - a.y, det = bx * cy - by * cx;
    if (fabs(det) < 1e-12) return;
    int x0 = max(0, (int)floor(min({a.x, b.x, c.x}))), x1 = min(W - 1, (int)ceil(max({a.x, b.x, c.x})));
    int y0 = max(0, (int)floor(min({a.y, b.y, c.y}))), y1 = min(H - 1, (int)ceil(max({a.y, b.y, c.y})));
    for (int y = y0; y <= y1; ++y) for (int x = x0; x <= x1; ++x) {
        double dx = x + .5 - a.x, dy = y + .5 - a.y;
        double v = (dx * cy - dy * cx) / det, w = (bx * dy - by * dx) / det, u = 1 - v - w;
        if (u >= -1e-8 && v >= -1e-8 && w >= -1e-8) draw(y * W + x, u, v, w);
    }
}

// ---------------------------------------------------------------- input
template <typename T> static T get() { T x; if (fread(&x, sizeof x, 1, stdin) != 1) exit(3); return x; }
static float f32() { return get<float>(); }
static V readV() { return {f32(), f32(), f32()}; }

int main() {
#ifdef _WIN32
    _setmode(_fileno(stdin), _O_BINARY); _setmode(_fileno(stdout), _O_BINARY);
#endif
    unsigned outW = get<unsigned>(), outH = get<unsigned>(), N = get<unsigned>();
    if (!outW || !outH || outW > 4096 || outH > 4096 || N < 1 || N > 100000) return 3;
    double yaw = f32(), pitch = f32(), dist = f32(), exposure = f32();
    if (!(exposure > 0) || exposure > 16) exposure = 1.0;
    unsigned samples = get<unsigned>();
    if (samples < 1) samples = 1; if (samples > 3) samples = 3;

    int W = int(outW) * int(samples), H = int(outH) * int(samples);
    if (W > 8192 || H > 8192) return 3;

    V eye{0, 0, dist};
    auto orbit = [&](V x) { return rotatev(rotatev(x, {0, 1, 0}, yaw), {1, 0, 0}, pitch); };

    vector<Surface> scene(N);
    double extent = 0.01;
    for (auto &m : scene) {
        unsigned n = get<unsigned>(), q = get<unsigned>(), c = get<unsigned>();
        if (n < 3 || n > 5000000 || q % 3 || q > 30000000) return 3;
        m.m.rough = f32(); m.m.metal = f32();
        if (m.m.rough < 0) m.m.rough = 0; if (m.m.rough > 1) m.m.rough = 1;
        if (m.m.metal < 0) m.m.metal = 0; if (m.m.metal > 1) m.m.metal = 1;
        auto linear = [](unsigned x) { return pow((x & 255) / 255., 2.2); };
        m.m.color = {linear(c >> 16), linear(c >> 8), linear(c)};
        V pivot = readV(), travel = readV(), axis = readV();
        double angle = f32(), t = f32();
        m.v.resize(n); m.idx.resize(q);
        for (auto &w : m.v) {
            w.p = orbit(rotatev(readV() - pivot, axis, angle * t) + pivot + travel * t);
            w.n = orbit(rotatev(readV(), axis, angle * t));
            extent = max(extent, sqrt(dotd(w.p, w.p)));
            if (w.p.z >= dist - .1) { fprintf(stderr, "Increase camera distance\n"); return 4; }
        }
        for (auto &w : m.v) { w.ao = f32(); w.tint = f32(); }
        for (auto &i : m.idx) { i = get<unsigned>(); if (i >= n) return 3; }
    }

    Environment env;

    // ---- shadow map from the key light
    const int SM = 2048;
    V axisX = V{0, 1, 0}.cross(KEY).unit(), up = KEY.cross(axisX);
    double lightScale = 0.48 * SM / extent;
    vector<float> shadowMap(size_t(SM) * SM, -1e30f);
    auto lightPoint = [&](V p) { return Point{SM * .5 + lightScale * dotd(p, axisX), SM * .5 + lightScale * dotd(p, up), dotd(p, KEY)}; };
    for (auto &m : scene) for (size_t j = 0; j < m.idx.size(); j += 3) {
        auto a = lightPoint(m.v[m.idx[j]].p), b = lightPoint(m.v[m.idx[j + 1]].p), c = lightPoint(m.v[m.idx[j + 2]].p);
        triangle(a, b, c, SM, SM, [&](int i, double u, double v, double w) {
            float z = float(u * a.z + v * b.z + w * c.z);
            if (z > shadowMap[i]) shadowMap[i] = z;
        });
    }
    const double texelWorld = 1.0 / lightScale;
    auto visibility = [&](V p, V n, double NoL) {
        Point q = lightPoint(p + n * (texelWorld * 2.0));
        double bias = texelWorld * (0.9 + 2.4 * (1 - NoL));
        int lit = 0, total = 0;
        for (int j = -1; j <= 2; ++j) for (int i = -1; i <= 2; ++i) {
            int x = int(q.x) + i, y = int(q.y) + j;
            total++;
            if (x < 0 || x >= SM || y < 0 || y >= SM || shadowMap[size_t(y) * SM + x] < q.z + bias) lit++;
        }
        return double(lit) / total;
    };

    // ---- shading
    const double KEY_INTENSITY = 3.1, FILL_INTENSITY = 0.55;
    auto shade = [&](V p, V n, const Material &m, double ao, double tint) -> V {
        V v = (eye - p).unit();
        if (dotd(n, v) < 0) n = n * -1;
        double NoV = max(1e-4, dotd(n, v));
        V f0 = lerpv(V{0.045, 0.045, 0.045}, m.color, m.metal);
        double a = max(0.045, m.rough * m.rough);
        // Two extra highlight lobes, added on top of the physical BRDF: a tight
        // gloss on the direct reflection and a wide one on the silhouette. They are
        // an art choice, not a physical model, and they are what makes metal read as
        // metal at catalogue size. The weight follows the material, because a fixed
        // weight whitens pale matte surfaces: full on metal, near zero on matte
        // non-metal, moderate on glaze and glass.
        double sharp = (1 - m.rough) * (1 - m.rough);
        double metalRamp = sat((m.metal - 0.2) / 0.3);
        double glaze = sat((0.45 - m.rough) / 0.30) * 0.55 * (1 - metalRamp);
        double lobeW = max(metalRamp, glaze);
        if (m.metal < 0.2 && m.rough > 0.45) lobeW = 0.01;
        lobeW *= 0.075;


        // direct key light with soft shadow
        double NoL = sat(dotd(n, KEY));
        V direct{0, 0, 0};
        if (NoL > 0) {
            double vis = visibility(p, n, NoL);
            V h = (v + KEY).unit();
            double NoH = sat(dotd(n, h)), VoH = sat(dotd(v, h));
            V F = fresnelSchlick(f0, VoH);
            double D = distributionGGX(NoH, a), G = geometrySmith(NoV, NoL, a);
            V spec = F * (D * G / (4 * NoV * NoL + 1e-6));
            V kd = (V{1, 1, 1} - F) * (1 - m.metal);
            double gloss = pow(NoH, 4.0 + 112.0 * sharp) * 5.0;
            direct = (mulv(kd, m.color) * (1 / pi) + spec) * (NoL * vis * KEY_INTENSITY)
                     + V{gloss, gloss, gloss} * (lobeW * NoL * vis);
        }
        // broad fill light, no shadow: keeps the dark side readable
        double NoF = sat(dotd(n, FILL));
        V fill = m.color * ((1 - m.metal) * NoF * FILL_INTENSITY / pi);

        // image based lighting
        V r = reflectv(v * -1, n);
        V irr = env.irradianceAt(n);
        V diffuseIBL = mulv(m.color * (1 - m.metal), irr * (1 / pi));
        double scale, bias;
        envBRDF(NoV, m.rough, scale, bias);
        V pre = env.specular(r, m.rough);
        V specIBL = mulv(pre, f0 * scale + V{bias, bias, bias});

        double edge = pow(1.0 - NoV, 3.0 + 46.0 * sharp) * 2.25;
        V rim = mulv(f0 * 0.5 + V{0.5, 0.5, 0.5}, V{edge, edge, edge}) * (lobeW * 0.9);
        V c = direct + fill + (diffuseIBL + specIBL) * ao + rim * ao;
        return c * (tint > 0 ? tint : 1.0);
    };

    // ---- main pass
    vector<Pixel> pixels(size_t(W) * H);
    auto project = [&](V p) { double z = 1 / (dist - p.z); return Point{W * .5 + 1.3 * H * p.x * z, H * .5 - 1.3 * H * p.y * z, z}; };
    for (auto &m : scene) for (size_t j = 0; j < m.idx.size(); j += 3) {
        const auto &A = m.v[m.idx[j]], &B = m.v[m.idx[j + 1]], &C = m.v[m.idx[j + 2]];
        auto a = project(A.p), b = project(B.p), c = project(C.p);
        triangle(a, b, c, W, H, [&](int i, double u, double v, double w) {
            u *= a.z; v *= b.z; w *= c.z; double z = u + v + w;
            if (z <= pixels[i].d) return;
            u /= z; v /= z; w /= z;
            V p = A.p * u + B.p * v + C.p * w, n = A.n * u + B.n * v + C.n * w;
            if (dotd(n, n) < 1e-16) n = A.n;
            V col = shade(p, n.unit(), m.m, A.ao * u + B.ao * v + C.ao * w, A.tint * u + B.tint * v + C.tint * w);
            pixels[i] = {float(col.x), float(col.y), float(col.z), float(z)};
        });
    }

    // ---- resolve: tone map, sRGB, ordered dither, box filter
    int covered = 0;
    vector<unsigned char> row(size_t(outW) * 4);
    for (unsigned y = 0; y < outH; ++y) {
        for (unsigned x = 0; x < outW; ++x) {
            double r = 0, g = 0, b = 0; int hits = 0;
            for (unsigned j = 0; j < samples; ++j) for (unsigned i = 0; i < samples; ++i) {
                const Pixel &p = pixels[size_t(y * samples + j) * W + (x * samples + i)];
                if (p.d > 0) { r += p.r; g += p.g; b += p.b; hits++; }
            }
            size_t o = size_t(x) * 4;
            if (!hits) { row[o] = row[o + 1] = row[o + 2] = row[o + 3] = 0; continue; }
            double dither = (BAYER[y & 3][x & 3] / 16.0 - 0.5) / 255.0;
            const double LIFT = 0.030, WARM = 0.020;
            const double shadowTint[3] = {0.92, 0.97, 1.04};
            const double warmTint[3] = {1.00, 0.34, -0.62};
            int chan = 0;
            auto enc = [&](double c) {
                double t = aces(c / hits * exposure);
                t = t + LIFT * (1 - t) * (1 - t) * shadowTint[chan];
                t = t + WARM * t * t * warmTint[chan];
                chan = (chan + 1) % 3;
                c = srgb(t) + dither;
                int q = int(0.5 + 255 * sat(c));
                return (unsigned char)min(255, max(0, q));
            };
            row[o] = enc(r); row[o + 1] = enc(g); row[o + 2] = enc(b);
            row[o + 3] = (unsigned char)int(0.5 + 255.0 * hits / (samples * samples));
            ++covered;
        }
        if (fwrite(row.data(), 1, row.size(), stdout) != row.size()) return 6;
    }
    return covered ? 0 : 5;
}
