// "Khargosh ki Patang": breezy ukulele tune, wind gust, snap, sad bells, giraffe steps, rainbow chimes.
#include "sfx.hpp"
#include "timeline14.hpp"
using namespace tl;
int main() {
    Mix m(END);
    const int a[] = {67, 71, 74, 71, 72, 76, 74, -1, 71, 74, 79, 74, 76, 74, 71, -1, 67, 71};
    tune(m, 0.2, 0.28, a, 18, 0.06f, -0.1f, 1);
    const int ch[2][3] = {{55, 59, 62}, {60, 64, 67}};
    chords(m, 0, 2.5, ch, 2, 0.02f);
    noise(m, GUST - 0.4, 1.6, 300, 1500, 0.1f, 0.5f, 0.4, 0.8, 0.4f);
    glide(m, SNAP, 0.05, 2500, 1500, 0.1f, 0.2f, 0.2f, 0.4f);
    glide(m, SNAP + 0.05, STUCK - SNAP, 900, 500, 0.03f, 0.5f, 0.4f, 0.2f);
    noise(m, STUCK, 0.4, 2000, 900, 0.06f, 0.4f, 0.02, 0.6, 0.3f);   // leaves rustle
    for (int i = 0; i < 5; i++) noise(m, CHASE0 + i * 0.4, 0.06, 900, 600, 0.04f, -0.1f, 0.003, 0.8, 0.1f);
    thud(m, TRIP + 0.4, 0.1f);
    for (int i = 0; i < 4; i++) bell(m, SAD0 + i * 0.4, midi(74 - i * 2), 0.04f, 0, 1.2, 0.5f);
    for (int n : {52, 55, 59}) pad(m, SAD0, GIR_IN1 - SAD0 + 0.5, midi(n), 0.02f, 0, 0.6f, 0.6);
    for (double t = GIR_IN0; t < GIR_IN1; t += 0.4) pluck(m, t, midi(36), 0.1f, 0.3f, 0.5, 0.1f, 0.2f);
    glide(m, GIR_IN1 - 0.6, 1.2, 300, 700, 0.03f, 0.2f, 0.3f, 0.2f);
    noise(m, GRAB, 0.3, 2000, 900, 0.06f, 0.1f, 0.02, 0.6, 0.3f);
    glide(m, GRAB + 0.2, LOWER1 - GRAB - 0.2, 700, 300, 0.03f, 0.1f, 0.3f, 0.2f);
    for (int n : {79, 83, 86}) bell(m, GIVE + (n - 79) * 0.03, midi(n), 0.05f, 0, 1.2, 0.5f);
    boing(m, HOP, 0, 300, 0.05f);
    const int up[] = {67, 71, 74, 79, 83};
    tune(m, CLIMB0, (CLIMB1 - CLIMB0) / 5, up, 5, 0.04f, 0, 1);
    glide(m, CLIMB1, RAISE1 - CLIMB1, 300, 800, 0.03f, 0, 0.4f, 0.2f);
    const int rb[] = {79, 83, 86, 91, 95, 98};
    tune(m, RAINBOW0, 0.3, rb, 6, 0.045f, 0, 0);
    const int b[] = {79, 74, 76, 79, 83, 81, 79, -1, 76, 79, 81, 83, 86, -1, 83, 79};
    tune(m, RAISE1 + 0.3, 0.22, b, 16, 0.06f, 0.1f, 1);
    const int ch2[2][3] = {{55, 59, 62}, {60, 64, 67}};
    chords(m, RAINBOW0, 1.9, ch2, 2, 0.025f);
    finish(m, "out14/sound.wav", 0.4f);
}
