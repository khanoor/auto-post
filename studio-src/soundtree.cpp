// Test soundtrack for the 3D tree growth: soft pad, seed crack, rising growth tones, leaf rustles, blossom chimes.
#include "sfx.hpp"
constexpr double END = 12.0, CRACK = 1.2, GROW0 = 1.4, LEAF0 = 4.6, BLOOM0 = 8.6;
int main() {
    Mix m(END);
    const int ch[4][3] = {{57, 60, 64}, {53, 57, 60}, {60, 64, 67}, {55, 59, 62}};
    chords(m, 0, 3.0, ch, 4, 0.025f);
    for (int i = 0; i < 4; i++) noise(m, 0.55 + i * 0.15, 0.05, 900, 600, 0.04f, 0, 0.003, 0.8, 0.1f);   // seed wobbles
    noise(m, CRACK, 0.12, 3000, 1200, 0.12f, 0, 0.001, 0.6, 0.3f);
    glide(m, GROW0, LEAF0 - GROW0, 200, 500, 0.03f, 0, 0.5f, 0.3f);
    const int up[] = {57, 60, 64, 67, 69, 72, 76, 79};
    tune(m, GROW0, 0.45, up, 8, 0.05f, 0, 0);
    for (int i = 0; i < 12; i++) noise(m, LEAF0 + i * 0.3, 0.25, 2500, 1500, 0.025f, std::sin(i * 1.7f) * 0.6f, 0.05, 0.6, 0.3f);
    const int a[] = {72, 76, 79, 76, 81, 79, 76, 74};
    tune(m, LEAF0 + 0.3, 0.45, a, 8, 0.055f, 0.1f, 1);
    sparkle(m, BLOOM0, 14, 0, 0.035f);
    for (int n : {72, 76, 79, 84}) bell(m, BLOOM0 + 0.9, midi(n), 0.05f, 0, 2.5, 0.6f);
    for (int i = 0; i < 3; i++) chirp(m, BLOOM0 + 1.4 + i * 0.5, 0.5f - 0.3f * i, 0.04f);
    finish(m, "outtree/sound.wav", 0.45f);
}
