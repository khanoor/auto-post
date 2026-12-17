// Spider Chef soundtrack: every effect is driven by timeline.hpp (same clock as the picture).
// Usage: ./sound out.wav   -> 48 kHz stereo 16-bit, exactly 15 s.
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
struct BP {  // RBJ band-pass (constant peak gain)
    float b0, b2, a1, a2, x1 = 0, x2 = 0, y1 = 0, y2 = 0;
    BP(float f, float q) { set(f, q); }
    void set(float f, float q) {
        float w = 2 * (float)PI * f / SR, al = std::sin(w) / (2 * q), a0 = 1 + al;
        b0 = al / a0; b2 = -al / a0; a1 = -2 * std::cos(w) / a0; a2 = (1 - al) / a0;
    }
    float operator()(float x) { float y = b0 * x + b2 * x2 - a1 * y1 - a2 * y2; x2 = x1; x1 = x; y2 = y1; y1 = y; return y; }
};
struct LP { float a, y = 0; LP(float f) { a = 1 - std::exp(-2 * (float)PI * f / SR); } float operator()(float x) { return y += a * (x - y); } };

// modal strike: metal, wood, bells
static void modal(double t0, const std::vector<float>& f, const std::vector<float>& a, const std::vector<float>& dec, float amp, float pan, double len = 1.5) {
    int i0 = S(t0), n = S(len);
    for (int k = 0; k < n; k++) {
        double t = (double)k / SR; float v = 0;
        for (size_t m = 0; m < f.size(); m++) v += a[m] * std::exp(-t / dec[m]) * std::sin(2 * PI * f[m] * t);
        float att = std::min(1.0, t / 0.0015);
        put(i0 + k, amp * att * v, pan);
    }
}
static void marimba(double t0, float hz, float amp, float pan = 0) {
    modal(t0, {hz, hz * 3.93f, hz * 9.2f}, {1, 0.22f, 0.05f}, {0.45f * std::min(1.f, 400 / hz), 0.09f, 0.03f}, amp, pan, 1.2);
}
static void bell(double t0, float hz, float amp, float pan = 0) {
    modal(t0, {hz, hz * 2.76f, hz * 5.4f, hz * 8.93f}, {1, 0.45f, 0.22f, 0.1f}, {1.8f, 0.9f, 0.4f, 0.2f}, amp, pan, 3.0);
}
static float note(const char* n) {  // "C5", "G#4"
    static const int st[7] = {9, 11, 0, 2, 4, 5, 7};
    int s = st[n[0] - 'A'], i = 1;
    if (n[1] == '#') { s++; i++; }
    int oct = n[i] - '0';
    return 440.f * std::pow(2.f, (s + 12 * (oct - 4) - 9) / 12.f);
}
static void noiseBurst(double t0, double len, float f, float q, float amp, float pan, uint32_t seed, float decay = 0) {
    Rng r{seed * 2654435761u + 1}; BP bp(f, q);
    int i0 = S(t0), n = S(len);
    for (int k = 0; k < n; k++) {
        double t = (double)k / SR;
        float env = decay > 0 ? std::exp(-t / decay) : std::sin(PI * t / len);
        put(i0 + k, amp * env * bp(r()), pan);
    }
}
static void tick(double t0, float amp, float pan, uint32_t seed, float hz = 900) {  // a hairy foot on wood
    noiseBurst(t0, 0.02, 3200, 1.2f, amp, pan, seed, 0.004f);
    modal(t0, {hz, hz * 2.3f}, {1, 0.4f}, {0.018f, 0.008f}, amp * 0.6f, pan, 0.08);
}

