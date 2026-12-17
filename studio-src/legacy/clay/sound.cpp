// "Tug" soundtrack: squishy clay foley, rubbery stretch creaks, chirps and a pizzicato cue.
// Every event reads timeline.hpp, so sound and picture share one clock.
// Usage: ./sound out.wav  -> 48 kHz stereo 16-bit, exactly 15 s.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>
#include "timeline.hpp"

using namespace tl;
constexpr int SR = 48000;
constexpr int N = (int)(DUR * SR);
static std::vector<float> Lc(N), Rc(N);
struct Rng { uint32_t s; float operator()() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s / 2147483648.0f - 1; } };
static inline int S(double t) { return (int)std::llround(t * SR); }
static void put(int i, float v, float pan) {
    if (i < 0 || i >= N) return;
    float a = (pan + 1) * 0.25f * (float)PI;
    Lc[i] += v * std::cos(a); Rc[i] += v * std::sin(a);
}
struct BP {
    float b0, b2, a1, a2, x1 = 0, x2 = 0, y1 = 0, y2 = 0;
    BP(float f, float q) { set(f, q); }
    void set(float f, float q) { float w = 2 * (float)PI * f / SR, al = std::sin(w) / (2 * q), a0 = 1 + al; b0 = al / a0; b2 = -al / a0; a1 = -2 * std::cos(w) / a0; a2 = (1 - al) / a0; }
    float operator()(float x) { float y = b0 * x + b2 * x2 - a1 * y1 - a2 * y2; x2 = x1; x1 = x; y2 = y1; y1 = y; return y; }
};
struct LP { float a, y = 0; LP(float f) { a = 1 - std::exp(-2 * (float)PI * f / SR); } float operator()(float x) { return y += a * (x - y); } };

