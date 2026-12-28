// VITRINE example: "Sections", a construction company's site.
// Every surface is a parametric patch evaluated in C++. No textures, no imported
// meshes, no generated images: the renderer receives geometry only.
// The hero is the company's own method: a concrete frame that arrives floor by
// floor, in order, until the building stands.
#include <string>
#include "engine/vitrine.hpp"
using vitrine::V;
using vitrine::pi;
using vitrine::tau;
using vitrine::smoothstep;

namespace {

const double OFF = 0.80;          // the model is centred on the origin
double up(double y) { return y - OFF; }

double sq(double x, double n) {
    double s = x < 0 ? -1.0 : 1.0;
    return s * pow(fabs(x), 2.0 / n);
}

// Ends close over the first few percent so a member keeps its corners instead of
// tapering into an ellipse. On a column that taper reads as the chamfer a cast
// column has anyway.
double ends(double t) {
    double a = smoothstep(0.0, 0.02, t), b = smoothstep(1.0, 0.98, t);
    return 0.90 + 0.10 * sqrt(a * b);
}

// A rectangular member: a squared cross-section lofted along Y.
V member(double u, double v, double cx, double cy, double cz,
         double hx, double hy, double hz, double n) {
    double a = u * tau, t = v, e = ends(t);
    return V{cx + hx * e * sq(sin(a), n), up(cy + hy * (2.0 * t - 1.0)), cz + hz * e * sq(cos(a), n)};
}

// A flat deck that closes a slab. A grid, not a fan: no vertex sits on a pole.
V deck(double u, double v, double cx, double cy, double cz, double hx, double hz) {
    return V{cx + hx * (2.0 * u - 1.0), up(cy), cz + hz * (2.0 * v - 1.0)};
}

const double FLOOR = 0.255;       // storey height
const int STORIES = 6;
const double PX = 0.395, PZ = 0.285;
const double HX = 0.445, HZ = 0.335;

}  // namespace

void product(vitrine::Scene& s) {
    const unsigned CONCRETE = 0xB6B0A6, STEEL = 0x3D4247, SAFETY = 0xC08A1C, GROUND = 0x8E8A82;

    // --- the site: a pad the building is poured onto.
    s.patch("pad", 120, 10, GROUND, 0.72, 0.0, V{0, up(-0.035), 0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return member(u, v, 0.0, -0.035, 0.0, 0.600, 0.035, 0.455, 8.0); });
    s.patch("pad-deck", 30, 30, GROUND, 0.72, 0.0, V{0, up(-0.035), 0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return deck(u, v, 0.0, 0.000, 0.0, 0.545, 0.413); });

    // --- four columns, poured first, standing the full height. They do not travel:
    // the building is built around them.
    const double cx[2] = {-PX, PX}, cz[2] = {-PZ, PZ};
    for (int i = 0; i < 2; ++i) for (int j = 0; j < 2; ++j) {
        s.patch(("col-" + std::to_string(i * 2 + j)).c_str(), 64, 40, STEEL, 0.42, 0.0,
                V{cx[i], up(FLOOR * STORIES * 0.5), cz[j]}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
                [i, j](double u, double v) {
                    return member(u, v, i ? PX : -PX, FLOOR * STORIES * 0.5, j ? PZ : -PZ,
                                  0.048, FLOOR * STORIES * 0.5, 0.048, 6.0);
                });
    }

    // --- the core: the one painted element, and the thing every floor lands on.
    s.patch("core", 64, 56, SAFETY, 0.55, 0.0, V{-0.255, up(FLOOR * STORIES * 0.5), 0.0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) {
                return member(u, v, -0.255, FLOOR * STORIES * 0.5, 0.0, 0.092, FLOOR * STORIES * 0.5, 0.170, 7.0);
            });
    s.patch("core-deck", 22, 22, SAFETY, 0.55, 0.0, V{-0.255, up(FLOOR * STORIES * 0.5), 0.0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return deck(u, v, -0.255, FLOOR * STORIES, 0.0, 0.082, 0.153); });

    // --- floors arrive in order. Every floor is modelled lying on the pad and
    // travels up to its level, so one progress value builds the whole frame: at 0
    // the floors are a stack on the ground, at 1 the building stands.
    for (int f = 0; f < STORIES; ++f) {
        double y0 = 0.030 + f * 0.052;               // stacked on the pad
        double rise = f * FLOOR;                     // where it belongs
        std::string id = std::to_string(f);
        s.patch(("slab-" + id).c_str(), 110, 14, CONCRETE, 0.66, 0.0, V{0, up(y0), 0}, V{0, rise, 0}, V{0, 1, 0}, 0.0,
                [y0](double u, double v) { return member(u, v, 0.0, y0, 0.0, HX, 0.019, HZ, 8.0); });
        s.patch(("deck-" + id).c_str(), 28, 28, CONCRETE, 0.66, 0.0, V{0, up(y0), 0}, V{0, rise, 0}, V{0, 1, 0}, 0.0,
                [y0](double u, double v) { return deck(u, v, 0.0, y0 + 0.019, 0.0, 0.410, 0.305); });
        s.patch(("beam-f" + id).c_str(), 90, 8, STEEL, 0.44, 0.0, V{0, up(y0), 0}, V{0, rise, 0}, V{0, 1, 0}, 0.0,
                [y0](double u, double v) { return member(u, v, 0.0, y0 - 0.010, PZ, 0.410, 0.026, 0.042, 6.0); });
        s.patch(("beam-b" + id).c_str(), 90, 8, STEEL, 0.44, 0.0, V{0, up(y0), 0}, V{0, rise, 0}, V{0, 1, 0}, 0.0,
                [y0](double u, double v) { return member(u, v, 0.0, y0 - 0.010, -PZ, 0.410, 0.026, 0.042, 6.0); });
    }

    // --- the plant deck: the last thing craned in, a steel frame on the roof.
    const double RY = 0.030 + STORIES * 0.052;
    s.patch("roof", 80, 12, STEEL, 0.40, 0.0, V{0, up(RY), 0}, V{0, FLOOR * STORIES - 0.02, 0}, V{0, 1, 0}, 0.0,
            [RY](double u, double v) { return member(u, v, 0.0, RY, 0.0, 0.300, 0.026, 0.220, 6.0); });
}
