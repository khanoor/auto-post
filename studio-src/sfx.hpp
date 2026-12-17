// Small shared sound-effect helpers built on synth.hpp (original motifs, no samples).
#pragma once
#include "synth.hpp"
static void chirp(Mix& m, double t0, float pan, float a = 0.05f) {
    glide(m, t0, 0.07, 3200, 4400, a, pan, 0.25f, 0.0f);
    glide(m, t0 + 0.09, 0.06, 4100, 3300, a * 0.9f, pan, 0.25f, 0.0f);
}
static void boing(Mix& m, double t0, float pan, double f = 180, float a = 0.08f) { glide(m, t0, 0.3, f, f * 2.4, a, pan, 0.2f, 0.4f); }
static void whoosh(Mix& m, double t0, double dur, float pan, float a = 0.08f) { noise(m, t0, dur, 400, 2500, a, pan, dur * 0.5, 0.8, 0.3f); }
static void splash(Mix& m, double t0, float pan, float a = 0.18f) { noise(m, t0, 0.7, 2500, 600, a, pan, 0.005, 0.7, 0.4f); noise(m, t0, 0.25, 200, 120, a * 0.8f, pan, 0.005, 1.0, 0.2f); }
static void thud(Mix& m, double t0, float a = 0.2f) { glide(m, t0, 0.18, 120, 50, a, 0, 0.15f, 0.1f); noise(m, t0, 0.15, 300, 100, a * 0.5f, 0, 0.003, 1.0, 0.2f); }
static void popfx(Mix& m, double t0, float pan, float a = 0.25f) { noise(m, t0, 0.12, 5000, 900, a, pan, 0.001, 0.6, 0.5f); thud(m, t0, a * 0.5f); }
static void sparkle(Mix& m, double t0, int n, float pan, float a = 0.03f) { for (int i = 0; i < n; i++) bell(m, t0 + i * 0.05, midi(84 + (i * 5) % 12), a, pan + 0.1f * (i % 3 - 1), 0.6, 0.5f); }
static void tune(Mix& m, double t0, double step, const int* ns, int n, float a, float pan, int kind = 0) {
    for (int i = 0; i < n; i++) if (ns[i] > 0) {
        if (kind == 0) bell(m, t0 + i * step, midi(ns[i]), a, pan, 1.4, 0.45f);
        else pluck(m, t0 + i * step, midi(ns[i]), a, pan, 1.4, 0.25f, 0.5f);
    }
}
static void chords(Mix& m, double t0, double each, const int (*ch)[3], int n, float a) { for (int i = 0; i < n; i++) for (int k = 0; k < 3; k++) pad(m, t0 + i * each, each + 0.1, midi(ch[i][k]), a, 0, 0.6f, 0.3); }
