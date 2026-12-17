// "Motu Haathi ka Gubbara": tuba-ish plods, balloon squeaks, rising whistle, the pop, sad trombone, dance.
#include "sfx.hpp"
#include "timeline8.hpp"
using namespace tl;
int main() {
    Mix m(END);
    for (int i = 0; i < 8; i++) pluck(m, 0.2 + i * 0.25, midi(i % 2 ? 43 : 36), 0.12f, 0, 0.6, 0.1f, 0.2f);   // plod
    for (int i = 0; i < 3; i++) noise(m, SNIFF0 + i * 0.35, 0.15, 800, 1200, 0.05f, 0, 0.05, 1.0, 0.1f);
    for (int i = 0; i < 4; i++) { noise(m, PUFF[i] - 0.25, 0.35 + 0.1 * i, 500, 900, 0.07f, 0, 0.1, 0.8, 0.2f); glide(m, PUFF[i], 0.3 + 0.1 * i, 300 + 120 * i, 600 + 200 * i, 0.04f, 0.2f, 0.3f, 0.2f); }
    bell(m, TIE, midi(84), 0.05f, 0, 0.6, 0.3f);
    glide(m, LIFT0, LIFT1 - LIFT0, 300, 1200, 0.04f, 0, 0.5f, 0.3f);
    const int up[] = {60, 64, 67, 72, 76, 79, 84, -1};
    tune(m, LIFT0, 0.3, up, 8, 0.06f, 0, 0);
    const int ch[3][3] = {{60, 64, 67}, {65, 69, 72}, {67, 71, 74}};
    chords(m, LIFT0, 1.2, ch, 3, 0.02f);
    for (int i = 0; i < 4; i++) chirp(m, BIRD_IN0 + i * 0.3, 0.6f - 0.15f * i);
    for (int i = 0; i < 3; i++) bell(m, PECK - 0.3 + i * 0.12, 2500, 0.06f, 0, 0.1, 0.2f);
    popfx(m, POP, 0, 0.35f);
    glide(m, FALL0, LAND - FALL0, 900, 200, 0.07f, 0, 0.2f, 0.3f);
    thud(m, LAND, 0.35f); noise(m, LAND, 0.6, 400, 200, 0.08f, 0, 0.01, 0.6, 0.2f);
    for (int i = 0; i < 4; i++) glide(m, SAD0 + i * 0.35, i == 3 ? 0.9 : 0.3, midi(55 - i), midi(54.5 - i), 0.07f, 0, 0.3f, 0.6f);   // wah-wah
    for (int i = 0; i < 4; i++) chirp(m, BIRD_BACK0 + i * 0.35, -0.5f + 0.2f * i);
    glide(m, TINYPUFF, 0.3, 700, 1400, 0.05f, 0, 0.3f, 0.2f);
    bell(m, TINYPUFF + 0.35, midi(88), 0.05f, 0, 0.8, 0.4f);
    const int d[] = {67, 67, 72, 67, 76, 74, 72, -1, 69, 69, 74, 69, 77, 76, 74, -1, 72, 76, 79, 84};
    tune(m, DANCE0, 0.17, d, 20, 0.07f, 0.1f, 1);
    for (int i = 0; i < 20; i++) pluck(m, DANCE0 + i * 0.17, midi(i % 4 < 2 ? 36 : 43), 0.1f, -0.1f, 0.4, 0.1f, 0.2f);
    for (int i = 0; i < 5; i++) chirp(m, DANCE0 + 0.3 + i * 0.6, 0.4f);
    finish(m, "out8/sound.wav", 0.3f);
}
