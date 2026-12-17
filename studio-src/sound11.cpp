// "Kachhue ki Sawaari": pentatonic koto-style plucks, waves, a whoosh ride, taiko-ish sunrise.
#include "sfx.hpp"
#include "timeline11.hpp"
using namespace tl;
int main() {
    Mix m(END);
    const int pent[] = {62, 64, 67, 69, 71, 74, 76, 79};
    for (int i = 0; i < 8; i++) pluck(m, 0.2 + i * 0.32, midi(pent[(i * 3) % 8]), 0.06f, -0.2f, 1.8, 0.4f, 0.7f);
    for (double t = 0; t < END; t += 3.3) noise(m, t, 3.0, 300, 900, 0.03f, (float)std::sin(t), 1.3, 0.6, 0.4f);
    glide(m, YAWN, 0.8, 300, 200, 0.05f, 0, 0.3f, 0.4f);
    rumble(m, WAVE0, WAVEUP - WAVE0 + 0.6, 0.12f); noise(m, WAVE0, WAVEUP - WAVE0, 200, 1500, 0.08f, 0.3f, 1.2, 0.7, 0.3f);
    glide(m, NOTICE, 0.25, 500, 800, 0.05f, 0, 0.2f, 0.3f);
    thud(m, HIDE, 0.12f);
    splash(m, PICK, 0.2f, 0.2f);
    for (int i = 0; i < 6; i++) bell(m, PICK + 0.2 + i * 0.18, midi(86 - i * 2), 0.03f, std::sin(i * 1.f), 0.4, 0.4f);
    bell(m, PEEK, midi(88), 0.04f, 0, 0.5, 0.3f);
    whoosh(m, PEEK + 0.2, SURF1 - PEEK, 0.0f, 0.06f);
    const int ride[] = {74, 76, 79, 81, 79, 76, 74, 76, 79, 81, 83, 86, 83, 81};
    tune(m, PEEK + 0.2, 0.26, ride, 14, 0.06f, 0.1f, 1);
    splash(m, PLACE, 0, 0.12f);
    pad(m, CALM, END - CALM, midi(50), 0.02f, 0, 0.6f, 1.0); pad(m, CALM, END - CALM, midi(57), 0.02f, 0, 0.6f, 1.0);
    for (double t = CRANE0; t < CRANE1; t += 0.45) noise(m, t, 0.25, 300, 700, 0.04f, 0.4f, 0.1, 0.8, 0.3f);
    glide(m, CRANE1 - 0.2, 0.4, 900, 1300, 0.04f, 0.3f, 0.4f, 0.1f);
    bell(m, BOW, midi(74), 0.05f, 0, 1.8, 0.5f); bell(m, BOW + 0.3, midi(79), 0.05f, 0, 1.8, 0.5f);
    for (int i = 0; i < 6; i++) thud(m, SUN0 + i * 0.5, 0.12f + 0.03f * i);
    for (int n : {62, 69, 74, 78}) pad(m, SUN0, END - SUN0, midi(n), 0.02f, 0, 0.6f, 1.2);
    const int sun[] = {74, 76, 79, 81, 83, 86, -1, 86, 83, 86};
    tune(m, SUN0 + 0.5, 0.35, sun, 10, 0.06f, 0, 1);
    sparkle(m, WINGS, 6, 0, 0.03f);
    finish(m, "out11/sound.wav", 0.4f);
}
