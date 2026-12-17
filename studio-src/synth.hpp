// Tiny offline synth: plucks, bells, pads, filtered noise, reverb, 48 kHz stereo WAV out.
#pragma once
#include <cmath>
#include <cstdlib>
#include <cstdint>
#include <cstdio>
#include <random>
#include <vector>

constexpr int SR = 48000;
constexpr double TAU = 6.283185307179586;

struct Mix {
    std::vector<float> L, R, sendL, sendR;
    explicit Mix(double seconds) : L(size_t(seconds * SR)), R(L.size()), sendL(L.size()), sendR(L.size()) {}
    size_t n() const { return L.size(); }
    void add(size_t i, float v, float pan, float rev) {
        if (i >= n()) return;
        float l = std::sqrt(0.5f * (1 - pan)), r = std::sqrt(0.5f * (1 + pan));
        L[i] += v * l; R[i] += v * r; sendL[i] += v * l * rev; sendR[i] += v * r * rev;
    }
};

static std::mt19937 rng(7);
static float white() { return std::uniform_real_distribution<float>(-1, 1)(rng); }

// Karplus-Strong pluck (ukulele/guitar-like)
static void pluck(Mix& m, double t0, double f, float amp, float pan, double decay = 1.6, float rev = 0.25f, float bright = 0.5f) {
    int N = std::max(2, int(SR / f));
    std::vector<float> buf(N);
    for (auto& b : buf) b = white();
    size_t s0 = size_t(t0 * SR), len = size_t(decay * SR * 1.3);
    float fb = (float)std::pow(0.001, 1.0 / (decay * f));
    int k = 0; float prev = 0;
    for (size_t i = 0; i < len; i++) {
        float v = buf[k];
        float nv = (v * (0.5f + bright * 0.5f) + prev * (0.5f - bright * 0.5f)) * fb;
        prev = v; buf[k] = nv; k = (k + 1) % N;
        float env = i < 48 ? i / 48.f : 1.f;
        m.add(s0 + i, v * amp * env, pan, rev);
    }
}
// bell / music box: a few inharmonic partials with exponential decay
static void bell(Mix& m, double t0, double f, float amp, float pan, double decay = 1.8, float rev = 0.45f) {
    static const float P[4][2] = {{1, 1}, {2.0f, .45f}, {3.01f, .22f}, {4.17f, .12f}};
    size_t s0 = size_t(t0 * SR), len = size_t(decay * SR * 1.2);
    for (size_t i = 0; i < len; i++) {
        double t = double(i) / SR; float v = 0;
        for (auto& p : P) v += p[1] * (float)std::sin(TAU * f * p[0] * t) * (float)std::exp(-t * (2.2 / decay) * p[0]);
        m.add(s0 + i, v * amp * std::min(1.f, i / 60.f), pan, rev);
    }
}
// soft sine pad note with slow attack/release
static void pad(Mix& m, double t0, double dur, double f, float amp, float pan = 0, float rev = 0.6f, double att = 0.4) {
    size_t s0 = size_t(t0 * SR), len = size_t((dur + 0.8) * SR);
    for (size_t i = 0; i < len; i++) {
        double t = double(i) / SR;
        double e = std::min(1.0, t / att) * (t > dur ? std::exp(-(t - dur) * 5) : 1.0);
        float v = (float)(std::sin(TAU * f * t + 0.3 * std::sin(TAU * 0.7 * t)) * 0.7 + std::sin(TAU * f * 2.003 * t) * 0.18 + std::sin(TAU * f * 0.5 * t) * 0.2);
        m.add(s0 + i, v * amp * (float)e, pan, rev);
    }
}
// band-passed noise burst (rustle, rain, whoosh, splash); f0->f1 sweeps the centre
static void noise(Mix& m, double t0, double dur, double f0, double f1, float amp, float pan, double att = 0.01, double q = 1.2, float rev = 0.2f) {
    size_t s0 = size_t(t0 * SR), len = size_t(dur * SR);
    double z1 = 0, z2 = 0;
    for (size_t i = 0; i < len; i++) {
        double u = double(i) / len, t = double(i) / SR;
        double fc = f0 * std::pow(f1 / f0, u), w = TAU * fc / SR, al = std::sin(w) / (2 * q);
        double b0 = al, a0 = 1 + al, a1 = -2 * std::cos(w), a2 = 1 - al;
        double x = white();
        double y = (b0 * x - a1 * z1 - a2 * z2) / a0;  // simple resonant BP (direct form, approx.)
        z2 = z1; z1 = y;
        double e = std::min(1.0, t / att) * std::pow(1 - u, 1.5);
        m.add(s0 + i, float(y * e * amp * 3), pan, rev);
    }
}
// pitch glide (sine with harmonics): boops, slides, sad sighs
static void glide(Mix& m, double t0, double dur, double f0, double f1, float amp, float pan, float rev = 0.3f, float harm = 0.3f) {
    size_t s0 = size_t(t0 * SR), len = size_t(dur * SR);
    double ph = 0;
    for (size_t i = 0; i < len; i++) {
        double u = double(i) / len, f = f0 * std::pow(f1 / f0, u);
        ph += TAU * f / SR;
        double e = std::min(1.0, u * 30) * std::pow(1 - u, 1.2);
        m.add(s0 + i, float((std::sin(ph) + harm * std::sin(2 * ph)) * e * amp), pan, rev);
    }
}
// low rumble (thunder)
static void rumble(Mix& m, double t0, double dur, float amp) {
    size_t s0 = size_t(t0 * SR), len = size_t(dur * SR);
    double lp = 0, lp2 = 0;
    for (size_t i = 0; i < len; i++) {
        double u = double(i) / len;
        lp += (white() - lp) * 0.02; lp2 += (lp - lp2) * 0.05;
        double e = std::min(1.0, u * 25) * std::pow(1 - u, 2) * (0.7 + 0.3 * std::sin(u * 40));
        m.add(s0 + i, float(lp2 * e * amp * 9), (float)(0.3 * std::sin(u * 3)), 0.4f);
    }
}

