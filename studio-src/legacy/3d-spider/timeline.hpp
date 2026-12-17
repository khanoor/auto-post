// Shared edit clock for picture and sound. Seconds; 24 fps; 15 s.
#pragma once
#include <cmath>
#include <cstdint>
#include <vector>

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

// ---- beats ----
constexpr double TILT0 = 0.35, TILT1 = 0.85, POUR0 = 0.9, POUR1 = 2.45;
constexpr double UNTILT0 = 2.45, UNTILT1 = 2.85, CUPDOWN0 = 2.85, CUPDOWN1 = 3.45, R0REST1 = 3.85;
constexpr double SP_IN0 = 2.9, SP_IN1 = 3.45, STIR0 = 3.45, STIR1 = 6.55, SP_OUT1 = 7.15;
constexpr double STIR_REV = 0.95;                 // revolutions per second
constexpr double TAP0 = 4.8, TAP1 = 6.5, TAP_P = 0.26;
constexpr double LID_ON0 = 6.9, LID_ON1 = 7.85;   // lid lands on pot at LID_ON1
constexpr double R1REST0 = 8.0, R1REST1 = 8.5;
constexpr double STARTLE = 9.0, RATTLE0 = 9.0, RATTLE1 = 10.6;
constexpr double R1GRAB0 = 10.3, R1GRAB1 = 10.75, LIFT0 = 10.85, LIFT1 = 11.55;
constexpr double LOOK0 = 11.6, LOOK1 = 12.3, JOY0 = 13.0;
constexpr double HOP_T[3] = {13.05, 13.5, 13.95}, HOP_D = 0.4, HOP_A[3] = {1.9, 1.5, 1.0};

// ---- rice pour ----
constexpr double WATER_Y = 6.8, G = 260.0;
constexpr double CUP_X = 6.4, CUP_Y = 18.4, CUP_Z = -1.0, CUP_TILT = 105.0;
struct Grain { double t0, px, py, pz, vx, vy, vz, thit; };
inline std::vector<Grain> grains() {
    std::vector<Grain> g;
    const int N = 110;
    double th = CUP_TILT * PI / 180, c = std::cos(th), s = std::sin(th);
    double lx = CUP_X + (-2.2 * c - 1.6 * s), ly = CUP_Y + (-2.2 * s + 1.6 * c);   // cup lip
    for (int i = 0; i < N; i++) {
        Grain q;
        double u = (i + rnd(i, 1)) / N;
        u = u * u * 0.35 + u * 0.65;              // a rush, then a trickle
        q.t0 = POUR0 + 0.05 + u * (POUR1 - POUR0 - 0.15);
        q.px = lx + (rnd(i, 2) - .5) * 0.6; q.py = ly + (rnd(i, 3) - .5) * 0.3; q.pz = CUP_Z + (rnd(i, 4) - .5) * 1.4;
        q.vx = -11 + rnd(i, 5) * 7; q.vy = -4 + rnd(i, 6) * 5; q.vz = (rnd(i, 7) - .5) * 8;
        double h = q.py - WATER_Y;
        q.thit = q.t0 + (q.vy + std::sqrt(q.vy * q.vy + 2 * G * h)) / G;
        g.push_back(q);
    }
    return g;
}

// ---- impatient foot taps (contact times) ----
inline std::vector<double> taps() {
    std::vector<double> v;
    for (double t = TAP0 + TAP_P; t <= TAP1 + 1e-9; t += TAP_P) v.push_back(t);
    return v;
}

// ---- lid rattle: hop start, duration, height; it clinks on landing ----
struct Rattle { double t, d, a, roll; };
inline std::vector<Rattle> rattles() {
    std::vector<Rattle> v;
    double t = RATTLE0;
    for (int k = 0; t < RATTLE1; k++) {
        double grow = ss(RATTLE0, RATTLE1 - 0.3, t);
        Rattle r{t, 0.06 + 0.02 * rnd(k, 11), 0.12 + 0.28 * grow * (0.6 + 0.4 * rnd(k, 12)), (rnd(k, 13) - .5) * 0.05 * (0.4 + grow)};
        v.push_back(r);
        t += r.d + 0.03 + 0.10 * (1 - grow) * rnd(k, 14);
    }
    return v;
}

// ---- bubbles under the lid (and a simmer before it) ----
inline std::vector<double> bubbles() {
    std::vector<double> v;
    double t = 5.0;
    for (int k = 0; t < LIFT0 + 0.4; k++) {
        double rate = 3 + 22 * ss(5.0, 9.2, t);
        t += (0.3 + rnd(k, 21)) / rate;
        v.push_back(t);
    }
    return v;
}

inline double stirAngle(double t) {
    double x = t < STIR0 ? STIR0 : t > STIR1 ? STIR1 : t;
    return 2 * PI * STIR_REV * (x - STIR0);
}
}  // namespace tl