// a lump of clay landing: soft low thump plus a short wet squelch
static void thud(double t0, float amp, float pan, uint32_t seed, float hz = 120) {
    Rng r{seed * 2654435761u + 7}; BP sq(700, 1.2f);
    int i0 = S(t0), n = S(0.25);
    for (int k = 0; k < n; k++) {
        double t = (double)k / SR;
        float body = (float)(std::exp(-t / 0.06) * std::sin(2 * PI * hz * t * (1 - 0.6 * t)));
        float squelch = sq(r()) * (float)(std::exp(-t / 0.03) * std::min(1.0, t / 0.004));
        put(i0 + k, amp * (body + 0.7f * squelch), pan);
    }
}
// a bird chirp: frequency glide with a little FM warble
static void chirp(double t0, double len, float f0, float f1, float amp, float pan, float warble = 0.15f) {
    int i0 = S(t0), n = S(len);
    double ph = 0;
    for (int k = 0; k < n; k++) {
        double u = (double)k / n, t = (double)k / SR;
        double f = f0 + (f1 - f0) * (u < 0.7 ? u / 0.7 : 1 - (u - 0.7) * 0.6);
        f *= 1 + warble * std::sin(2 * PI * 38 * t);
        ph += 2 * PI * f / SR;
        float env = (float)(std::sin(PI * std::pow(u, 0.6)));
        float v = (float)(std::sin(ph) + 0.25 * std::sin(2 * ph) + 0.08 * std::sin(3 * ph));
        put(i0 + k, amp * env * v, pan);
    }
}
// a pop: rising sine "bloop"
static void bloop(double t0, float f0, float f1, double len, float amp, float pan) {
    int i0 = S(t0), n = S(len); double ph = 0;
    for (int k = 0; k < n; k++) {
        double u = (double)k / n;
        ph += 2 * PI * (f0 + (f1 - f0) * u * u) / SR;
        put(i0 + k, amp * (float)(std::sin(PI * u) * std::sin(ph)), pan);
    }
}
// rubbery stretch: stick-slip clicks through a resonance whose pitch climbs with the stretch
static void creak(double t0, double t1, float amp, float pan, uint32_t seed, double (*stretch)(double)) {
    Rng r{seed};
    BP res(600, 9);
    int i0 = S(t0), n = S(t1 - t0);
    double next = 0, ph = 0;
    for (int k = 0; k < n; k++) {
        double t = t0 + (double)k / SR;
        double s0 = stretch(t), s1 = stretch(t + 0.01);
        double speed = std::max(0.0, (s1 - s0) / 0.01);
        res.set((float)(500 + 140 * s0), 9);
        float imp = 0;
        ph += 1.0 / SR;
        if (ph >= next) { imp = 1; ph = 0; next = 1.0 / (35 + 45 * std::min(1.0, speed / 6) + 15 * r()); }
        float a = (float)std::min(1.0, speed / 3.0);
        put(i0 + k, amp * a * res(imp * (0.7f + 0.3f * r())) * 6, pan);
    }
}
static void whoosh(double t0, double len, float f0, float f1, float amp, float pan, uint32_t seed) {
    Rng r{seed}; BP bp(f0, 1.2f);
    int i0 = S(t0), n = S(len);
    for (int k = 0; k < n; k++) {
        double u = (double)k / n;
        bp.set((float)(f0 + (f1 - f0) * u), 1.2f);
        put(i0 + k, amp * (float)std::sin(PI * u) * bp(r()), pan);
    }
}
static void boing(double t0, float hz, double len, float amp, float pan) {
    int i0 = S(t0), n = S(len); double ph = 0;
    for (int k = 0; k < n; k++) {
        double t = (double)k / SR;
        double f = hz * (1 + 0.35 * std::exp(-t * 6) * std::sin(2 * PI * 11 * t)) * (1 - 0.2 * t / len);
        ph += 2 * PI * f / SR;
        put(i0 + k, amp * (float)(std::exp(-t / (len * 0.35)) * std::sin(ph)), pan);
    }
}
// Karplus-Strong pizzicato
static void pluck(double t0, float hz, float amp, float pan, uint32_t seed, double len = 0.7) {
    Rng r{seed * 7919u + 3};
    int L = std::max(2, (int)(SR / hz));
    std::vector<float> buf(L);
    for (auto& b : buf) b = r();
    int i0 = S(t0), n = S(len), idx = 0;
    float prev = 0;
    for (int k = 0; k < n; k++) {
        float v = buf[idx];
        int j = (idx + 1) % L;
        buf[idx] = 0.996f * 0.5f * (buf[idx] + buf[j]);
        idx = j;
        float o = 0.6f * v + 0.4f * prev; prev = v;  // soften the attack
        double t = (double)k / SR;
        put(i0 + k, amp * o * (float)std::exp(-t / (len * 0.4)), pan);
    }
}
static float note(const char* n) {
    static const int st[7] = {9, 11, 0, 2, 4, 5, 7};
    int s = st[n[0] - 'A'], i = 1;
    if (n[1] == '#') { s++; i++; } else if (n[1] == 'b') { s--; i++; }
    int oct = n[i] - '0';
    return 440.f * std::pow(2.f, (s + 12 * (oct - 4) - 9) / 12.f);
}
static double tugStretch(double t) { return t < SNAP ? 4.5 + tugDist(t) : 0; }
static double tuftStretch(double t) { return t < WB_GRAB ? 0 : t < WB_LET ? 4 * ease(WB_GRAB, WB_PULL1, t) : 0; }

