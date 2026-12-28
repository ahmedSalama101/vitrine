// VITRINE example: "Lattice", a solitaire whose setting opens.
// Every surface is a parametric patch evaluated in C++. No textures, no imported
// meshes, no generated images: the renderer receives geometry only.
// Progress lifts the stone out of its four claws, so the crown and the pavilion
// can both be read. A second cut ships in the same scene as a nested stone.
#include "engine/vitrine.hpp"
using vitrine::V;
using vitrine::pi;
using vitrine::tau;
using vitrine::smoothstep;

namespace {

const double LIFT = 0.085;   // how far the stone rises when the setting opens

// A faceted cone: flat facets around u, walked from a girdle radius to a tip.
// The radius follows a regular polygon in polar form, so the surface stays
// continuous in u and every facet is planar.
double poly(double a, int sides) {
    double k = tau / sides;
    double off = a - (floor(a / k) + 0.5) * k;
    return cos(k * 0.5) / cos(off);
}
V facet(double u, double v, double y0, double y1, double r0, double r1, int sides) {
    double a = u * tau;
    double t = v;
    double r = (r0 + (r1 - r0) * t) * poly(a, sides);
    return V{r * cos(a), y0 + (y1 - y0) * t, -r * sin(a)};
}

// A torus standing in the X-Y plane: the band of the ring.
V band(double u, double v, double R, double r) {
    double a = u * tau, b = v * tau;
    double rr = R + r * cos(b);
    return V{rr * cos(a), rr * sin(a), r * sin(b)};
}

// A lathe around Y, closed in u.
V lathe(double u, double v, double y0, double y1, double r0, double r1) {
    double a = u * tau, t = v;
    double r = r0 + (r1 - r0) * t;
    return V{r * cos(a), y0 + (y1 - y0) * t, -r * sin(a)};
}

}  // namespace

void product(vitrine::Scene& s) {
    // --- platinum band: a plain court profile, mirror polish.
    s.patch("band", 160, 40, 0xC9CDD2, 0.09, 1.0, V{0, 0, 0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return band(u, v, 0.235, 0.0295); });

    // --- bezel: the seat the stone sits in, satin on the inside.
    s.patch("bezel", 96, 24, 0xC9CDD2, 0.16, 1.0, V{0, 0.235, 0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return lathe(u, v, 0.252, 0.286, 0.092, 0.070); });
    s.patch("seat", 96, 10, 0x8E9298, 0.58, 1.0, V{0, 0.235, 0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return lathe(u, v, 0.248, 0.254, 0.076, 0.070); });

    // --- four claws: each turns outward as the setting opens.
    for (int i = 0; i < 4; i++) {
        double a = i * pi / 2 + pi / 4;
        char* id = (char*)(i == 0 ? "claw-a" : i == 1 ? "claw-b" : i == 2 ? "claw-c" : "claw-d");
        double px = 0.070 * cos(a), pz = -0.070 * sin(a);
        s.patch(id, 20, 18, 0xC9CDD2, 0.10, 1.0, V{px, 0.288, pz}, V{px * 0.30, 0.010, pz * 0.30},
                V{-sin(a), 0, -cos(a)}, 0.26,
                [a](double u, double v) {
                    double t = u * tau, k = v;
                    double r = 0.0105 * (1.0 - 0.45 * k);
                    double base = 0.286;
                    return V{(0.070 - 0.006 * k) * cos(a) + r * cos(t),
                             base + 0.052 * k,
                             -(0.070 - 0.006 * k) * sin(a) - r * sin(t)};
                });
    }

    // --- the round brilliant: crown above the girdle, pavilion below it.
    s.patch("gem-brilliant", 128, 22, 0x8FB6DE, 0.030, 0.10, V{0, 0.30, 0}, V{0, LIFT, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return facet(u, v, 0.318, 0.352, 0.098, 0.050, 16); });
    s.patch("gem-brilliant-pavilion", 128, 26, 0x7FA8D4, 0.030, 0.10, V{0, 0.30, 0}, V{0, LIFT, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return facet(u, v, 0.318, 0.232, 0.098, 0.010, 16); });
    // Girdle: the thin bright line every cut stone shows edge-on.
    s.patch("gem-girdle", 128, 6, 0xE4EEF8, 0.02, 0.08, V{0, 0.30, 0}, V{0, LIFT, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) {
                double a = u * tau, t = v;
                double r = 0.098 * poly(a, 16);
                return V{r * cos(a), 0.316 + 0.004 * t, -r * sin(a)};
            });

    // --- the second cut, nested inside the first: an emerald step cut, so the
    // same scene can be rendered either way by omitting the brilliant.
    s.patch("gem-emerald", 96, 30, 0x1E7A5A, 0.040, 0.08, V{0, 0.30, 0}, V{0, LIFT, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) {
                double a = u * tau, t = v;
                double r = 0.062 * (1.0 - 0.55 * t) * poly(a, 8);
                return V{r * cos(a) * 1.15, 0.312 + 0.026 * t, -r * sin(a) * 0.85};
            });
    s.patch("gem-emerald-pavilion", 96, 24, 0x166A4C, 0.040, 0.08, V{0, 0.30, 0}, V{0, LIFT, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) {
                double a = u * tau, t = v;
                double r = 0.062 * (1.0 - 0.92 * t) * poly(a, 8);
                return V{r * cos(a) * 1.15, 0.312 - 0.048 * t, -r * sin(a) * 0.85};
            });
}
