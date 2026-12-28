#pragma once
// VITRINE — C++17 scene header.
// A scene is a list of indexed parametric patches. One id per patch.
// Surface normal = dP/du cross dP/dv. Reverse either parameter to flip winding.
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

namespace vitrine {
constexpr double tau = 6.283185307179586;
constexpr double pi = 3.141592653589793;

struct V {
    double x, y, z;
    V operator+(V b) const { return {x + b.x, y + b.y, z + b.z}; }
    V operator-(V b) const { return {x - b.x, y - b.y, z - b.z}; }
    V operator*(double k) const { return {x * k, y * k, z * k}; }
    V cross(V b) const { return {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x}; }
    double dot(V b) const { return x * b.x + y * b.y + z * b.z; }
    double len() const { return sqrt(x * x + y * y + z * z); }
    V unit() const {
        double n = len();
        if (!(n > 0)) { fprintf(stderr, "Zero axis or degenerate patch. Check derivatives and poles.\n"); exit(2); }
        return *this * (1 / n);
    }
};

inline void vec(V p) { printf("%.7g,%.7g,%.7g", p.x, p.y, p.z); }

// Smooth 0..1 ramp. Handy for profiles and material falloff.
inline double smoothstep(double a, double b, double x) {
    double t = (x - a) / (b - a);
    if (t < 0) t = 0; if (t > 1) t = 1;
    return t * t * (3 - 2 * t);
}
inline double mix(double a, double b, double t) { return a + (b - a) * t; }

// Surface of revolution: r(v) and y(v) describe the profile, theta wraps around Y.
// flutes adds radial ribbing, the way a vitrine leaves a turned, fluted face.
inline V revolve(double u, double v, double (*r)(double), double (*y)(double),
                 double flutes = 0, double fluteDepth = 0) {
    double a = u * tau;
    double radius = r(v);
    if (flutes > 0) radius *= 1 + fluteDepth * cos(flutes * a) * sin(pi * v);
    return {radius * cos(a), y(v), -radius * sin(a)};
}

struct Scene {
    int count = 0;
    // color is sRGB. Roughness and metalness range from 0 to 1.
    // pivot/travel/axis/angle describe the motion applied at progress t.
    template <class Surface>
    void patch(const char* id, int nu, int nv, unsigned color, double rough, double metal,
               V pivot, V travel, V axis, double angle, Surface P) {
        if (nu < 1 || nv < 1 || nu > 1024 || nv > 1024) exit(2);
        if (count++) putchar(',');
        printf("{\"id\":\"%s\",\"color\":%u,\"rough\":%.5g,\"metal\":%.5g,\"pivot\":[", id, color, rough, metal);
        vec(pivot); printf("],\"travel\":["); vec(travel); printf("],\"axis\":["); vec(axis.unit());
        printf("],\"angle\":%.7g,\"vertices\":[", angle);
        constexpr double h = 1e-5;
        for (int j = 0; j <= nv; j++) for (int i = 0; i <= nu; i++) {
            double u = double(i) / nu, v = double(j) / nv;
            auto du = P(fmin(1., u + h), v) - P(fmax(0., u - h), v);
            auto dv = P(u, fmin(1., v + h)) - P(u, fmax(0., v - h));
            if (i || j) putchar(',');
            vec(P(u, v)); putchar(','); vec(du.cross(dv).unit());
        }
        printf("],\"indices\":[");
        for (int j = 0; j < nv; j++) for (int i = 0; i < nu; i++) {
            int a = j * (nu + 1) + i, b = a + nu + 1;
            if (i || j) putchar(',');
            printf("%d,%d,%d,%d,%d,%d", a, a + 1, b, b, a + 1, b + 1);
        }
        printf("]}");
    }
};
}

#ifndef VITRINE_RENDERER
void product(vitrine::Scene&);
int main() {
    vitrine::Scene scene;
    printf("{\"version\":1,\"parts\":[");
    product(scene);
    puts("]}");
    return scene.count ? 0 : 1;
}
#endif
