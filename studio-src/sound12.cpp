// "Bholu ka Naya Saal": 8-bit square-ish blips, countdown ticks, party horns, fizzle, fireworks.
#include "sfx.hpp"
#include "timeline12.hpp"
using namespace tl;
static void blip(Mix& m, double t0, double f, float a, float pan = 0, double d = 0.1) { glide(m, t0, d, f, f, a, pan, 0.1f, 1.0f); }
static void horn(Mix& m, double t0) { glide(m, t0, 0.45, 500, 620, 0.06f, 0.1f, 0.15f, 1.0f); noise(m, t0, 0.45, 900, 900, 0.02f, 0.1f, 0.02, 1.5, 0.1f); }
static void firework(Mix& m, double t0, float pan) { glide(m, t0 - 0.5, 0.5, 400, 1600, 0.03f, pan, 0.2f, 0.6f); noise(m, t0, 0.8, 3000, 300, 0.2f, pan, 0.002, 0.5, 0.5f); for (int i = 0; i < 6; i++) noise(m, t0 + 0.2 + i * 0.07, 0.03, 6000, 6000, 0.04f, pan, 0.001, 1.0, 0.3f); }
int main() {
    Mix m(END);
    const int a[] = {72, 76, 79, 84, 79, 76};
    for (int i = 0; i < 6; i++) blip(m, 0.1 + i * 0.22, midi(a[i]), 0.035f);
    for (int i = 0; i < 10; i++) { blip(m, COUNT0 + i, midi(i < 7 ? 81 : 86), 0.04f, 0, 0.06); blip(m, COUNT0 + i + 0.5, midi(69), 0.015f, 0, 0.04); }
    for (double h : HORN) horn(m, h);
    blip(m, ROCKET_IN, midi(67), 0.04f); blip(m, ROCKET_IN + 0.1, midi(74), 0.04f);
    noise(m, FUSE, FIZZLE - FUSE, 5000, 5000, 0.03f, 0.2f, 0.05, 0.8, 0.1f);
    glide(m, FIZZLE, 0.8, 600, 120, 0.05f, 0.2f, 0.2f, 1.0f);
    thud(m, FIZZLE + 0.5, 0.07f);
    for (int i = 0; i < 3; i++) blip(m, SAD1 - 0.8 + i * 0.35, midi(69 - i * 3), 0.04f, 0, 0.25);
    // tension under the final seconds
    for (int i = 0; i < 6; i++) pad(m, 6.0 + i, 1.1, midi(45 + i), 0.015f, 0, 0.5f, 0.2);
    firework(m, MIDNIGHT, -0.4f); firework(m, MIDNIGHT + 0.3, 0.4f); firework(m, MIDNIGHT + 0.8, 0.0f);
    for (int i = 0; i < 8; i++) blip(m, TEXT2027 + i * 0.05, midi(84 + (i * 4) % 12), 0.025f, 0.0f, 0.05);
    glide(m, LATE_LAUNCH, HEART_BURST - LATE_LAUNCH, 300, 1800, 0.04f, 0.2f, 0.2f, 0.8f);
    firework(m, HEART_BURST, 0.2f);
    for (int i = 0; i < 14; i++) blip(m, HAPPY_TXT + i * 0.09, midi(79 + (i % 2) * 5), 0.02f, 0, 0.04);
    const int song[] = {72, 72, 74, 72, 77, 76, -1, -1, 72, 72, 74, 72, 79, 77, -1, -1, 84, 81, 77, 76, 74, -1, 82, 81, 77, 79, 77, -1};
    for (int i = 0; i < 28; i++) if (song[i] > 0) blip(m, DANCE0 - 0.6 + i * 0.19, midi(song[i]), 0.045f, 0, 0.15);
    for (int i = 0; i < 26; i++) blip(m, DANCE0 - 0.6 + i * 0.19, midi(i % 2 ? 48 : 55), 0.035f, -0.2f, 0.08);
    firework(m, DANCE0 + 1.5, -0.5f); firework(m, DANCE0 + 3.0, 0.5f);
    finish(m, "out12/sound.wav", 0.25f);
}