static double midi(double n) { return 440.0 * std::pow(2.0, (n - 69) / 12.0); }

// Schroeder reverb on the send bus, then soft clip, normalise to -1 dBFS peak, write 16-bit WAV
static void finish(Mix& m, const char* path, float wet = 0.35f) {
    auto verb = [&](std::vector<float>& in, int seed) {
        std::vector<float> out(in.size());
        const int C[4] = {1557, 1617, 1491, 1422}, AP[2] = {225, 556};
        for (int c = 0; c < 4; c++) {
            int d = C[c] + seed * 23; std::vector<float> b(d); int k = 0; float lp = 0;
            for (size_t i = 0; i < in.size(); i++) { float y = b[k]; lp = y * 0.75f + lp * 0.25f; b[k] = in[i] + lp * 0.80f; k = (k + 1) % d; out[i] += y * 0.25f; }
        }
        for (int a = 0; a < 2; a++) {
            int d = AP[a] + seed * 7; std::vector<float> b(d); int k = 0;
            for (size_t i = 0; i < out.size(); i++) { float bv = b[k]; float y = -out[i] + bv; b[k] = out[i] + bv * 0.5f; k = (k + 1) % d; out[i] = y; }
        }
        return out;
    };
    auto rl = verb(m.sendL, 0), rr = verb(m.sendR, 1);
    float peak = 1e-6f;
    for (size_t i = 0; i < m.n(); i++) {
        m.L[i] = std::tanh((m.L[i] + rl[i] * wet) * 0.9f); m.R[i] = std::tanh((m.R[i] + rr[i] * wet) * 0.9f);
        peak = std::max({peak, std::fabs(m.L[i]), std::fabs(m.R[i])});
    }
    float g = 0.89f / peak;
    // short fade in/out so the loop point never clicks
    for (size_t i = 0; i < m.n(); i++) { float f = std::min({1.f, i / 480.f, (m.n() - i) / 2400.f}); m.L[i] *= g * f; m.R[i] *= g * f; }
    if (const char* o = std::getenv("SOUND_OUT")) path = o;  // render.sh chooses the output path
    FILE* fp = std::fopen(path, "wb");
    auto w32 = [&](uint32_t v) { std::fwrite(&v, 4, 1, fp); };
    auto w16 = [&](uint16_t v) { std::fwrite(&v, 2, 1, fp); };
    uint32_t data = uint32_t(m.n() * 4);
    std::fwrite("RIFF", 1, 4, fp); w32(36 + data); std::fwrite("WAVEfmt ", 1, 8, fp); w32(16); w16(1); w16(2); w32(SR); w32(SR * 4); w16(4); w16(16);
    std::fwrite("data", 1, 4, fp); w32(data);
    for (size_t i = 0; i < m.n(); i++) { int16_t a = int16_t(m.L[i] * 32767), b = int16_t(m.R[i] * 32767); std::fwrite(&a, 2, 1, fp); std::fwrite(&b, 2, 1, fp); }
    std::fclose(fp);
}
