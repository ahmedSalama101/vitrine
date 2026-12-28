// VITRINE example: "Ember No. 3", a candle that burns down.
// Every surface is a parametric patch evaluated in C++. No textures, no imported
// meshes, no generated images: the renderer receives geometry only.
// The wax sleeve, its melted rim and the wick share one travel axis, so progress
// burns the candle into its brass dish and uncovers the printed core.
#include "engine/vitrine.hpp"
using vitrine::V;
using vitrine::pi;
using vitrine::tau;
using vitrine::smoothstep;

namespace {

const double BURN = -0.240;  // the wax sleeve sinks into the beaker as it burns
const double OFF = 0.330;   // drop the floor so the camera orbits the candle's middle
double up(double y) { return y - OFF; }

// A lathe: closed in u, open only at the two v ends, so no pole collapses.
V lathe(double u, double v, double y0, double y1, double r0, double r1, double n, double bulge) {
    double a = u * tau, t = v;
    double r = (r0 + (r1 - r0) * t) * (1.0 + bulge * sin(pi * t));
    return V{r * cos(a), up(y0 + (y1 - y0) * t), -r * sin(a)};
}

// A profile of (radius, height) knots, walked along v: one surface for a whole
// turned form, inside floor to outer base, without any seam between patches.
V turned(double u, double v, const double (*k)[2], int n) {
    double a = u * tau;
    double f = v * (n - 1), i = floor(f), t = f - i;
    int k0 = (int)i, k1 = k0 + 1 < n ? k0 + 1 : n - 1;
    double r = k[k0][0] + (k[k1][0] - k[k0][0]) * t;
    double y = k[k0][1] + (k[k1][1] - k[k0][1]) * t;
    return V{r * cos(a), up(y), -r * sin(a)};
}

// A thin ring band, closed in both directions.
V band(double u, double v, double y0, double y1, double r, double thick) {
    double a = u * tau, t = v;
    double rr = r + thick * sin(pi * t);
    return V{rr * cos(a), up(y0 + (y1 - y0) * t), -rr * sin(a)};
}

}  // namespace

void product(vitrine::Scene& s) {
    // --- brass dish: inner floor, inner wall, rim, outer wall, base. One profile.
    static const double DISH[][2] = {
        {0.020, 0.004}, {0.250, 0.004}, {0.286, 0.012}, {0.300, 0.052}, {0.302, 0.196},
        {0.312, 0.216}, {0.322, 0.238}, {0.318, 0.246}, {0.286, 0.240}, {0.278, 0.216},
        {0.272, 0.060}, {0.230, 0.030}, {0.020, 0.030},
    };
    s.patch("dish", 128, 64, 0xB08A3E, 0.24, 1.0, V{0, up(0.05), 0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return turned(u, v, DISH, 13); });

    // --- wax: the outer sleeve that disappears as it burns.
    s.patch("wax", 140, 60, 0xF0E4C6, 0.48, 0.0, V{0, up(0.22), 0}, V{0, BURN, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return lathe(u, v, 0.220, 0.620, 0.214, 0.208, 2.1, 0.006); });
    // Melted rim: the wax top, dished in the middle the way a burning candle sits.
    s.patch("rim", 140, 18, 0xF4EBD8, 0.42, 0.0, V{0, up(0.22), 0}, V{0, BURN, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) {
                double a = u * tau, t = v;
                double r = 0.208 * (0.055 + 0.945 * t);
                double y = 0.620 - 0.092 * (1.0 - t * t) - 0.012 * cos(7.0 * a) * (1.0 - t);
                return V{r * cos(a), up(y), -r * sin(a)};
            });
    // Melted lip: the ring of wax that has run and set again at the edge. It is
    // darker than the sleeve and sits a hair below the rim, which is what makes the
    // top of a burnt candle read as burnt instead of cut.
    s.patch("rim-melt", 140, 10, 0xD9C39A, 0.40, 0.0, V{0, up(0.22), 0}, V{0, BURN, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) {
                double a = u * tau, t = v;
                double r = 0.209 - 0.016 * t + 0.0022 * sin(9.0 * a);
                double y = 0.6165 - 0.010 * t - 0.006 * (1.0 - t) * cos(9.0 * a);
                return V{r * cos(a), up(y), -r * sin(a)};
            });
    // Paper label wrapped on the beaker: the second material on the object.
    s.patch("label", 120, 14, 0xE9DFC6, 0.66, 0.0, V{0, up(0.12), 0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return band(u, v, 0.072, 0.184, 0.3025, 0.0016); });
    s.patch("label-rule", 120, 6, 0x2A2320, 0.58, 0.0, V{0, up(0.12), 0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return band(u, v, 0.096, 0.104, 0.3045, 0.0012); });

    // --- wick: travels down with the wax, so it always meets the melted surface.
    s.patch("wick", 24, 20, 0x2A2320, 0.82, 0.0, V{0, up(0.22), 0}, V{0, BURN, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) {
                double a = u * tau, t = v;
                double r = 0.0125 * (1.0 - 0.42 * t);
                double bend = 0.030 * t * t;
                return V{r * cos(a) + bend, up(0.548 + 0.104 * t), -r * sin(a)};
            });

}
