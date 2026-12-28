// VITRINE example: "Scoop & Co", a gelato counter that builds the cup.
// Every surface is a parametric patch evaluated in C++. No textures, no imported
// meshes, no generated images: the renderer receives geometry only.
// The third scoop rises into the cup as the count goes from two to three, and the
// flavour record drives the scoop colour, the sauce and the interface accent.
#include "engine/vitrine.hpp"
using vitrine::V;
using vitrine::pi;
using vitrine::tau;
using vitrine::smoothstep;

static double sat(double x) { return x < 0 ? 0 : (x > 1 ? 1 : x); }

namespace {

const double OFF = 0.34;                       // orbit around the middle of the cup
double up(double y) { return y - OFF; }

// A turned cup: inner floor, inner wall, rim, outer wall, foot. One profile.
V turned(double u, double v, const double (*k)[2], int n) {
    double a = u * tau;
    double f = v * (n - 1), i = floor(f), t = f - i;
    int k0 = (int)i, k1 = k0 + 1 < n ? k0 + 1 : n - 1;
    double r = k[k0][0] + (k[k1][0] - k[k0][0]) * t;
    double y = k[k0][1] + (k[k1][1] - k[k0][1]) * t;
    return V{r * cos(a), up(y), -r * sin(a)};
}

// A scoop: a dome with an irregular rim, so no two reads are identical.
V dome(double u, double v, double cx, double cz, double cy, double rad, double squash, double lump) {
    double a = u * tau;
    double phi = v * (pi * 0.5);
    double wob = 1.0 + lump * (0.55 * sin(3.0 * a + 0.7) + 0.45 * sin(5.0 * a + 2.1)) * sin(pi * v);
    double r = rad * (sin(phi) > 0.012 ? sin(phi) : 0.012) * wob;
    double y = cy + rad * squash * cos(phi);
    return V{cx + r * cos(a), up(y), cz - r * sin(a)};
}

// A sauce shell: a dome offset a few millimetres off a scoop, covering its top
// and running down one side. It hugs the scoop instead of hovering over it.
V sauce(double u, double v, double cx, double cz, double cy, double rad, double squash, double run) {
    double a = u * tau;
    double phi = (0.020 + 0.600 * v) * (pi * 0.5);
    double r = rad * (sin(phi) > 0.012 ? sin(phi) : 0.012);
    double y = cy + rad * squash * cos(phi);
    double drip = run * pow(sat(cos(a - 1.2)), 8.0) * smoothstep(0.0, 0.9, v);
    return V{cx + r * cos(a), up(y - drip), cz - r * sin(a)};
}


// A skirt: the dark seam where one scoop sits on the cup or on the scoop below.
// It is what separates one flavour from the next instead of letting two colours
// meet with no edge.
V skirt(double u, double v, double cx, double cz, double cy, double rad, double lump) {
    double a = u * tau, t = v;
    double wob = 1.0 + lump * (0.55 * sin(3.0 * a + 0.7) + 0.45 * sin(5.0 * a + 2.1));
    double r = rad * (0.965 - 0.030 * t) * wob;
    return V{cx + r * cos(a), up(cy - 0.008 + 0.012 * t), cz - r * sin(a)};
}

}  // namespace

void product(vitrine::Scene& s) {
    // --- cup: a tapered tub with a rolled rim and a foot.
    static const double CUP[][2] = {
        {0.020, 0.000}, {0.120, 0.000}, {0.140, 0.014}, {0.168, 0.120}, {0.196, 0.290},
        {0.212, 0.400}, {0.222, 0.436}, {0.226, 0.452}, {0.216, 0.460}, {0.198, 0.452},
        {0.190, 0.436}, {0.176, 0.300}, {0.150, 0.150}, {0.128, 0.030}, {0.020, 0.026},
    };
    s.patch("cup", 132, 72, 0xF3EADB, 0.52, 0.0, V{0, up(0.10), 0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return turned(u, v, CUP, 15); });

    // --- the accent band at the rim: the flavour colour reaches the cup.
    s.patch("band", 132, 10, 0xC96A4A, 0.44, 0.0, V{0, up(0.10), 0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) {
                double a = u * tau, t = v;
                double r = 0.2145 + 0.0015 * sin(pi * t);
                return V{r * cos(a), up(0.402 + 0.030 * t), -r * sin(a)};
            });

    // --- three scoops. The back one rises on the count control.
    s.patch("scoop-a", 96, 44, 0xE9C98F, 0.62, 0.0, V{0, up(0.4), 0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return dome(u, v, -0.070, 0.020, 0.478, 0.202, 0.78, 0.028); });
    s.patch("scoop-b", 96, 44, 0x7A4A32, 0.58, 0.0, V{0, up(0.4), 0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return dome(u, v, 0.086, -0.030, 0.505, 0.194, 0.80, 0.024); });
    s.patch("scoop-c", 96, 44, 0xE7A6B4, 0.60, 0.0, V{0, up(0.4), 0}, V{0, 0.372, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return dome(u, v, 0.000, 0.116, 0.118, 0.182, 0.76, 0.032); });

    // --- inner wall: the cup read as a vessel, not a solid, with the shade the
    // inside of a tub has when the light comes from one side.
    s.patch("cup-inner", 132, 22, 0xDFD2BC, 0.56, 0.0, V{0, up(0.10), 0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) {
                double a = u * tau, t = v;
                double r = 0.1895 - 0.012 * t;
                return V{r * cos(a), up(0.452 - 0.150 * t), -r * sin(a)};
            });

    // --- seams: one dark skirt under each scoop, so flavours meet on an edge.
    s.patch("seam-a", 96, 6, 0xB08A52, 0.64, 0.0, V{0, up(0.4), 0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return skirt(u, v, -0.070, 0.020, 0.478, 0.202, 0.028); });
    s.patch("seam-b", 96, 6, 0x4A2A1A, 0.60, 0.0, V{0, up(0.4), 0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return skirt(u, v, 0.086, -0.030, 0.505, 0.194, 0.024); });
    s.patch("seam-c", 96, 6, 0xB06B7E, 0.62, 0.0, V{0, up(0.4), 0}, V{0, 0.372, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return skirt(u, v, 0.000, 0.116, 0.118, 0.182, 0.032); });

    // --- sauce: a glossy cap that runs down the front of the front scoop.
    s.patch("sauce", 96, 26, 0x3A1E14, 0.16, 0.0, V{0, up(0.4), 0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) { return sauce(u, v, 0.086, -0.030, 0.505, 0.202, 0.80, 0.078); });

    // --- a wafer: one flat shard, so the cup has a crisp note beside the cream.
    s.patch("wafer", 24, 16, 0xD9A85F, 0.70, 0.0, V{0, up(0.4), 0}, V{0, 0, 0}, V{0, 1, 0}, 0.0,
            [](double u, double v) {
                double a = u * tau, t = v;
                double r = 0.004 + 0.056 * t;
                double y = 0.572 + 0.034 * t * cos(a) + 0.006 * sin(3.0 * a) - 0.10 * t * 0.35;
                return V{-0.126 + r * cos(a), up(y), 0.024 - r * sin(a) * 0.5};
            });
}
