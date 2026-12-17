// Soundtrack for "Mendhak ki Chhatri": koto-like plucks (yo pentatonic), rain, wind, frog croaks.
#include "synth.hpp"
#include "timeline3.hpp"
using namespace tl;

static void croak(Mix& m, double t0, float amp) {
    // "rib-bit": two pulse-train bursts through a nasal formant
    for (int k = 0; k < 2; k++) {
        size_t s0 = size_t((t0 + k * 0.17) * SR), len = size_t(0.12 * SR);
        double ph = 0, z1 = 0, z2 = 0;
        for (size_t i = 0; i < len; i++) {
            double u = double(i) / len, f = (k ? 150 : 175) * (1 - 0.15 * u);
            ph += f / SR; double pulse = std::fmod(ph, 1.0) < 0.12 ? 1.0 : -0.14;
            double w = TAU * 900 / SR, al = std::sin(w) / 4, a0 = 1 + al;
            double y = (al * pulse + 2 * std::cos(w) * z1 - (1 - al) * z2) / a0; z2 = z1; z1 = y;
            m.add(s0 + i, float(y * std::sin(TAU * 0.5 * u) * amp * 4), 0.1f, 0.25f);
        }
    }
}

int main() {
    Mix m(END);
    // music: yo scale (D E G A B) koto plucks, gentle and slow; brighter after the rain
    const int yo[] = {62, 64, 67, 69, 71, 74, 76, 79, 81};
    const int phrase1[] = {4, 3, 2, 3, 4, -1, 5, 4, 2, 1, 2, -1, 0, 1, 2, 4};
    for (int i = 0; i < 16; i++) if (phrase1[i] >= 0) pluck(m, 0.3 + i * 0.27, midi(yo[phrase1[i]]), 0.10f, -0.2f, 2.2, 0.3f, 0.85f);
    for (double t = 0.3; t < GUST0; t += 1.08) pluck(m, t, midi(50), 0.09f, 0.2f, 2.5, 0.3f, 0.6f);
    for (double t = LIFT0; t < LAND + 1.2; t += 1.08) pluck(m, t, midi(t < FLIPBACK ? 45 : 50), 0.08f, -0.2f, 2.5, 0.3f, 0.6f);
    // flight: tremolo plucks (koto "sararin") rising and falling
    for (int i = 0; i < 22; i++) { double t = LIFT0 + i * 0.2; int n = i < 11 ? i % 9 : (21 - i) % 9; pluck(m, t, midi(yo[n]), 0.08f, (float)std::sin(i * 0.7) * 0.5f, 1.2, 0.35f, 0.85f); }
    for (int i = 0; i < 19; i++) pluck(m, FLIPBACK + 0.1 + i * 0.25, midi(yo[8 - i % 9]), 0.05f, 0.3f, 1.4, 0.35f, 0.85f);
    // sunrise: open chord and a gentle melody
    for (int n : {50, 57, 62, 66, 69}) pluck(m, SUN0 + (n - 50) * 0.02, midi(n), 0.10f, 0.0f, 3.0, 0.4f, 0.7f);
    const int phrase2[] = {5, 6, 7, 6, 5, 3, 4, 5};
    for (int i = 0; i < 8; i++) pluck(m, SUN0 + 0.6 + i * 0.4, midi(yo[phrase2[i]] + (i == 7 ? 0 : 0)), 0.09f, 0.2f, 2.0, 0.35f, 0.85f);
    for (int n : {62, 69, 74, 78}) bell(m, END - 1.5, midi(n + 12), 0.04f, 0.0f, 1.6, 0.4f);
    // rain bed + drips on the pond (stops with the picture)
    noise(m, 0, RAIN_OFF1, 4000, 3000, 0.045f, 0.0f, 0.4, 0.5, 0.2f);
    for (int i = 0; i < 90; i++) { double t = 0.2 + (RAIN_OFF0 - 0.3) * (i * 0.6180339 - int(i * 0.6180339)); glide(m, t, 0.05, 1400 + 600 * std::fmod(i * 0.37, 1.0), 900, 0.012f, (float)std::sin(i * 2.3) * 0.7f, 0.2f, 0); }
    // tongue slurp, blinks
    glide(m, TONGUE, 0.2, 300, 900, 0.07f, -0.1f, 0.15f, 0.3f);
    glide(m, TONGUE + 0.22, 0.15, 800, 300, 0.06f, -0.1f, 0.15f, 0.3f);
    bell(m, TONGUE + 0.2, midi(93), 0.04f, -0.2f, 0.5);  // got the raindrop
    // wind gust, umbrella flips inside out, lift-off
    noise(m, GUST0, 3.0, 250, 1200, 0.06f, -0.6f, 0.4, 0.8, 0.35f);
    noise(m, FLIP, 0.25, 700, 200, 0.10f, 0.0f, 0.003, 0.8, 0.3f);
    glide(m, FLIP, 0.15, 160, 80, 0.15f, 0.0f, 0.2f, 0.2f);
    glide(m, LIFT0, 1.2, 300, 1100, 0.05f, 0.0f, 0.4f, 0.1f);
    noise(m, LIFT0, FLIPBACK - LIFT0, 500, 900, 0.04f, 0.3f, 0.5, 1.0, 0.3f);
    // umbrella pops back: parachute
    noise(m, FLIPBACK, 0.2, 900, 300, 0.15f, 0.0f, 0.003, 0.9, 0.3f);
    glide(m, FLIPBACK, 0.12, 220, 110, 0.12f, 0.0f, 0.2f, 0.2f);
    // landing on the lotus: plop + ripple
    glide(m, LAND, 0.2, 500, 160, 0.14f, 0.1f, 0.3f, 0.2f);
    noise(m, LAND, 0.5, 1100, 400, 0.08f, 0.1f, 0.003, 1.0, 0.35f);
    // umbrella closes
    noise(m, CLOSE0, CLOSE1 - CLOSE0, 2500, 800, 0.06f, 0.2f, 0.1, 1.0, 0.2f);
    croak(m, CROAK1, 0.11f);
    croak(m, CROAK2, 0.12f);
    finish(m, "out3/sound.wav", 0.4f);
}
