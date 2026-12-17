// "Chhota Taara": night pads, twinkles, owl hoots, the bonk, a rising ladder of chimes.
#include "sfx.hpp"
#include "timeline10.hpp"
using namespace tl;
static void hoot(Mix& m, double t0, float a = 0.08f) { glide(m, t0, 0.18, 380, 340, a, -0.2f, 0.5f, 0.05f); glide(m, t0 + 0.25, 0.35, 360, 320, a, -0.2f, 0.5f, 0.05f); }
int main() {
    Mix m(END);
    const int ch[5][3] = {{57, 60, 64}, {53, 57, 60}, {55, 59, 62}, {57, 60, 64}, {53, 57, 60}};
    chords(m, 0, 2.4, ch, 5, 0.022f);
    for (int i = 0; i < 12; i++) bell(m, 0.1 + i * 0.37, midi(81 + (i * 7) % 12), 0.02f, std::sin(i * 1.3f) * 0.6f, 0.9, 0.6f);
    for (int i = 0; i < 3; i++) bell(m, WOBBLE + i * 0.08, midi(88), 0.03f, 0.3f, 0.3, 0.4f);
    glide(m, FALL0, LANDS - FALL0, 2400, 500, 0.05f, 0.3f, 0.5f, 0.2f);
    thud(m, LANDS, 0.1f); sparkle(m, LANDS, 4, 0, 0.02f);
    hoot(m, OWL_HOP0 - 0.3);
    for (int i = 0; i < 3; i++) bell(m, SAD0 + 0.3 + i * 0.4, midi(76 - i * 3), 0.04f, 0, 1.0, 0.5f);
    glide(m, TOSS, BONK - TOSS, 500, 1300, 0.04f, 0, 0.3f, 0.2f);
    bell(m, BONK, 1200, 0.1f, 0, 0.4, 0.3f); thud(m, BONK, 0.08f);
    for (int i = 0; i < 6; i++) bell(m, BONK + 0.15 + i * 0.12, midi(91 - (i % 3) * 3), 0.025f, std::sin(i * 2.f) * 0.6f, 0.3, 0.4f);   // dizzy stars
    for (double t = FLY0; t < FLY1; t += 0.38) noise(m, t, 0.2, 300, 700, 0.04f, 0, 0.08, 0.8, 0.2f);   // wing flaps
    glide(m, FLY0, FLY1 - FLY0, 300, 500, 0.02f, 0, 0.5f, 0.2f);
    glide(m, FLY1, TIRED1 - FLY1, 500, 300, 0.03f, 0, 0.5f, 0.3f);
    for (int i = 0; i < 7; i++) bell(m, CHAIN0 + i * (CHAIN1 - CHAIN0) / 7, midi(72 + (int[]){0, 2, 4, 7, 9, 12, 14}[i]), 0.05f, -0.5f + i * 0.15f, 1.4, 0.6f);
    bell(m, HANDOFF, midi(84), 0.04f, 0, 0.6, 0.4f);
    const int climb[] = {72, 74, 76, 79, 81, 84, 86};
    tune(m, HANDOFF + 0.2, (CLIMB1 - HANDOFF - 0.2) / 7, climb, 7, 0.04f, 0.2f, 0);
    sparkle(m, CLIMB1, 10, 0.2f, 0.04f); for (int n : {72, 76, 79, 84, 88}) bell(m, CLIMB1, midi(n), 0.05f, 0, 2.5, 0.7f);
    const int ch2[2][3] = {{60, 64, 67}, {65, 69, 72}};
    chords(m, CLIMB1, 2.5, ch2, 2, 0.025f);
    for (double h : HOOT) hoot(m, h, 0.07f);
    bell(m, WINK, midi(96), 0.06f, 0.2f, 0.8, 0.5f); bell(m, WINK + 0.08, midi(100), 0.04f, 0.2f, 0.8, 0.5f);
    const int fin[] = {79, 76, 72, -1, 76, 72};
    tune(m, WINK - 1.4, 0.35, fin, 6, 0.04f, 0, 0);
    finish(m, "out10/sound.wav", 0.5f);
}
