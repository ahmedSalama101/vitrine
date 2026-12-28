// VITRINE example: "Cartesian", a lounge chair that assembles itself.
// Every surface is a parametric patch evaluated in C++. No textures, no imported
// meshes, no generated images: the renderer receives geometry only.
// Each part carries its own travel and turn, so progress walks the chair from a
// loose exploded stack into its joints.
#include "engine/vitrine.hpp"
using vitrine::V;
using vitrine::pi;
using vitrine::tau;
using vitrine::smoothstep;

namespace {

// The chair is modelled floor-up, then centred on the origin so the camera orbits
// the middle of the object rather than its feet.
const double FLOOR = 0.0;
const double OFF = 0.47;   // drop the floor to -0.47 so the camera orbits the chair's middle
double up(double y) { return y - OFF; }

// Rounded-rectangle cross-section. n = 2 is an ellipse, n = 4 a soft box.
double sq(double x, double n) {
    double s = x < 0 ? -1.0 : 1.0;
    return s * pow(fabs(x), 2.0 / n);
}

// Ends close over the first few percent of the loft: a rounded rectangle keeps its
// corners instead of tapering into an ellipse, and no end collapses to a pole.
double ends(double t) {
    double a = smoothstep(0.0, 0.055, t), b = smoothstep(1.0, 0.945, t);
    return 0.07 + 0.93 * sqrt(a * b);
}

// A panel lofted along X: rounded ends, rounded edges, optional pillow crown.
V panel(double u, double v, double x0, double x1, double hy, double hz,
         double yc, double zc, double tilt, double n, double crown) {
    double a = u * tau, t = v, e = ends(t);
    double X = x0 + (x1 - x0) * t;
    double Y = hy * e * sq(sin(a), n) + crown * e * (1.0 - sq(cos(a), 2.0));
    double Z = hz * e * sq(cos(a), n);
    double c = cos(tilt), s = sin(tilt);
    return V{X, yc + Y * c - Z * s, zc + Y * s + Z * c};
}

// A turned leg: circular section tapering from the floor to the seat.
V leg(double u, double v, double x0, double z0, double x1, double z1,
      double y0, double y1, double r0, double r1) {
    double a = u * tau, t = v;
    double r = r1 + (r0 - r1) * pow(1.0 - t, 1.7);
    return V{x0 + (x1 - x0) * t + r * cos(a), y0 + (y1 - y0) * t, z0 + (z1 - z0) * t - r * sin(a)};
}

// A thin round rail between two points.
V rail(double u, double v, V p, V q, double r) {
    double a = u * tau, t = v;
    V d = q - p;
    V u1 = d.unit();
    V n1 = u1.cross(V{0, 1, 0}).unit();
    V n2 = n1.cross(u1);
    return p + d * t + (n1 * cos(a) + n2 * sin(a)) * r;
}

}  // namespace

