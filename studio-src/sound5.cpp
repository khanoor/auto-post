// Soundtrack for "Chhota Rocket": marimba-ish theme, countdown beeps, rocket rumble, space pad, boop, heart sparkles.
#include "synth.hpp"
#include "timeline5.hpp"
using namespace tl;

static void mallet(Mix& m, double t0, double f, float amp, float pan) {
    size_t s0 = size_t(t0 * SR), len = size_t(0.6 * SR);
    for (size_t i = 0; i < len; i++) {
        double t = double(i) / SR;
        double v = std::sin(TAU * f * t) * std::exp(-t * 7) + 0.35 * std::sin(TAU * f * 3.93 * t) * std::exp(-t * 25) + 0.15 * std::sin(TAU * f * 9.2 * t) * std::exp(-t * 60);
        m.add(s0 + i, float(v * amp * std::min(1.0, i / 30.0)), pan, 0.25f);
    }
}

int main() {
    Mix m(END);
    // playful theme on the ground
    const double mel[][2] = {{0.1, 72}, {0.35, 76}, {0.6, 79}, {0.85, 76}, {1.1, 81}, {1.35, 79}, {1.6, 76}, {2.1, 74}, {2.35, 77}, {2.6, 81}, {2.85, 79}};
    for (auto& n : mel) mallet(m, n[0], midi(n[1]), 0.10f, -0.2f);
    for (double t = 0.1; t < GO; t += 0.5) mallet(m, t, midi(48 + (int(t * 2) % 2 ? 7 : 0)), 0.10f, 0.2f);
    // countdown
    for (double c : {C3_, C2_, C1_}) glide(m, c, 0.18, 880, 880, 0.10f, 0.0f, 0.15f, 0.2f);
    glide(m, GO, 0.4, 1320, 1760, 0.12f, 0.0f, 0.2f, 0.3f);
    // liftoff rumble and climb
    rumble(m, GO - 0.1, 3.2, 0.20f);
    noise(m, GO, 3.0, 200, 1400, 0.06f, 0.0f, 0.15, 0.6, 0.3f);
    // the theme again, faster, while climbing
    for (int r = 0; r < 2; r++) for (auto& n : mel) mallet(m, GO + 1.0 + r * 1.6 + n[0] * 0.55, midi(n[1] + 5), 0.08f, -0.2f);
    for (double t = GO + 1.0; t < SPACE; t += 0.4) mallet(m, t, midi(53 + (int(t * 2.5) % 2 ? 7 : 0)), 0.08f, 0.2f);
    glide(m, GO + 0.2, 2.8, 120, 480, 0.06f, 0.0f, 0.2f, 0.4f);
    // clouds whoosh past, birds tweet
    for (int i = 0; i < 4; i++) noise(m, 4.3 + i * 0.4, 0.45, 600, 2400, 0.05f, i % 2 ? 0.5f : -0.5f, 0.15, 1.2, 0.3f);
    for (int i = 0; i < 6; i++) glide(m, BIRDS + i * 0.12, 0.08, 2600, 3600 + 300 * (i % 2), 0.04f, i < 3 ? -0.6f : 0.6f, 0.2f, 0);
    // space: soft pad and twinkles
    for (int n : {57, 64, 69, 72}) pad(m, SPACE - 0.5, END - SPACE, midi(n), 0.030f, 0, 0.6f, 1.2);
    for (int i = 0; i < 16; i++) bell(m, SPACE + i * 0.31, midi(84 + (i * 5) % 12), 0.025f, (float)std::sin(i * 2.1) * 0.7f, 1.0);
    glide(m, PLANET, 0.3, 200, 500, 0.07f, 0.4f, 0.3f, 0.5f);  // planet "boing"
    // the moon snores, gets booped, wakes and smiles
    for (double t = ARRIVE - 1.2; t < WAKE - 0.2; t += 0.9) { glide(m, t, 0.45, 90, 140, 0.06f, 0.2f, 0.2f, 0.6f); glide(m, t + 0.45, 0.4, 140, 85, 0.05f, 0.2f, 0.2f, 0.6f); }
    glide(m, BOOP, 0.12, 600, 300, 0.14f, 0.0f, 0.2f, 0.3f);
    bell(m, BOOP + 0.02, midi(91), 0.05f, 0.0f, 0.6);
    glide(m, WAKE, 0.5, 220, 520, 0.06f, 0.0f, 0.3f, 0.2f);   // "huh?"
    for (int n : {76, 79, 84}) mallet(m, SMILE + (n - 76) * 0.02, midi(n), 0.10f, 0.0f);
    // drawing the heart: rising sparkle arpeggio + crayon scribble
    const int arp[] = {72, 76, 79, 84, 88, 84, 79, 76};
    for (int i = 0; i < 16; i++) mallet(m, HEART0 + (HEART1 - HEART0) * i / 16.0, midi(arp[i % 8] + (i >= 8 ? 5 : 0)), 0.07f, -0.5f + i / 16.f);
    noise(m, HEART0, HEART1 - HEART0, 2500, 3500, 0.025f, 0.0f, 0.3, 2.5, 0.1f);
    // finale
    for (int n : {60, 64, 67, 72, 76}) mallet(m, HEART1 + 0.1 + (n - 60) * 0.015, midi(n), 0.10f, (n % 3 - 1) * 0.3f);
    for (int n : {72, 79, 84}) bell(m, HEART1 + 0.8, midi(n), 0.05f, 0.0f, 2.0);
    finish(m, "out5/sound.wav", 0.35f);
}
