// Soundtrack for "Jugnu ki Roshni" - every event reads the shared timeline.
#include "synth.hpp"
#include "timeline2.hpp"
#include "common.hpp"
using namespace tl;
static float appearT(int i) { return (float)(EMERGE0 + (EMERGE1 - EMERGE0) * rnd(i, 11)); }  // same as glow.cpp

static void cricket(Mix& m, double t0, float pan, float amp) {
    // three quick 4.6 kHz pulses
    for (int k = 0; k < 3; k++) {
        size_t s0 = size_t((t0 + k * 0.045) * SR), len = size_t(0.03 * SR);
        for (size_t i = 0; i < len; i++) { double t = double(i) / SR, e = std::sin(PI * i / len); m.add(s0 + i, float(std::sin(TAU * 4600 * t) * e * amp), pan, 0.25f); }
    }
}
static void buzz(Mix& m, double t0, double dur, float amp, float pan0, float pan1) {
    size_t s0 = size_t(t0 * SR), len = size_t(dur * SR);
    for (size_t i = 0; i < len; i++) {
        double t = double(i) / SR, u = double(i) / len;
        double v = std::sin(TAU * 190 * t + 0.6 * std::sin(TAU * 38 * t)) * (0.6 + 0.4 * std::sin(TAU * 38 * t));
        double e = std::min(1.0, u * 8) * std::min(1.0, (1 - u) * 8);
        m.add(s0 + i, float(v * e * amp), pan0 + (pan1 - pan0) * (float)u, 0.15f);
    }
}

int main() {
    Mix m(END);
    // night bed: crickets and a soft pad (F - Dm - Bb - C), brightening after ignition
    for (int i = 0; i < 90; i++) { double t = 0.15 + i * 0.217 + 0.08 * std::sin(i * 3.1); cricket(m, t, (float)std::sin(i * 1.9) * 0.8f, 0.010f); }
    const int ch[4][3] = {{53, 57, 60}, {50, 53, 57}, {46, 50, 53}, {48, 52, 55}};
    for (int b = 0; b < 5; b++) for (int n : ch[b % 4]) pad(m, b * 4.0, 4.0, midi(n), b >= 3 ? 0.05f : 0.035f, 0, 0.6f, 1.0);
    // Jugnu flies in
    buzz(m, FLY_IN0, FLY_IN1 + 0.2, 0.05f, 0.8f, 0.0f);
    bell(m, 1.0, midi(81), 0.05f, 0.3f, 1.4); bell(m, 1.5, midi(84), 0.05f, 0.2f, 1.4);
    // three failed glows: a rising blip that fizzles out
    for (double tr : {TRY1, TRY2, TRY3}) {
        glide(m, tr, 0.22, 500, 900, 0.07f, 0.0f, 0.3f, 0.3f);
        noise(m, tr + 0.18, 0.35, 3000, 900, 0.05f, 0.0f, 0.005, 1.5, 0.15f);
        glide(m, tr + 0.25, 0.3, 700, 300, 0.05f, 0.0f, 0.2f, 0.1f);
    }
    // sad sigh while drifting to the leaf
    glide(m, SAD0, 0.5, midi(76), midi(72), 0.07f, 0.0f, 0.4f, 0.1f);
    glide(m, SAD0 + 0.5, 0.7, midi(72), midi(69), 0.07f, 0.0f, 0.4f, 0.1f);
    // the distant firefly: two soft tinks
    bell(m, FIRST, midi(93), 0.06f, 0.5f, 1.6); bell(m, FIRST + 0.45, midi(96), 0.05f, 0.5f, 1.6);
    // each firefly rising from the grass gets a quiet pentatonic tink, panned by where it rises
    const int penta[] = {77, 79, 81, 84, 86, 89, 91, 93};
    for (int i = 0; i < 36; i++) {
        float x = (float)(rnd(i, 12) * 1.9 - 0.95);
        bell(m, appearT(i), midi(penta[i % 8]), 0.028f, x * 0.8f, 1.2, 0.5f);
    }
    // swirl while they orbit
    noise(m, ORBIT0 - 0.3, ORBIT1 - ORBIT0 + 0.3, 500, 2200, 0.05f, 0.0f, 0.6, 1.5, 0.4f);
    for (int k = 0; k < 8; k++) noise(m, ORBIT0 + k * 0.27, 0.25, 1200, 2400, 0.02f, k % 2 ? 0.6f : -0.6f, 0.08, 2.0, 0.3f);
    // ignition: rising swell, then a shimmering chord
    noise(m, IGNITE - 0.9, 0.9, 400, 5000, 0.06f, 0.0f, 0.85, 1.0, 0.4f);
    glide(m, IGNITE - 0.5, 0.5, 300, 1200, 0.06f, 0.0f, 0.3f, 0.2f);
    for (int n : {65, 69, 72, 77, 81, 84}) bell(m, IGNITE, midi(n), 0.06f, (n % 3 - 1) * 0.4f, 2.6, 0.6f);
    // flight up to the heart
    buzz(m, RISE0, RISE1 - RISE0, 0.04f, 0.0f, 0.0f);
    // heart forms: rising arpeggio
    const int arp[] = {72, 76, 79, 84, 88, 91, 96, 91, 88, 84, 79, 76};
    for (int k = 0; k < 12; k++) bell(m, HEART0 + (HEART1 - HEART0) * k / 12.0, midi(arp[k]), 0.05f, -0.5f + k / 12.f, 1.5);
    // pulses: soft heartbeat-like double tap
    for (double t = PULSE; t < END - 1.0; t += 1 / 1.1) { glide(m, t, 0.12, 110, 70, 0.09f, 0, 0.1f, 0.1f); glide(m, t + 0.16, 0.12, 100, 65, 0.06f, 0, 0.1f, 0.1f); }
    for (int n : {65, 72, 77, 81, 84, 89}) bell(m, BIGPULSE, midi(n), 0.06f, (n % 3 - 1) * 0.4f, 2.0, 0.6f);
    finish(m, "out2/sound.wav", 0.45f);
    return 0;
}