void product(vitrine::Scene& s) {
    // --- frame: warm walnut, satin. Seat and back are the two large planes.
    s.patch("seat", 132, 46, 0x6B4423, 0.50, 0.0, V{0, up(0.44), 0}, V{0, 0.0, 0.0}, V{1, 0, 0}, 0.0,
            [](double u, double v) { return panel(u, v, -0.31, 0.31, 0.030, 0.265, up(0.44), 0.0, 0.0, 4.2, 0.0); });

    s.patch("back", 132, 44, 0x6B4423, 0.50, 0.0, V{0, up(0.72), -0.255}, V{0, 0.26, -0.34}, V{1, 0, 0}, 0.14,
            [](double u, double v) { return panel(u, v, -0.30, 0.30, 0.235, 0.024, up(0.72), -0.258, -0.13, 4.2, 0.0); });

    // --- upholstery: oxblood leather, semi-gloss, pillowed.
    s.patch("cushion", 120, 42, 0x5A1E22, 0.33, 0.0, V{0, up(0.505), 0}, V{0, 0.34, 0.0}, V{1, 0, 0}, 0.0,
            [](double u, double v) { return panel(u, v, -0.275, 0.275, 0.048, 0.238, up(0.505), 0.012, 0.0, 3.0, 0.020); });

    s.patch("pad", 120, 40, 0x5A1E22, 0.33, 0.0, V{0, up(0.705), -0.21}, V{0, 0.52, -0.10}, V{1, 0, 0}, 0.14,
            [](double u, double v) { return panel(u, v, -0.265, 0.265, 0.195, 0.042, up(0.705), -0.212, -0.13, 3.0, 0.018); });

    // --- legs: brushed steel, splayed. One patch each so the assembly reads.
    struct L { const char* id; double x0, z0, x1, z1, tx, tz; };
    const L legs[4] = {
        {"leg-a", -0.245, 0.215, -0.285, 0.262, -0.52, 0.52},
        {"leg-b",  0.245, 0.215,  0.285, 0.262,  0.52, 0.52},
        {"leg-c", -0.245, -0.225, -0.285, -0.282, -0.52, -0.52},
        {"leg-d",  0.245, -0.225,  0.285, -0.282,  0.52, -0.52},
    };
    for (const L& l : legs)
        s.patch(l.id, 56, 34, 0x8E9499, 0.24, 0.95, V{l.x0, up(0.23), l.z0}, V{l.tx * 0.16, -0.30, l.tz * 0.16}, V{0, 1, 0}, 0.0,
                [l](double u, double v) {
                    return leg(u, v, l.x1, l.z1, l.x0, l.z0, up(0.0), up(0.452), 0.0245, 0.0185);
                });

    // --- stretchers: the rails that lock the frame.
    s.patch("rail-a", 44, 26, 0x8E9499, 0.24, 0.95, V{0, up(0.165), 0.24}, V{0, -0.62, 0.0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return rail(u, v, V{-0.268, up(0.165), 0.240}, V{0.268, up(0.165), 0.240}, 0.0125); });
    s.patch("rail-b", 44, 26, 0x8E9499, 0.24, 0.95, V{0, up(0.165), -0.26}, V{0, -0.62, 0.0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return rail(u, v, V{-0.268, up(0.165), -0.262}, V{0.268, up(0.165), -0.262}, 0.0125); });
    s.patch("rail-c", 44, 26, 0x8E9499, 0.24, 0.95, V{-0.27, up(0.13), 0}, V{-0.55, -0.50, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return rail(u, v, V{-0.272, up(0.13), -0.248}, V{-0.272, up(0.13), 0.248}, 0.0125); });
    s.patch("rail-d", 44, 26, 0x8E9499, 0.24, 0.95, V{0.27, up(0.13), 0}, V{0.55, -0.50, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return rail(u, v, V{0.272, up(0.13), -0.248}, V{0.272, up(0.13), 0.248}, 0.0125); });

    // --- brass: four ferrules at the floor, one badge on the back panel.
    struct F { const char* id; double x, z; };
    const F feet[4] = {{"ferrule-a", -0.288, 0.265}, {"ferrule-b", 0.288, 0.265},
                       {"ferrule-c", -0.288, -0.285}, {"ferrule-d", 0.288, -0.285}};
    for (const F& f : feet)
        s.patch(f.id, 36, 12, 0xB08A3E, 0.16, 1.0, V{f.x, up(0.03), f.z}, V{0, -0.80, 0}, V{0, 1, 0}, 0.0,
                [f](double u, double v) {
                    double a = u * tau, t = v;
                    double r = 0.0235 - 0.0022 * t;
                    return V{f.x + r * cos(a), up(0.002 + 0.058 * t), f.z - r * sin(a)};
                });

    s.patch("badge", 36, 14, 0xB08A3E, 0.16, 1.0, V{0, up(0.50), -0.28}, V{0, 0.36, -0.42}, V{1, 0, 0}, 0.14,
            [](double u, double v) {
                double a = u * tau, t = v;
                double r = 0.034 * ends(t);
                return V{-0.075 + 0.15 * t, up(0.50) + r * sin(a), -0.232 + r * cos(a) * 0.35};
            });
}
