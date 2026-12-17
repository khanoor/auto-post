// "Chhotu Penguin aur Machli": bouncy pluck tune, splashes, slides, claps.
#include "sfx.hpp"
#include "timeline7.hpp"
using namespace tl;
int main() {
    Mix m(END);
    const int ch[5][3] = {{60, 64, 67}, {57, 60, 64}, {53, 57, 60}, {55, 59, 62}, {60, 64, 67}};
    chords(m, 0, 2.4, ch, 3, 0.02f);
    const int a[] = {72, 76, 79, 76, 74, 72, 74, 76, 72, -1, 67, 69, 72, 74, 76, -1};
    tune(m, 0.2, 0.3, a, 16, 0.07f, -0.1f, 1);
    splash(m, JUMP1_0, 0.3f, 0.1f); splash(m, JUMP1_1, 0.2f, 0.1f);
    boing(m, HOP1, 0, 220); boing(m, HOP2, 0, 260);
    for (double t = WADDLE0; t < WADDLE1; t += 0.25) pluck(m, t, midi(48 + (int((t - WADDLE0) / 0.25) % 2) * 7), 0.08f, -0.1f, 0.4, 0.1f, 0.3f);
    splash(m, JUMP2_0, 0.4f, 0.1f); whoosh(m, JUMP2_0 + 0.2, 1.0, -0.3f, 0.06f);
    for (int i = 0; i < 6; i++) bell(m, SPIN0 + i * 0.15, midi(88 - i * 2), 0.03f, std::sin(i) * 0.5f, 0.5, 0.4f);   // dizzy
    glide(m, SLIDE0, FLOP - SLIDE0 + 0.4, 700, 200, 0.06f, 0, 0.3f, 0.3f);
    noise(m, FLOP, SPLASH - FLOP, 1500, 3000, 0.05f, 0, 0.1, 0.5, 0.2f);
    splash(m, SPLASH, 0, 0.3f);
    for (int i = 0; i < 6; i++) glide(m, SPLASH + 0.4 + i * 0.3, 0.08, 500 + 80 * i, 900 + 80 * i, 0.03f, -0.3f + 0.12f * i, 0.3f, 0);   // bubbles
    pad(m, SPLASH + 0.2, POPUP - SPLASH, midi(57), 0.02f, 0, 0.7f, 0.5);
    splash(m, POPUP, 0, 0.18f); boing(m, POPUP + 0.05, 0, 300, 0.07f);
    thud(m, LAND, 0.12f);
    glide(m, LOOKUP0, 0.4, 400, 600, 0.05f, 0, 0.3f, 0.3f);   // "hm?"
    bell(m, BLINK, midi(96), 0.04f, 0, 0.3, 0.3f);
    boing(m, FISHOFF0 + 0.3, 0.2f, 300); splash(m, FISHOFF1 - 0.1, 0.2f, 0.12f);
    const int b[] = {67, 72, 76, 79, 76, 79, 84, -1, 79, 76, 72, 76, 79, 84, 88, -1, 84, 79, 76, 72};
    tune(m, FJ[0] - 0.4, 0.24, b, 20, 0.06f, 0.1f, 1);
    for (double f : FJ) { splash(m, f, 0.3f, 0.12f); splash(m, f + FJ_DUR, 0.3f, 0.1f); for (int c = 0; c < 4; c++) noise(m, f + 0.15 + c * 0.22, 0.05, 2000, 1500, 0.1f, -0.2f, 0.002, 0.8, 0.1f); }
    const int ch2[2][3] = {{60, 64, 67}, {55, 60, 64}};
    chords(m, FJ[0] - 0.4, 2.6, ch2, 2, 0.02f);
    const int fin[] = {79, 76, 74, 72};
    tune(m, WAVE0, 0.3, fin, 4, 0.07f, 0, 0);
    finish(m, "out7/sound.wav", 0.35f);
}