int main(int argc, char** argv) {
    std::string out = argc > 1 ? argv[1] : "sound.wav";
    // ---- garden air: soft room tone and a few distant birds ----
    {
        Rng r{4242}; LP lp(500);
        for (int i = 0; i < N; i++) put(i, 0.012f * lp(r()), 0);
        for (int k = 0; k < 6; k++) chirp(1.1 + k * 2.3 + 0.4 * rnd(k, 1), 0.09, 3200, 4200, 0.012f, (float)(rnd(k, 2) - 0.5));
    }
    // ---- entrance: hop squish-offs and landings ----
    for (int k = 0; k < 3; k++) {
        thud(HOP_T[k] - 0.02, 0.05f, -0.5f + 0.25f * k, 10 + k, 180);
        thud(HOP_T[k] + HOP_D, 0.20f, -0.45f + 0.25f * k, 20 + k, 120);
    }
    chirp(PEER0 + 0.1, 0.16, 1700, 2600, 0.07f, 0.05f);           // "hm?"
    bloop(WORM_UP0 + 0.05, 260, 900, 0.16, 0.16f, 0.35f);          // worm pops up
    chirp(SURPRISE, 0.09, 2600, 3400, 0.09f, 0.05f, 0.05f);        // eep!
    whoosh(LUNGE0, GRAB - LUNGE0, 600, 1800, 0.05f, 0.15f, 31);
    thud(GRAB, 0.08f, 0.2f, 32, 320);                              // chomp
    // ---- tug of war ----
    creak(GRAB, SNAP, 0.07f, 0.05f, 41, tugStretch);
    const double pulls[3] = {4.35, 5.85, 7.25};
    for (int k = 0; k < 3; k++) chirp(pulls[k] + 0.05, 0.22 + 0.06 * k, 900 + 100 * k, 1250 + 150 * k, 0.06f, -0.05f, 0.35f);  // effort squeaks
    {   // feet scuffing on clay while pulling
        Rng r{55}; BP bp(1400, 0.9f);
        for (int i = S(GRAB); i < S(SNAP); i++) {
            double t = (double)i / SR;
            double sp = std::max(0.0, (tugDist(t + 0.01) - tugDist(t)) / 0.01);
            put(i, 0.05f * (float)std::min(1.0, sp / 4) * bp(r()), -0.1f);
        }
    }
    // ---- snap ----
    whoosh(SNAP - 0.01, 0.09, 2400, 300, 0.25f, 0.2f, 61);         // thwip
    boing(SNAP + 0.02, 210, 0.7, 0.16f, 0.35f);                   // the worm springs home
    bloop(SNAP + 0.3, 700, 160, 0.22, 0.12f, 0.4f);               // and slurps away
    chirp(SNAP + 0.03, 0.3, 3400, 2200, 0.08f, -0.1f, 0.25f);      // squawk
    whoosh(SNAP + 0.05, LAND1 - SNAP, 300, 900, 0.07f, -0.2f, 62);
    thud(LAND1, 0.34f, -0.25f, 63, 95);                           // splat
    boing(SHAKE0, 520, 0.45, 0.05f, -0.2f);                       // dazed wobble
    for (int k = 0; k < 5; k++) whoosh(HUFF0 + k * 0.125, 0.07, 500, 1100, 0.06f, -0.25f + 0.1f * (k % 2), 70 + k);  // angry flaps
    chirp(HUFF0 + 0.05, 0.22, 1100, 900, 0.06f, -0.2f, 0.4f);     // humph
    // ---- revenge ----
    bloop(WB_UP0 + 0.05, 200, 520, 0.18, 0.07f, -0.35f);          // sneaky worm
    thud(WB_GRAB, 0.06f, -0.3f, 81, 360);                         // nibble
    creak(WB_GRAB, WB_LET, 0.08f, -0.25f, 82, tuftStretch);
    boing(WB_LET, 640, 0.6, 0.16f, -0.25f);                        // tuft snaps back
    chirp(JUMP0, 0.35, 2800, 4200, 0.11f, -0.2f, 0.2f);            // SQUAWK
    whoosh(JUMP0, JUMP1 - JUMP0, 400, 1200, 0.06f, -0.2f, 83);
    bloop(WB_LET + 0.05, 800, 180, 0.2, 0.09f, -0.4f);             // worm ducks home
    thud(JUMP1, 0.24f, -0.25f, 84, 110);
    // ---- the last laugh ----
    bloop(WA_UP0 + 0.03, 300, 1000, 0.15, 0.14f, 0.5f);
    for (int k = 0; k < 4; k++) chirp(WA_UP1 + 0.05 + k * 0.09, 0.06, 1500 + 90 * k, 1900 + 90 * k, 0.045f, 0.5f, 0.0f);  // giggle
    bloop(BLINK + 0.02, 1800, 1100, 0.05, 0.05f, 0);               // blink

    // ---- pizzicato cue ----
    {
        const double b8 = 0.25;
        // bouncy entrance + curious tiptoe until the snap
        const char* mel[] = {"C4", nullptr, "G4", nullptr, "E4", nullptr, "G4", nullptr,
                             "C5", nullptr, "G4", "E4", "D4", nullptr, "G3", nullptr,
                             "A3", nullptr, "C4", nullptr, "E4", nullptr, "D4", "C4",
                             "D4", nullptr, "F4", nullptr, "A4", nullptr, "G4", nullptr,
                             "C4", "D4", "E4", nullptr, "C4", "D4", "E4", nullptr};
        int nm = sizeof(mel) / sizeof(mel[0]);
        for (int i = 0; i < nm && i * b8 < SNAP - 0.1; i++)
            if (mel[i]) pluck(i * b8, note(mel[i]), 0.17f, -0.2f + 0.4f * (i % 2), 100 + i);
        // the tug: a climbing figure, one step per pull
        const char* climb[] = {"G3", "A3", "B3", "C4", "D4", "E4", "F4", "G4"};
        for (int i = 0; i < 8; i++) pluck(GRAB + 0.3 + i * 0.55, note(climb[i]), 0.15f, 0.1f, 200 + i);
        for (double t = 3.0; t < SNAP - 0.1; t += 1.0) pluck(t, note("C3"), 0.14f, 0, 300 + (int)t);
        // sneaking: low tiptoes while worm B creeps
        const char* sneak[] = {"E3", "G3", "E3", "G3", "A3", "B3"};
        for (int i = 0; i < 6; i++) pluck(WB_UP0 + i * 0.22, note(sneak[i]), 0.12f, -0.3f, 400 + i);
        // dazed twinkle after the splat, then grumpy low plucks
        const char* daze[] = {"E6", "C6", "A5", "E6", "C6", "A5"};
        for (int i = 0; i < 6; i++) pluck(LAND1 + 0.25 + i * 0.13, note(daze[i]), 0.07f, (i % 2) ? 0.3f : -0.3f, 450 + i, 0.4);
        pluck(HUFF0, note("D3"), 0.16f, 0, 460); pluck(HUFF0 + 0.25, note("C#3"), 0.16f, 0, 461); pluck(HUFF0 + 0.5, note("C3"), 0.18f, 0, 462);
        // tag: "dun ... dun"
        pluck(LOOKCAM + 0.05, note("G3"), 0.2f, 0, 500, 0.9);
        pluck(BLINK + 0.08, note("C3"), 0.24f, 0, 501, 1.2);
        pluck(BLINK + 0.08, note("C4"), 0.12f, 0, 502, 1.2);
    }

    float peak = 0;
    for (int i = 0; i < N; i++) {
        double t = (double)i / SR;
        float g = 4.0f * (float)(1 - ss(DUR - 0.25, DUR, t)) * (float)ss(0, 0.01, t);
        Lc[i] = std::tanh(Lc[i] * g); Rc[i] = std::tanh(Rc[i] * g);
        peak = std::max({peak, std::fabs(Lc[i]), std::fabs(Rc[i])});
    }
    float nrm = peak > 0.89f ? 0.89f / peak : 1;
    FILE* f = std::fopen(out.c_str(), "wb");
    if (!f) return 1;
    auto w32 = [&](uint32_t v) { std::fwrite(&v, 4, 1, f); };
    auto w16 = [&](uint16_t v) { std::fwrite(&v, 2, 1, f); };
    std::fwrite("RIFF", 1, 4, f); w32(36 + N * 4); std::fwrite("WAVEfmt ", 1, 8, f);
    w32(16); w16(1); w16(2); w32(SR); w32(SR * 4); w16(4); w16(16);
    std::fwrite("data", 1, 4, f); w32(N * 4);
    for (int i = 0; i < N; i++) {
        int16_t l = (int16_t)std::lrint(Lc[i] * nrm * 32767), r = (int16_t)std::lrint(Rc[i] * nrm * 32767);
        std::fwrite(&l, 2, 1, f); std::fwrite(&r, 2, 1, f);
    }
    std::fclose(f);
    std::fprintf(stderr, "wrote %s peak %.3f\n", out.c_str(), peak);
    return 0;
}
