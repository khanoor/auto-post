// "Kukdoo ki Nayi Subah": the rooster's crows (synth), sleepy pads, chick peeps, sunrise fanfare.
#include "sfx.hpp"
#include "timeline13.hpp"
using namespace tl;
static void crow(Mix& m, double t0, double len, float a) {
    // ku-kdu-koo: three rising/falling vowel glides with buzz
    glide(m, t0, len * 0.18, 500, 700, a, 0.2f, 0.3f, 0.8f);
    glide(m, t0 + len * 0.22, len * 0.18, 650, 800, a, 0.2f, 0.3f, 0.8f);
    glide(m, t0 + len * 0.45, len * 0.55, 900, 600, a * 1.2f, 0.2f, 0.4f, 0.8f);
}
int main() {
    Mix m(END);
    for (int n : {57, 64, 69}) pad(m, 0, RISE0, midi(n), 0.02f, 0, 0.6f, 1.0);
    for (int i = 0; i < 4; i++) noise(m, CLIMB0 + i * 0.25, 0.15, 400, 900, 0.05f, 0.2f, 0.05, 0.8, 0.2f);
    crow(m, CROW[0], CROW_LEN[0] * 0.6, 0.04f);
    crow(m, CROW[1], CROW_LEN[1], 0.06f);
    crow(m, CROW[2], CROW_LEN[2], 0.09f);
    for (int i = 0; i < 2; i++) { glide(m, (i ? PEEK2 : PEEK1) + 0.3, 0.5, 250, 220, 0.04f, -0.1f, 0.4f, 0.2f); glide(m, (i ? PEEK2 : PEEK1) + 0.9, 0.4, 220, 160, 0.03f, -0.1f, 0.4f, 0.2f); }   // sun snores
    glide(m, FALL, 0.5, 900, 200, 0.06f, 0.2f, 0.2f, 0.3f); thud(m, FALL + 0.5, 0.2f);
    for (int i = 0; i < 4; i++) noise(m, FALL + 0.1 + i * 0.15, 0.1, 2000, 1000, 0.03f, 0.2f, 0.02, 0.8, 0.3f);
    boing(m, GETUP, 0.2f, 250, 0.05f);
    for (int i = 0; i < 6; i++) glide(m, CHIRP + i * 0.14, 0.08, 2400, 3000, 0.04f, -0.3f + 0.1f * i, 0.2f, 0.1f);
    for (int i = 0; i < 3; i++) glide(m, CHICKS0 + i * 0.2, 0.06, 2600, 3200, 0.03f, -0.3f, 0.2f, 0.1f);
    glide(m, RISE0, RISE1 - RISE0, 200, 600, 0.03f, 0, 0.5f, 0.2f);
    const int fan[] = {67, 72, 76, 79, -1, 76, 79, 84};
    tune(m, RISE0, 0.25, fan, 8, 0.07f, 0, 0);
    const int ch[4][3] = {{60, 64, 67}, {65, 69, 72}, {67, 71, 74}, {60, 64, 67}};
    chords(m, RISE0, 2.2, ch, 4, 0.022f);
    for (int i = 0; i < 4; i++) bell(m, WRITE0 + i * 0.35, midi(84 + (int[]){0, 4, 7, 12}[i]), 0.05f, 0, 0.8, 0.5f);
    sparkle(m, WRITE0 + 1.5, 8, 0, 0.03f);
    const int d[] = {72, 76, 79, 76, 77, 81, 84, 81, 79, 76, 72, 76, 79, -1, 84, 84};
    tune(m, DANCE0, 0.24, d, 16, 0.07f, 0.1f, 1);
    for (int i = 0; i < 16; i++) pluck(m, DANCE0 + i * 0.24, midi(i % 2 ? 43 : 36), 0.08f, -0.1f, 0.4, 0.1f, 0.3f);
    crow(m, END - 1.6, 1.2, 0.05f);
    finish(m, "out13/sound.wav", 0.35f);
}
