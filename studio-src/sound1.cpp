// Soundtrack for "Kaagaz ki Naav" - every event reads the shared timeline.
#include "synth.hpp"
#include "timeline1.hpp"
using namespace tl;

static void paperPop(Mix& m, double t, float pan) {
    noise(m, t, 0.16, 4200, 1500, 0.10f, pan, 0.004, 1.0, 0.15f);
    glide(m, t, 0.12, 210, 95, 0.16f, pan, 0.1f, 0.2f);
}
static void strum(Mix& m, double t, std::initializer_list<int> notes, float amp, float pan, double decay = 1.3) {
    int k = 0;
    for (int n : notes) pluck(m, t + 0.014 * k++, midi(n), amp, pan + 0.05f * k, decay, 0.22f, 0.55f);
}

int main() {
    Mix m(END);
    // --- music: cheerful ukulele, storm interlude, sunny return (120 bpm) ---
    const std::initializer_list<int> C{60, 64, 67, 72}, G{55, 59, 62, 67}, Am{57, 60, 64, 69}, F{53, 57, 60, 65}, Em{52, 55, 59, 64}, E{52, 56, 59, 64};
    const std::initializer_list<int>* prog[4] = {&C, &G, &Am, &F};
    for (double t = 0.0; t < STORM0 - 0.2; t += 0.5) {
        int bar = int(t / 2) % 4;
        strum(m, t, *prog[bar], (std::fmod(t, 1.0) < .01 ? 0.13f : 0.08f), -0.15f);
    }
    // melody (music box) over the opening
    const double mel1[][2] = {{0.5, 76}, {1.0, 79}, {1.5, 81}, {2.0, 79}, {2.5, 74}, {3.0, 76}, {3.5, 72}, {4.0, 69}, {4.25, 72}};
    for (auto& n : mel1) bell(m, n[0], midi(n[1]), 0.07f, 0.25f, 1.2);
    // storm: minor pad + muted plucks
    const int stormChord[4][3] = {{45, 52, 57}, {40, 47, 52}, {41, 48, 53}, {40, 47, 56}};
    for (int i = 0; i < 4; i++) for (int n : stormChord[i]) pad(m, STORM0 + i * 2.0, 2.0, midi(n), 0.045f, 0, 0.5f, 0.5);
    for (double t = STORM1; t < STORMOUT0; t += 0.5) pluck(m, t, midi(int(t * 2) % 2 ? 57 : 52), 0.07f, 0.2f, 0.35, 0.15f, 0.3f);
    // sunny return
    for (double t = SUN_POP; t < END - 1.5; t += 0.5) {
        int bar = int((t - SUN_POP) / 2) % 4;
        strum(m, t, *prog[bar], (std::fmod(t - SUN_POP, 1.0) < .01 ? 0.12f : 0.075f), -0.15f);
    }
    strum(m, END - 1.5, C, 0.16f, 0, 2.5);
    bell(m, END - 1.5, midi(84), 0.09f, 0.2f, 2.0);
    bell(m, END - 1.5, midi(79), 0.07f, -0.2f, 2.0);

    // --- picture-locked effects ---
    for (auto [t, pan] : {std::pair{POP_HILL, 0.f}, {POP_CL1, -0.4f}, {POP_CL2, 0.3f}, {POP_W3, -0.2f}, {POP_W2, 0.2f}, {POP_W1, -0.1f}, {POP_W0, 0.1f}}) paperPop(m, t, pan);
    noise(m, BOAT_IN0, BOAT_IN1 - BOAT_IN0, 500, 900, 0.05f, -0.4f, 0.8, 0.8, 0.3f);  // swish of the boat sliding in
    for (double b : {BLINK1, BLINK2, BLINK3}) bell(m, b, midi(96), 0.025f, 0.0f, 0.3, 0.2f);
    // storm: wind, rain, thunder
    noise(m, STORM0, STORMOUT1 - STORM0, 300, 700, 0.06f, 0.0f, 1.0, 0.6, 0.3f);
    noise(m, RAIN0, RAIN1 - RAIN0, 3500, 2800, 0.05f, 0.1f, 0.6, 0.5, 0.2f);
    for (int i = 0; i < 70; i++) { double t = RAIN0 + 0.2 + (RAIN1 - RAIN0 - 0.5) * (i * 0.6180339 - int(i * 0.6180339)); bell(m, t, 1800 + 900 * std::fmod(i * 0.37, 1.0), 0.012f, (float)std::sin(i * 2.3), 0.12, 0.2f); }
    rumble(m, THUNDER1 - 0.05, 2.4, 0.32f);
    noise(m, THUNDER1, 0.25, 2500, 600, 0.12f, 0.0f, 0.002, 0.7, 0.4f);
    rumble(m, THUNDER2 - 0.05, 2.0, 0.26f);
    noise(m, THUNDER2, 0.2, 2500, 600, 0.10f, 0.1f, 0.002, 0.7, 0.4f);
    // fish leap
    glide(m, FISH0, 0.25, 280, 760, 0.10f, 0.4f, 0.2f);
    noise(m, FISH0, 0.25, 1500, 700, 0.07f, 0.4f, 0.003, 1.0, 0.2f);
    glide(m, FISH1, 0.22, 650, 220, 0.11f, 0.5f, 0.2f);
    noise(m, FISH1, 0.35, 1200, 500, 0.09f, 0.5f, 0.003, 1.0, 0.25f);
    // big wave, spin, splash
    noise(m, RISE0, RISE1 - RISE0 + 0.2, 300, 1600, 0.11f, 0.0f, 0.5, 0.7, 0.35f);
    glide(m, RISE1, (LAND - RISE1) * 0.5, 420, 980, 0.08f, 0.0f, 0.3f, 0.5f);   // "wheee" up
    glide(m, RISE1 + (LAND - RISE1) * 0.5, (LAND - RISE1) * 0.5, 980, 380, 0.08f, 0.0f, 0.3f, 0.5f);
    for (int i = 0; i < 6; i++) noise(m, RISE1 + i * 0.17, 0.12, 900, 1800, 0.04f, (float)std::sin(i * 1.7), 0.01, 2.0, 0.2f);  // whirr of the flip
    noise(m, LAND, 0.9, 1400, 300, 0.20f, 0.0f, 0.003, 0.6, 0.4f);
    glide(m, LAND, 0.18, 220, 90, 0.2f, 0.0f, 0.2f, 0.2f);
    // sun, rainbow, flag
    bell(m, SUN_POP, midi(88), 0.10f, 0.3f, 1.5);
    paperPop(m, SUN_POP, 0.3f);
    noise(m, STORMOUT0, 0.8, 600, 2500, 0.05f, 0.0f, 0.3, 0.7, 0.3f);  // storm cloud whisked away
    const int arp[] = {72, 74, 76, 79, 81, 84, 86, 88, 91, 93, 96};
    for (int i = 0; i < 11; i++) bell(m, RAINBOW0 + (RAINBOW1 - RAINBOW0) * i / 10.0, midi(arp[i]), 0.06f, -0.6f + 1.2f * i / 10.f, 1.4);
    paperPop(m, FLAG_POP, 0.1f);
    glide(m, FLAG_POP + 0.15, 0.13, 700, 760, 0.07f, 0.1f, 0.2f, 0.6f);
    glide(m, FLAG_POP + 0.32, 0.2, 940, 1000, 0.07f, 0.1f, 0.2f, 0.6f);
    noise(m, SAIL0, SAIL1 - SAIL0, 450, 850, 0.05f, 0.2f, 0.6, 0.8, 0.3f);
    finish(m, "out1/sound.wav");
    return 0;
}
