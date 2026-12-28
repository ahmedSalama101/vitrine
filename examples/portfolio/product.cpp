// VITRINE example: "Index", a design practice portfolio.
// Every surface is a parametric patch evaluated in C++. No textures, no imported
// meshes, no generated images: the renderer receives geometry only.
// The work is shown as one object: four plates and a sphere that hold together as
// a single sculpture and separate, part by part, as the visitor walks the index.
#include "engine/vitrine.hpp"
using vitrine::V;
using vitrine::pi;
using vitrine::tau;
using vitrine::smoothstep;

namespace {

const double OFF = 0.40;
double up(double y) { return y - OFF; }

// Superellipse power: n = 2 is an ellipse, n = 8 reads as a soft rectangle.
double sq(double x, double n) {
    double s = x < 0 ? -1.0 : 1.0;
    return s * pow(fabs(x), 2.0 / n);
}

// Ends close over the first few percent, so a plate keeps its corners instead of
// tapering into an ellipse and never collapses to a pole.
double ends(double t) {
    double a = smoothstep(0.0, 0.045, t), b = smoothstep(1.0, 0.955, t);
    return 0.86 + 0.14 * sqrt(a * b);
}

// A plate: a soft rectangle in XZ, lofted along Y with rounded ends.
V plate(double u, double v, double cx, double cy, double cz,
        double hx, double hy, double hz, double n, double twist) {
    double a = u * tau + twist, t = v, e = ends(t);
    double X = hx * e * sq(sin(a), n);
    double Z = hz * e * sq(cos(a), n);
    double Y = cy + hy * (2.0 * t - 1.0);
    return V{cx + X, up(Y), cz + Z};
}


// A flat cap that closes a plate. A grid, not a fan: no vertex sits on a pole.
V cap(double u, double v, double cx, double cy, double cz, double hx, double hz) {
    return V{cx + hx * (2.0 * u - 1.0), up(cy), cz + hz * (2.0 * v - 1.0)};
}

// A sphere with a small flat where it meets the plate above it.
V ball(double u, double v, double cx, double cy, double cz, double r) {
    double a = u * tau, phi = (0.030 + 0.940 * v) * pi;
    double s = sin(phi);
    return V{cx + r * s * cos(a), up(cy + r * cos(phi)), cz - r * s * sin(a)};
}

}  // namespace

void product(vitrine::Scene& s) {
    // --- base plate: the floor of the composition, widest and heaviest.
    s.patch("plate-base", 128, 26, 0x2C2C31, 0.62, 0.0, V{0, up(0.10), 0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return plate(u, v, 0.000, 0.100, 0.000, 0.430, 0.055, 0.330, 7.0, 0.0); });

    // --- middle plate: narrower, turned a quarter turn, carries the sphere.
    s.patch("plate-mid", 128, 22, 0xE7E2D8, 0.58, 0.0, V{0, up(0.34), 0}, V{0, 0.150, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return plate(u, v, -0.010, 0.300, 0.010, 0.300, 0.028, 0.260, 5.0, 0.0); });

    // --- upper plate: the thin one, offset so the stack never reads as a wedding cake.
    s.patch("plate-top", 120, 18, 0x3B3B42, 0.54, 0.0, V{0, up(0.61), 0}, V{0, 0.240, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return plate(u, v, 0.060, 0.610, -0.040, 0.235, 0.020, 0.195, 5.0, 0.0); });


    // --- caps: a plate is a lofted band, so each one is closed top and bottom.
    s.patch("cap-base-t", 26, 26, 0x2C2C31, 0.62, 0.0, V{0, up(0.10), 0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return cap(u, v, 0.000, 0.152, 0.000, 0.400, 0.307); });
    s.patch("cap-base-b", 26, 26, 0x2C2C31, 0.62, 0.0, V{0, up(0.10), 0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return cap(u, v, 0.000, 0.048, 0.000, 0.400, 0.307); });
    s.patch("cap-mid-t", 26, 26, 0xE7E2D8, 0.58, 0.0, V{0, up(0.34), 0}, V{0, 0.150, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return cap(u, v, -0.010, 0.326, 0.010, 0.279, 0.242); });
    s.patch("cap-mid-b", 26, 26, 0xE7E2D8, 0.58, 0.0, V{0, up(0.34), 0}, V{0, 0.150, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return cap(u, v, -0.010, 0.274, 0.010, 0.279, 0.242); });
    s.patch("cap-top-t", 26, 26, 0x3B3B42, 0.54, 0.0, V{0, up(0.61), 0}, V{0, 0.240, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return cap(u, v, 0.060, 0.628, -0.040, 0.214, 0.177); });
    s.patch("cap-top-b", 26, 26, 0x3B3B42, 0.54, 0.0, V{0, up(0.61), 0}, V{0, 0.240, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return cap(u, v, 0.060, 0.592, -0.040, 0.214, 0.177); });

    // --- the sphere: the one soft form, sitting in the gap between the plates.
    s.patch("sphere", 96, 48, 0xB4462F, 0.30, 0.0, V{0, up(0.40), 0}, V{0, 0.300, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return ball(u, v, -0.075, 0.462, 0.055, 0.132); });

    // --- a vertical leaf: the page's rule, standing on the base plate.
    s.patch("leaf", 96, 20, 0xE7E2D8, 0.66, 0.0, V{0, up(0.34), 0}, V{0, 0.090, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) {
                double a = u * tau, t = v;
                double e = 0.18 + 0.82 * sqrt(smoothstep(0.0, 0.10, t) * smoothstep(1.0, 0.90, t));
                double X = 0.190 * e * sq(sin(a), 6.0);
                double Z = 0.012 * e * sq(cos(a), 6.0);
                return V{0.235 + X, up(0.150 + 0.290 * t), -0.185 + Z};
            });

    // --- a small cube: the smallest decision in the index, set apart.
    s.patch("cube", 96, 20, 0x2C2C31, 0.48, 0.0, V{0, up(0.34), 0}, V{0, 0.200, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) {
                double a = u * tau, t = v;
                double e = 0.22 + 0.78 * sqrt(smoothstep(0.0, 0.12, t) * smoothstep(1.0, 0.88, t));
                return V{-0.300 + 0.072 * e * sq(sin(a), 8.0), up(0.170 + 0.120 * t),
                         -0.235 + 0.072 * e * sq(cos(a), 8.0)};
            });
}
