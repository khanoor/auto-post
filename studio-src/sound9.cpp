// "Laali aur Surajmukhi": paper pops, plucky garden tune, rain, bloom chime, bee buzz.
#include "sfx.hpp"
#include "timeline9.hpp"
using namespace tl;
int main() {
    Mix m(END);
    for (double t : POP_H) noise(m, t, 0.06, 3000, 1500, 0.08f, 0, 0.002, 0.7, 0.2f);
    noise(m, POP_SUN, 0.06, 3000, 1500, 0.08f, -0.3f, 0.002, 0.7, 0.2f); noise(m, POP_CLOUD, 0.06, 3000, 1500, 0.08f, 0.3f, 0.002, 0.7, 0.2f);
    const int a[] = {72, 74, 76, 79, 76, 74, 72, -1, 74, 76, 79, 81, 79, -1};
    tune(m, BUG_IN0, 0.22, a, 14, 0.06f, 0, 1);
    for (int i = 0; i < 4; i++) noise(m, DIG0 + i * 0.15, 0.08, 600, 300, 0.06f, 0, 0.005, 0.8, 0.1f);
    bell(m, SEED1, midi(84), 0.05f, 0, 0.5, 0.3f);
    for (int i = 0; i < 2; i++) noise(m, PAT + i * 0.15, 0.05, 500, 300, 0.07f, 0, 0.003, 0.8, 0.1f);
    glide(m, SHRUG, 0.35, 500, 380, 0.05f, 0, 0.3f, 0.3f); glide(m, SHRUG + 0.35, 0.3, 380, 520, 0.05f, 0, 0.3f, 0.3f);
    noise(m, FLY0, PULL0 - FLY0, 150, 250, 0.03f, 0, 0.05, 2.0, 0.1f);   // wing buzz
    glide(m, PULL0, PULL1 - PULL0, 180, 140, 0.05f, 0.2f, 0.3f, 0.6f);   // heave
    rumble(m, RAIN0 - 0.4, 0.8, 0.1f);
    for (double t = RAIN0; t < RAIN1; t += 0.06) bell(m, t, 2200 + 1500 * std::fmod(t * 7.3, 1.0), 0.008f, (float)std::fmod(t * 3.7, 2.0) - 1.f, 0.08, 0.3f);
    noise(m, RAIN0, RAIN1 - RAIN0, 4000, 4000, 0.03f, 0, 0.4, 0.5, 0.3f);
    const int up[] = {60, 62, 64, 67, 69, 72, 74, 76};
    tune(m, SPROUT0, 0.45, up, 8, 0.05f, 0, 0);
    sparkle(m, BLOOM, 8, 0, 0.04f); for (int n : {72, 76, 79, 84}) bell(m, BLOOM + 0.05, midi(n), 0.05f, 0, 2.0, 0.6f);
    const int ch[4][3] = {{60, 64, 67}, {65, 69, 72}, {57, 60, 64}, {67, 71, 74}};
    chords(m, BLOOM, 2.1, ch, 4, 0.02f);
    for (double t = BEE0; t < BEE1; t += 0.5) glide(m, t, 0.5, 210 + 30 * std::sin(t * 4), 240 + 30 * std::sin(t * 5), 0.025f, (float)std::sin(t * 2.5), 0.2f, 0.8f);
    glide(m, BEND0, BEND1 - BEND0, 600, 300, 0.04f, 0, 0.3f, 0.3f);
    boing(m, HOP, 0, 280, 0.06f);
    glide(m, LIFT0, LIFT1 - LIFT0, 300, 900, 0.04f, 0, 0.4f, 0.3f);
    const int fin[] = {79, 76, 79, 84, -1, 79, 84};
    tune(m, WAVE0, 0.3, fin, 7, 0.07f, 0, 0);
    finish(m, "out9/sound.wav", 0.35f);
}
