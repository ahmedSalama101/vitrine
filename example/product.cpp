// VITRINE example: "Meridian", a vitrine-turned brass vessel.
// Every surface below is a parametric patch evaluated in C++. No textures, no
// imported meshes, no generated images: the renderer receives geometry only.
#include "engine/vitrine.hpp"
using vitrine::V;
using vitrine::pi;
using vitrine::tau;
using vitrine::smoothstep;

namespace {

// Radius of the turned body: foot, belly, neck, lip.
double bodyRadius(double t) {
    double r = 0.29;
    r += 0.31 * sin(pi * pow(t, 0.72));        // belly
    r -= 0.10 * smoothstep(0.55, 1.0, t);      // neck taper
    r += 0.01 * smoothstep(0.90, 1.0, t);      // lip
    return r;
}

// Twenty-four flutes, the mark a turning tool leaves on a metal face.
double flute(double a, double t) {
    return 1.0 + 0.030 * cos(24.0 * a) * sin(pi * t) * smoothstep(0.02, 0.25, t);
}

V body(double u, double v) {
    double a = u * tau;
    double r = bodyRadius(v) * flute(a, v);
    return V{r * cos(a), -0.95 + 1.78 * v, -r * sin(a)};
}

// Inner wall, visible once the lid lifts. Wound inside-out by reversing u.
V innerWall(double u, double v) {
    double a = -u * tau;
    double r = 0.185 - 0.02 * v;
    return V{r * cos(a), 0.79 + 0.08 * v, -r * sin(a)};
}

// Shallow domed lid. The small centre opening stays hidden under the ring knob,
// and starting the patch off the exact pole keeps every surface non-degenerate.
V lid(double u, double v) {
    double a = u * tau;
    double r = 0.225 * (0.10 + 0.90 * v);
    double y = 0.842 + 0.048 * (1.0 - v * v);
    return V{r * cos(a), y, -r * sin(a)};
}

// Ring pull: a closed torus, so there is no pole to collapse and no hole to hide.
V knob(double u, double v) {
    double a = u * tau, b = v * tau;
    double rr = 0.050 + 0.012 * cos(b);
    return V{rr * cos(a), 0.898 + 0.012 * sin(b), -rr * sin(a)};
}

// Turned foot ring, continuous with the body wall above it.
V foot(double u, double v) {
    double a = u * tau;
    double r = 0.288 - 0.055 * v;
    return V{r * cos(a), -0.95 - 0.06 * v, -r * sin(a)};
}

}  // namespace

void product(vitrine::Scene& s) {
    // The body is the sellable surface: brass, turned, lightly satin.
    s.patch("body", 128, 96, 0xC08A2E, 0.30, 0.92, V{0, 0, 0}, V{0, 0, 0}, V{1, 0, 0}, 0, body);
    // Interior: matte and dark so the opening reads as depth, not a hole.
    s.patch("inner", 96, 12, 0x4A3316, 0.72, 0.25, V{0, 0, 0}, V{0, 0.18, 0}, V{1, 0, 0}, 0, innerWall);
    // The lid lifts and turns as the vessel opens; at full progress the whole
    // piece separates into its turned parts, each along its own axis.
    s.patch("lid", 96, 20, 0xC08A2E, 0.26, 0.92, V{0, 0.85, 0}, V{0, 0.95, 0}, V{0, 1, 0}, 0.55, lid);
    s.patch("knob", 48, 16, 0xC08A2E, 0.18, 0.95, V{0, 0.85, 0}, V{0, 0.95, 0}, V{0, 1, 0}, 0.55, knob);
    s.patch("foot", 96, 8, 0xA9791F, 0.42, 0.85, V{0, 0, 0}, V{0, -0.52, 0}, V{1, 0, 0}, 0, foot);
}
