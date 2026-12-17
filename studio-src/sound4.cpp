// Chiptune soundtrack for "Billi aur Oon ka Gola": pulse-wave lead, triangle bass, noise drums.
#include "synth.hpp"
#include "timeline4.hpp"
using namespace tl;

static void pulse(Mix& m, double t0, double dur, double f0, double f1, float amp, double duty = 0.25, float pan = 0, bool decay = true) {
    size_t s0 = size_t(t0 * SR), len = size_t(dur * SR);
    double ph = 0;
    for (size_t i = 0; i < len; i++) {
        double u = double(i) / len; ph += f0 * std::pow(f1 / f0, u) / SR;
        double e = decay ? std::pow(1 - u, 0.6) : std::min(1.0, (1 - u) * 20);
        m.add(s0 + i, float((std::fmod(ph, 1.0) < duty ? 1 : -1) * e * amp), pan, 0.05f);
    }
}
static void tri(Mix& m, double t0, double dur, double f, float amp) {
    size_t s0 = size_t(t0 * SR), len = size_t(dur * SR);
    for (size_t i = 0; i < len; i++) { double ph = std::fmod(f * i / SR, 1.0); double v = 4 * std::fabs(ph - 0.5) - 1; v = std::round(v * 8) / 8; m.add(s0 + i, float(v * amp * std::min(1.0, (len - i) / 400.0)), 0, 0.02f); }
}
static void hat(Mix& m, double t0, float amp, double dur = 0.04) {
    size_t s0 = size_t(t0 * SR), len = size_t(dur * SR); uint32_t lf = 0xACE1u; float v = 1;
    for (size_t i = 0; i < len; i++) { if (i % 6 == 0) { lf = (lf >> 1) ^ (-(lf & 1u) & 0xB400u); v = (lf & 1) ? 1.f : -1.f; } m.add(s0 + i, v * amp * float(1 - double(i) / len), 0.1f, 0.02f); }
}

int main() {
    Mix m(END);
    double b = 60.0 / 150;  // 150 bpm, eighths = b/2
    // lullaby while asleep (and again at the end)
    const int lull[] = {76, 72, 74, 67, 72, 71};
    for (int i = 0; i < 6; i++) pulse(m, 0.1 + i * 0.36, 0.34, midi(lull[i]), midi(lull[i]), 0.05f, 0.125);
    for (int i = 0; i < 6; i++) pulse(m, SLEEP + 0.1 + i * 0.16, 0.15, midi(lull[i]), midi(lull[i]), 0.04f, 0.125);
    // chase theme (C major, I-vi-IV-V)
    const int lead[16] = {72, 76, 79, 76, 81, 79, 76, 72, 74, 77, 81, 77, 79, 74, 71, 74};
    const int bass[4] = {48, 45, 41, 43};
    for (double t = CHASE0; t < POUNCE - 0.01; t += b / 2) {
        int k = int(std::round((t - CHASE0) / (b / 2)));
        pulse(m, t, b / 2 * 0.9, midi(lead[k % 16]), midi(lead[k % 16]), 0.055f, 0.25, -0.15f);
        if (k % 2 == 0) tri(m, t, b / 2 * 0.95, midi(bass[(k / 8) % 4]), 0.18f);
        hat(m, t, k % 4 == 2 ? 0.09f : 0.04f, k % 4 == 2 ? 0.09 : 0.03);
    }
    // happy end jingle after popping out
    const int jing[] = {72, 76, 79, 84, 79, 84, 88};
    for (int i = 0; i < 7; i++) pulse(m, POP_OUT + 0.3 + i * 0.13, 0.12, midi(jing[i]), midi(jing[i]), 0.05f, 0.5);
    tri(m, POP_OUT + 0.3, 1.0, midi(48), 0.15f);
    // effects
    for (int i = 0; i < 3; i++) pulse(m, 0.5 + i * 0.6, 0.3, 140, 110, 0.03f, 0.5);           // snores
    pulse(m, YARN_IN, BONK - YARN_IN, 300, 340, 0.02f, 0.5, -0.4f, false);                       // rolling in
    pulse(m, BONK, 0.18, 900, 200, 0.10f, 0.5);  hat(m, BONK, 0.15f, 0.12);                      // bonk!
    pulse(m, STARTLE + 0.05, 0.2, 500, 1500, 0.07f, 0.25);
    pulse(m, ROLL_AWAY, CHASE0 - ROLL_AWAY, 300, 360, 0.02f, 0.5, 0.4f, false);
    for (int i = 0; i < 4; i++) pulse(m, ROLL_AWAY + 0.1 + i * 0.13, 0.11, midi(60 + i * 4), midi(60 + i * 4), 0.05f, 0.25);  // "ready, go!"                                       // "!"
    for (double j : {JUMP1, JUMP2, JUMP3}) pulse(m, j, 0.22, 330, 900, 0.07f, 0.25);            // boing
    pulse(m, POUNCE, 0.4, 250, 1300, 0.08f, 0.125);                                              // pounce
    for (int i = 0; i < 14; i++) { hat(m, TANGLE + i * 0.13, 0.06f, 0.08); pulse(m, TANGLE + i * 0.13, 0.1, midi(84 - i * 2), midi(84 - i * 2), 0.04f, 0.25); }
    tri(m, STOP, 0.25, 60, 0.3f); hat(m, STOP, 0.12f, 0.15);                                     // thud
    for (int i = 0; i < 10; i++) pulse(m, STOP + 0.2 + i * 0.14, 0.12, i % 2 ? 1200 : 1000, i % 2 ? 1000 : 1200, 0.03f, 0.125);  // dizzy
    pulse(m, POP_OUT, 0.08, 400, 1400, 0.08f, 0.5);                                              // pop
    for (int i = 0; i < 4; i++) pulse(m, HEARTS + i * 0.4, 0.2, midi(88 + i * 2), midi(91 + i * 2), 0.04f, 0.25, 0.3f);  // hearts
    pulse(m, YAWN, 0.55, 700, 250, 0.05f, 0.5);                                                  // yawn
    finish(m, "out4/sound.wav", 0.15f);
}
