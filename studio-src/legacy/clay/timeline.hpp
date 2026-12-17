// "Tug" — shared edit clock for picture and sound. 15 s at 24 fps, animated on twos.
// A clay chick pulls a worm out of the ground. The worm wins, then gets the last laugh.
#pragma once
#include <cmath>
#include <cstdint>

namespace tl {
constexpr double FPS = 24.0, DUR = 15.0;
constexpr int FRAMES = 360;
constexpr double PI = 3.14159265358979323846;
inline double clamp01(double x) { return x < 0 ? 0 : x > 1 ? 1 : x; }
inline double ss(double a, double b, double t) { double x = clamp01((t - a) / (b - a)); return x * x * (3 - 2 * x); }
inline double ease(double a, double b, double t) {
    double x = clamp01((t - a) / (b - a));
    return x < .5 ? 4 * x * x * x : 1 - std::pow(-2 * x + 2, 3) / 2;
}
inline uint32_t hash(uint32_t x) { x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; x ^= x >> 16; return x; }
inline double rnd(uint32_t a, uint32_t b = 0) { return hash(a * 9781u + hash(b + 0x9e3779b9u)) / 4294967296.0; }
// stop-motion: every pose is held for two frames
inline double twos(int frame) { return (frame / 2) * 2 / FPS; }

// ---- entrance: three hops ----
constexpr double HOP_T[3] = {0.25, 0.92, 1.59}, HOP_D = 0.5;   // take-off times; land at t + HOP_D
constexpr double TURN0 = 2.1, TURN1 = 2.45, PEER0 = 2.4, PEER1 = 2.9;
// ---- the worm appears, the chick grabs ----
constexpr double WORM_UP0 = 3.0, WORM_UP1 = 3.35, SURPRISE = 3.4;
constexpr double LUNGE0 = 3.7, GRAB = 4.05;
// ---- tug of war: chick's distance back from the hole over time ----
struct Key { double t, d; };
constexpr Key TUG[] = {{4.05, 0}, {4.35, 0}, {5.2, 2.6}, {5.7, 2.0}, {5.85, 2.0}, {6.7, 4.7}, {7.1, 4.1},
                       {7.25, 4.1}, {8.3, 7.5}, {8.6, 7.5}};
constexpr int NTUG = sizeof(TUG) / sizeof(TUG[0]);
inline double tugDist(double t) {
    if (t <= TUG[0].t) return 0;
    for (int i = 1; i < NTUG; i++)
        if (t <= TUG[i].t) return TUG[i - 1].d + (TUG[i].d - TUG[i - 1].d) * ease(TUG[i - 1].t, TUG[i].t, t);
    return TUG[NTUG - 1].d;
}
// ---- snap ----
constexpr double SNAP = 8.6, LAND1 = 9.25, SHAKE0 = 9.95, SHAKE1 = 10.4, HUFF0 = 10.5, HUFF1 = 11.1;
// ---- revenge: worm B from behind ----
constexpr double WB_UP0 = 11.3, WB_UP1 = 11.6, WB_GRAB = 12.0, WB_PULL1 = 12.65, WB_LET = 12.75, WB_DOWN1 = 13.05;
constexpr double JUMP0 = 12.8, JUMP1 = 13.5;
constexpr double WA_UP0 = 14.0, WA_UP1 = 14.25, LOOKCAM = 14.45, BLINK = 14.7;
}  // namespace tl
