// Soundtrack for "Barfila Dost": music box, sleigh bells, wind, robin chirps, tinkling decorations.
#include "synth.hpp"
#include "timeline6.hpp"
using namespace tl;

static void jingle(Mix& m, double t0, float amp, float pan) {
    // a cluster of tiny inharmonic bells = one shake of sleigh bells
    for (int k = 0; k < 5; k++) bell(m, t0 + k * 0.012, 2600 + 700 * std::fmod(k * 0.618, 1.0), amp, pan, 0.25, 0.3f);
}
static void chirp(Mix& m, double t0, float pan) {
    glide(m, t0, 0.07, 3200, 4400, 0.05f, pan, 0.25f, 0.0f);
    glide(m, t0 + 0.09, 0.06, 4100, 3300, 0.045f, pan, 0.25f, 0.0f);
}

int main() {
    Mix m(END);
    // music box theme (original), G major, gentle
    const int theme[] = {79, 83, 86, 83, 81, 79, 76, 74, 76, 79, 81, 83, 79, -1, -1, -1};
    for (int i = 0; i < 16; i++) if (theme[i] > 0) bell(m, 0.2 + i * 0.3, midi(theme[i]), 0.06f, -0.15f, 1.6, 0.5f);
    for (int n : {55, 59, 62}) pad(m, 0.0, GUST, midi(n), 0.025f, 0, 0.6f, 1.0);
    // gust: hat flies away; sad little descent
    noise(m, GUST - 0.2, 1.6, 300, 1500, 0.10f, 0.6f, 0.3, 0.8, 0.4f);
    glide(m, GUST + 0.1, 0.5, 500, 900, 0.04f, 0.5f, 0.3f, 0.2f);
    for (int i = 0; i < 3; i++) bell(m, SAD + i * 0.35, midi(76 - i * 3), 0.05f, 0.0f, 1.2, 0.5f);
    for (int n : {52, 55, 59}) pad(m, SAD, HAT_BACK - SAD, midi(n), 0.025f, 0, 0.6f, 0.6);
    // robin flies in with the hat, chirping; hat plops back on
    for (int i = 0; i < 5; i++) chirp(m, ROBIN_IN + 0.2 + i * 0.42, 0.6f - i * 0.12f);
    glide(m, HAT_BACK, 0.12, 400, 180, 0.12f, -0.1f, 0.2f, 0.2f);
    for (int n : {79, 83, 86, 91}) bell(m, HAT_BACK + 0.15 + (n - 79) * 0.03, midi(n), 0.05f, 0.0f, 1.4, 0.5f);
    // happy theme again while pointing and decorating
    const int theme2[] = {74, 79, 83, 79, 81, 83, 86, 83, 81, 79, 81, 83, 86, 88, 86, 83};
    for (int i = 0; i < 16; i++) bell(m, POINT0 + i * 0.36, midi(theme2[i]), 0.05f, -0.15f, 1.4, 0.5f);
    for (int b = 0; b < 3; b++) for (int n : {55 + (b == 1 ? 5 : 0), 59 + (b == 1 ? 5 : 0), 62 + (b == 1 ? 5 : 0)}) pad(m, POINT0 + b * 2.0, 2.0, midi(n), 0.025f, 0, 0.6f, 0.6);
    glide(m, POINT0, 0.25, 300, 420, 0.05f, -0.2f, 0.2f, 0.3f);  // "hmm?"
    // each bauble pops on with a tink; the garland shimmers
    for (int i = 0; i < 6; i++) bell(m, DECOR0 + (DECOR1 - DECOR0) * (i + 0.3) / 6.0, midi(91 + (i * 2) % 7), 0.06f, 0.4f, 0.8, 0.5f);
    for (int i = 0; i < 20; i++) bell(m, DECOR0 + i * 0.2, 3000 + 400 * std::fmod(i * 0.7, 1.0), 0.012f, 0.4f, 0.3, 0.4f);
    for (int i = 0; i < 4; i++) chirp(m, DECOR0 + 0.4 + i * 0.95, 0.4f);
    // star bursts on
    noise(m, STAR - 0.5, 0.5, 800, 6000, 0.05f, 0.3f, 0.45, 1.0, 0.4f);
    for (int n : {79, 83, 86, 91, 95}) bell(m, STAR + (n - 79) * 0.012, midi(n), 0.06f, 0.3f, 2.2, 0.6f);
    // windows glow: warm chord
    for (int n : {55, 62, 67, 71}) pad(m, WINDOWS0, END - WINDOWS0, midi(n), 0.03f, 0, 0.6f, 0.8);
    // sleigh crosses: bells panning left -> right
    for (double t = SLEIGH0; t < SLEIGH1; t += 0.11) jingle(m, t, 0.018f * (float)std::sin((t - SLEIGH0) / (SLEIGH1 - SLEIGH0) * TAU * 0.5) + 0.004f, -0.8f + 1.6f * (float)((t - SLEIGH0) / (SLEIGH1 - SLEIGH0)));
    // goodbye: music-box cadence
    const int fin[] = {86, 83, 81, 79, 83, 79};
    for (int i = 0; i < 6; i++) bell(m, WAVE0 + i * 0.3, midi(fin[i]), 0.06f, 0.0f, 1.8, 0.5f);
    chirp(m, WAVE0 + 0.2, -0.3f);
    finish(m, "out6/sound.wav", 0.45f);
}