int main(int argc, char** argv) {
    std::string out = argc > 1 ? argv[1] : "sound.wav";

    // ---- beds: room tone, burner hiss, boil rumble, pour rustle, stir slosh ----
    {
        Rng r{12345}; LP room(350), rum(160), slosh(700); BP hiss(3000, 0.6f), rustle(5200, 1.2f), scrape(1300, 4);
        const auto G = grains();
        for (int i = 0; i < N; i++) {
            double t = (double)i / SR;
            float n1 = r(), n2 = r(), n3 = r(), n4 = r(), n5 = r();
            float l = 0.010f * room(n1);
            l += 0.006f * hiss(n2) * (0.9f + 0.1f * std::sin(t * 37));
            float boil = (float)(ss(7.6, 10.4, t) * (1 - ss(LIFT0, LIFT0 + 0.5, t)));
            l += 0.10f * boil * rum(n3);
            // rice rushing out of the cup: follows the grain spawn rate
            float pr = (float)(ss(POUR0 - 0.05, POUR0 + 0.1, t) * (1 - ss(POUR1 - 0.3, POUR1, t)));
            l += 0.030f * pr * rustle(n4) * (0.7f + 0.3f * std::sin(t * 53));
            // stirring: slosh swells as the spoon sweeps toward us, wood scrapes the bottom once a turn
            double w = stirAngle(t);
            float sa = (float)(ss(STIR0, STIR0 + 0.4, t) * (1 - ss(STIR1, STIR1 + 0.5, t)));
            l += 0.11f * sa * slosh(n5) * (float)(0.55 + 0.45 * std::sin(w));
            float sc = (float)std::pow(std::max(0.0, std::sin(w - PI / 2)), 6);
            l += 0.012f * sa * sc * scrape(n1);
            put(i, l, (float)(0.1 * std::sin(w) * sa));
        }
        // grain plips as each one meets the water
        int k = 0;
        for (auto& g : G) {
            k++;
            Rng q{(uint32_t)k * 7919u};
            float f = 1900 + 1300 * (q() * .5f + .5f), a = 0.025f + 0.02f * (q() * .5f + .5f);
            int i0 = S(g.thit), n = S(0.03);
            for (int j = 0; j < n; j++) {
                double t = (double)j / SR;
                put(i0 + j, a * (float)(std::exp(-t / 0.008) * std::sin(2 * PI * f * t * (1 - 2 * t))), 0.15f);
            }
        }
    }
    // ---- impatient taps ----
    { int k = 0; for (double t : taps()) tick(t, 0.11f, -0.45f, 100 + k++); }
    // ---- lid: clank onto the rim, settle ----
    std::vector<float> lidF{410, 1090, 2150, 3420, 5060}, lidA{1, 0.6f, 0.42f, 0.25f, 0.14f}, lidD{0.7f, 0.45f, 0.28f, 0.16f, 0.09f};
    modal(LID_ON1, lidF, lidA, lidD, 0.16f, 0.0f, 1.6);
    modal(LID_ON1 + 0.12, lidF, lidA, {0.25f, 0.15f, 0.1f, 0.06f, 0.04f}, 0.05f, 0.0f, 0.6);
    // ---- bubbles: clear before the lid, muffled under it ----
    {
        int k = 0;
        for (double t0 : bubbles()) {
            k++;
            Rng q{(uint32_t)k * 104729u};
            bool covered = t0 > LID_ON1;
            float f0 = 140 + 120 * (q() * .5f + .5f), a = covered ? 0.05f : 0.022f;
            LP lp(covered ? 900 : 4000);
            int i0 = S(t0), n = S(0.05);
            double ph = 0;
            for (int j = 0; j < n; j++) {
                double t = (double)j / SR;
                double f = f0 * (1 + 8 * t);
                ph += 2 * PI * f / SR;
                float env = (float)(std::sin(PI * t / 0.05));
                put(i0 + j, lp(a * env * (float)std::sin(ph)), q() * 0.3f);
            }
        }
    }
    // ---- rattle: a clink each time the lid lands, a hiss each time it lifts ----
    {
        int k = 0;
        for (auto& r : rattles()) {
            k++;
            float a = 0.03f + 0.11f * (float)r.a;
            modal(r.t + r.d, {980, 2310, 4120, 6100}, {1, 0.6f, 0.35f, 0.2f}, {0.12f, 0.08f, 0.05f, 0.03f}, a, (float)(r.roll * 8), 0.4);
            noiseBurst(r.t, r.d + 0.05, 5200, 1.5f, 0.02f + 0.06f * (float)r.a, 0, 900 + k);
        }
    }
    // ---- startle: a scrabble of eight feet ----
    for (int k = 0; k < 6; k++) tick(STARTLE + 0.015 + k * 0.022 + 0.01 * std::sin(k * 7.0), 0.06f, (k % 2 ? 0.3f : -0.3f), 300 + k, 750 + 60 * k);
    // ---- grab the knob, lift: scrape, whoosh, steam ----
    modal(R1GRAB1, {1500, 3300}, {1, 0.5f}, {0.03f, 0.015f}, 0.05f, 0.1f, 0.1);
    modal(LIFT0 + 0.04, {1380, 2960, 5200}, {1, 0.5f, 0.3f}, {0.25f, 0.15f, 0.08f}, 0.06f, 0.1f, 0.8);
    {
        Rng r{777}; BP sw(400, 1.0f); BP hs(4200, 0.7f);
        int i0 = S(LIFT0), n = S(3.2);
        for (int k = 0; k < n; k++) {
            double t = (double)k / SR;
            sw.set((float)(400 + 2600 * ss(0, 0.6, t)), 1.0f);
            float wh = (float)(ss(0, 0.25, t) * std::exp(-std::max(0.0, t - 0.3) / 0.35));
            float st = (float)(ss(0.1, 0.4, t) * std::exp(-std::max(0.0, t - 0.4) / 1.1));
            float a = r(), b = r();
            put(i0 + k, 0.22f * wh * sw(a) + 0.05f * st * hs(b), (float)(0.25 * ss(0, 0.7, t)));
        }
    }
    // ---- happy hops: a soft body thump and a patter of eight feet on each landing ----
    for (int k = 0; k < 3; k++) {
        double tl0 = HOP_T[k] + HOP_D;
        int i0 = S(tl0), n = S(0.15);
        for (int j = 0; j < n; j++) {
            double t = (double)j / SR;
            put(i0 + j, (float)(0.12 * HOP_A[k] / 1.9 * std::exp(-t / 0.05) * std::sin(2 * PI * 85 * t)), 0);
        }
        for (int f = 0; f < 8; f++) tick(tl0 - 0.01 + f * 0.007 + 0.004 * std::sin(f * 3.0 + k), 0.035f, (f % 2 ? 0.4f : -0.4f), 500 + k * 10 + f, 800 + 40 * f);
    }

    // ---- music ----
    {
        const double b8 = 0.25;  // 120 bpm eighths
        const char* mel[] = {
            "C5", "E5", "G5", "E5", "A5", "G5", "E5", "D5",
            "C5", "E5", "G5", "A5", "G5", "E5", "D5", "C5",
            "D5", "E5", "G5", "E5", "D5", "C5", "D5", "E5",
            "C5", nullptr, "G4", nullptr, "C5", "E5", "G5", nullptr};
        for (int i = 0; i < 32; i++)
            if (mel[i]) marimba(i * b8, note(mel[i]), 0.075f, -0.15f);
        const char* bass[] = {"C3", "G2", "A2", "E2", "F2", "C3", "G2", "G2"};
        for (int i = 0; i < 8; i++) marimba(i * 1.0, note(bass[i]), 0.075f, 0.1f);
        // tiptoe after the lid goes on
        marimba(8.0, note("E5"), 0.05f, -0.1f);
        marimba(8.5, note("D5"), 0.045f, -0.1f);
        // music stops at the startle; a low pulse while it rattles
        for (double t = 9.45; t < 10.7; t += 0.5) marimba(t, note("G2"), 0.09f, 0);
        // the reveal: quick rising arpeggio, then a bell chord
        const char* arp[] = {"C5", "E5", "G5", "C6", "E6", "G6"};
        for (int i = 0; i < 6; i++) marimba(LIFT0 + 0.15 + i * 0.045, note(arp[i]), 0.06f, 0.2f);
        bell(LOOK0, note("C6"), 0.05f, -0.2f); bell(LOOK0 + 0.03, note("E6"), 0.04f, 0.2f); bell(LOOK0 + 0.06, note("G6"), 0.035f, 0);
        // joy reprise on the hops, final chord
        const char* joy[] = {"C5", "E5", "G5"};
        for (int k = 0; k < 3; k++) marimba(HOP_T[k] + HOP_D, note(joy[k]), 0.08f, -0.1f);
        double fin = 14.25;
        marimba(fin, note("C3"), 0.12f, 0); marimba(fin, note("C5"), 0.07f, -0.2f);
        marimba(fin + 0.02, note("E5"), 0.06f, 0.2f); marimba(fin + 0.04, note("G5"), 0.06f, 0); bell(fin + 0.04, note("C6"), 0.045f, 0);
    }

    // ---- master: gentle soft-clip, fade the tail, write WAV ----
    float peak = 0;
    for (int i = 0; i < N; i++) {
        double t = (double)i / SR;
        float g = 3.2f * (float)(1 - ss(DUR - 0.35, DUR, t)) * (float)ss(0, 0.01, t);
        Lc[i] = std::tanh(Lc[i] * g); Rc[i] = std::tanh(Rc[i] * g);
        peak = std::max({peak, std::fabs(Lc[i]), std::fabs(Rc[i])});
    }
    float norm = peak > 0.89f ? 0.89f / peak : 1;
    FILE* f = std::fopen(out.c_str(), "wb");
    if (!f) return 1;
    auto w32 = [&](uint32_t v) { std::fwrite(&v, 4, 1, f); };
    auto w16 = [&](uint16_t v) { std::fwrite(&v, 2, 1, f); };
    std::fwrite("RIFF", 1, 4, f); w32(36 + N * 4); std::fwrite("WAVEfmt ", 1, 8, f);
    w32(16); w16(1); w16(2); w32(SR); w32(SR * 4); w16(4); w16(16);
    std::fwrite("data", 1, 4, f); w32(N * 4);
    for (int i = 0; i < N; i++) {
        int16_t l = (int16_t)std::lrint(Lc[i] * norm * 32767), r = (int16_t)std::lrint(Rc[i] * norm * 32767);
        std::fwrite(&l, 2, 1, f); std::fwrite(&r, 2, 1, f);
    }
    std::fclose(f);
    std::fprintf(stderr, "wrote %s peak %.3f\n", out.c_str(), peak);
    return 0;
}
