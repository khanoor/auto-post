// s38 "Mobile phone par awaaz kaise pahunchti hai?" - flat explainer. Character: Tunnu (a mobile phone).
#include "flat.hpp"
#include "timeline38.hpp"
#include "reel38.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 BODY = hx(0x2b2f45), SCR = hx(0x9fd6ff), SKIN = hx(0xf2c29a), WAVEC = hx(0xff7aa8), GRASS = hx(0x7cc86a);
static Face pf(double t, bool happy = false) {
    Face f; f.sep = 0.04f; f.er = 0.02f; f.ey = 0.012f; f.my = -0.035f; f.mw = 0.022f; f.happy = happy;
    f.blink = std::fmod(t, 3.2) < 0.12 ? (float)std::sin(PI * std::fmod(t, 3.2) / 0.12) : 0.f;
    return f;
}
// Tunnu; mode 0 = face on screen, 1 = signal wave on screen
static void tunnu(V3& c, V2 p, V2 o, float s, double t, const Face& f, float ang = 0, int mode = 0, float glow = 0) {
    V2 q = rot((p - o) * (1.f / s), -ang);
    if (std::fabs(q.x) > 0.2f || std::fabs(q.y) > 0.3f) return;
    fill(c, rbox(q - V2{0.012f, -0.015f}, {0, 0}, {0.12f, 0.22f}, 0.03f) * s, V3{0, 0, 0}, 0.25f);
    ink(c, rbox(q, {0, 0}, {0.12f, 0.22f}, 0.03f) * s, BODY);
    float sd = rbox(q, {0, -0.005f}, {0.1f, 0.18f}, 0.015f);
    fill(c, sd * s, mode == 1 ? hx(0x1a2a3a) : mix(SCR, hx(0xfff3a0), glow));
    fill(c, rbox(q, {0, 0.2f}, {0.03f, 0.005f}, 0.005f) * s, hx(0x5a6078));
    fill(c, (len(q - V2{0, -0.202f}) - 0.008f) * s, hx(0x5a6078));
    if (sd < 0) {
        if (mode == 1) {
            float w = 0.05f * std::sin(q.x * 70 - (float)t * 10) * (0.6f + 0.4f * std::sin(q.x * 13 + (float)t * 3));
            fill(c, (std::fabs(q.y - w) - 0.006f) * s, YEL);
        } else face(c, (q - V2{0, 0.03f}) * (0.1f / 0.09f), s * 0.09f / 0.1f, f);
    }
}
static void kid(V3& c, V2 p, V2 h, float r, double t, bool talk) {
    fill(c, len(p - (h + V2{0, -r * 1.6f})) - r * 0.85f, hx(0xf39a2b));
    ink(c, len(p - h) - r, SKIN);
    fill(c, std::max(len(p - h) - r * 1.04f, (h.y + r * 0.25f) - p.y + 0.02f * std::sin(p.x * 60)), INK);
    Face f; f.sep = r * 0.38f; f.er = r * 0.16f; f.ey = -r * 0.05f; f.my = -r * 0.5f; f.mw = r * 0.2f; f.happy = !talk;
    f.open = talk && std::fmod(t * 4, 1.0) < 0.55;
    face(c, p - h, 1.f, f);
}
// sound or radio arcs from src toward dir, rings moving outward
static void arcs(V3& c, V2 p, V2 src, float dir, float spread, float R, double t, V3 col, float a, int n = 4, float speed = 0.8f) {
    if (a <= 0) return;
    V2 q = p - src; float r = len(q);
    if (r > R) return;
    float ang = std::atan2(q.y, q.x) - dir;
    ang = std::fmod(ang + 3 * (float)PI, 2 * (float)PI) - (float)PI;
    if (std::fabs(ang) > spread) return;
    for (int k = 0; k < n; k++) {
        float rk = (float)std::fmod(t * speed + k / (double)n, 1.0) * R;
        fill(c, std::fabs(r - rk) - 0.007f, col, a * (1 - rk / R) * sstep(spread, spread * 0.6f, std::fabs(ang)));
    }
}
static void tower(V3& c, V2 p, V2 b, float h, double t) {
    if (std::fabs(p.x - b.x) > 0.12f || p.y < b.y - 0.02f || p.y > b.y + h + 0.06f) return;
    V2 tp = b + V2{0, h};
    float d = std::min(sdSeg(p, b + V2{-0.06f, 0}, tp + V2{-0.015f, 0}), sdSeg(p, b + V2{0.06f, 0}, tp + V2{0.015f, 0}));
    for (int k = 0; k < 5; k++) {
        float y0 = b.y + h * k / 5.f, y1 = b.y + h * (k + 1) / 5.f;
        float w0 = 0.06f - 0.045f * k / 5.f, w1 = 0.06f - 0.045f * (k + 1) / 5.f;
        d = std::min(d, sdSeg(p, {b.x - w0, y0}, {b.x + w1, y1}));
        d = std::min(d, sdSeg(p, {b.x + w0, y0}, {b.x - w1, y1}));
    }
    fill(c, d - 0.004f, hx(0x7a8090));
    for (int k = -1; k <= 1; k += 2) ink(c, rbox(p, tp + V2{k * 0.03f, -0.03f}, {0.012f, 0.03f}, 0.004f), WHT, 0.003f);
    bool on = std::fmod(t, 1.0) < 0.5;
    ink(c, len(p - (tp + V2{0, 0.02f})) - 0.012f, on ? RED : hx(0x7a2630), 0.003f);
    if (on) fill(c, len(p - (tp + V2{0, 0.02f})) - 0.03f, RED, 0.2f);
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c = vgrad(p, hx(0x7bc2f2), hx(0xe2f3ff));
    switch (s.sc) {
    case 0: {
        hills(c, p, -0.28f, GRASS);
        ground(c, p, -0.42f, hx(0x5fa456));
        float in = SP(0.0, 0.8, t);
        Face f = pf(t); f.open = t > PH[0][1] && t < PH[0][1] + 1.3; f.look = {0.4f, 0.5f};
        tunnu(c, p, {-0.02f, 0.0f + 0.015f * (float)std::sin(t * 2)}, 1.45f * (0.85f + 0.15f * in), t, f, 0.06f * (float)std::sin(t * 1.5));
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.32f, 0.33f}) - 0.075f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.32f, 0.335f}, qp, BLUE); }
        break; }
    case 1: {  // the mic turns your voice into an electric signal
        hills(c, p, -0.3f, GRASS);
        ground(c, p, -0.42f, hx(0x5fa456));
        V2 h{-0.3f, 0.12f};
        kid(c, p, h, 0.09f, t, true);
        arcs(c, p, h + V2{0.08f, -0.04f}, -0.25f, 0.5f, 0.32f, t, WAVEC, E(V[1], V[1] + 0.5, t));
        float sig = E(V[1] + 1.6, V[1] + 2.4, t);
        Face f = pf(t, true);
        tunnu(c, p, {0.24f, -0.02f}, 1.1f, t, f, -0.15f, sig > 0.5f ? 1 : 0);
        tag(c, p, rl::T_HELLO, h + V2{0.02f, 0.18f}, SP(V[1] + 0.2, 0.5, t), CREAM, INK);
        tag(c, p, rl::T_MIC, {0.3f, -0.33f}, SP(V[1] + 1.2, 0.5, t), CREAM, INK);
        arrow(c, p, {0.17f, -0.3f}, {0.22f, -0.23f}, 0.008f, YEL, SP(V[1] + 1.2, 0.5, t));
        break; }
    case 2: {  // the phone sends invisible radio waves into the air
        hills(c, p, -0.28f, GRASS);
        ground(c, p, -0.42f, hx(0x5fa456));
        V2 o{-0.2f, -0.1f};
        Face f = pf(t, true);
        tunnu(c, p, o, 1.0f, t, f, 0.1f);
        float a = E(V[2] + 0.4, V[2] + 1.0, t);
        arcs(c, p, o + V2{0.0f, 0.22f}, 0.9f, 0.9f, 0.6f, t, hx(0xffffff), a * 0.9f, 5, 0.6f);
        arcs(c, p, o + V2{0.0f, 0.22f}, 0.9f, 0.9f, 0.6f, t + 0.1, WAVEC, a * 0.7f, 5, 0.6f);
        break; }
    case 3: {  // the tower catches them and sends them on
        hills(c, p, -0.28f, GRASS);
        ground(c, p, -0.42f, hx(0x5fa456));
        V2 tb{0.18f, -0.4f};
        tower(c, p, tb, 0.62f, t);
        Face f = pf(t, true);
        V2 o{-0.36f, -0.25f};
        tunnu(c, p, o, 0.6f, t, f, 0.1f);
        V2 top = tb + V2{0, 0.62f};
        arcs(c, p, o + V2{0, 0.13f}, 0.6f, 0.4f, len(top - o) + 0.05f, t, WAVEC, 0.9f, 4, 0.7f);
        arcs(c, p, top, 0.15f, 0.5f, 0.5f, t, WAVEC, E(PH[3][1], PH[3][1] + 0.4, t) * 0.9f, 4, 0.8f);
        tag(c, p, rl::T_TOWER, tb + V2{-0.16f, 0.3f}, SP(V[3] + 0.4, 0.5, t), CREAM, INK);
        break; }
    case 4: {  // tower to tower to the other phone
        hills(c, p, -0.25f, GRASS);
        ground(c, p, -0.42f, hx(0x5fa456));
        V2 pts[5] = {{-0.44f, -0.18f}, {-0.2f, 0.18f}, {0.04f, 0.12f}, {0.27f, 0.2f}, {0.44f, -0.16f}};
        tower(c, p, {-0.2f, -0.4f}, 0.58f, t);
        tower(c, p, {0.04f, -0.4f}, 0.52f, t + 0.3);
        tower(c, p, {0.27f, -0.4f}, 0.6f, t + 0.6);
        for (int i = 0; i < 4; i++) fill(c, sdSeg(p, pts[i], pts[i + 1]) - 0.003f, WAVEC, 0.35f);
        float u = clampf((float)(t - V[4] - 0.3) / (float)(PH[4][1] + 1.2 - V[4] - 0.3), 0, 1) * 4;
        int i = std::min(3, (int)u); float fr = u - i;
        V2 dot = pts[i] + (pts[i + 1] - pts[i]) * fr;
        fill(c, len(p - dot) - 0.03f, YEL, 0.35f);
        ink(c, len(p - dot) - 0.016f, YEL, 0.003f);
        Face f1 = pf(t, true), f2 = pf(t + 1, u >= 4);
        tunnu(c, p, {-0.44f, -0.28f}, 0.5f, t, f1, 0.1f);
        tunnu(c, p, {0.44f, -0.26f}, 0.5f, t, f2, -0.1f, 0, E(PH[4][1] + 1.2, PH[4][1] + 1.5, t));
        break; }
    case 5: {  // the speaker turns it back into a voice
        sunburst(c, p, {0, 0.05f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.55f, 1.2f, hx(0xfff0a0));
        hills(c, p, -0.3f, GRASS);
        ground(c, p, -0.42f, hx(0x5fa456));
        V2 o{0.08f, 0.0f};
        Face f = pf(t, t < PH[5][2]); f.open = t > PH[5][3] - 0.2 && t < PH[5][3] + 1.0;
        tunnu(c, p, o, 1.1f, t, f, -0.08f);
        arcs(c, p, o + V2{-0.04f, 0.22f}, 2.9f, 0.55f, 0.36f, t, WAVEC, E(V[5], V[5] + 0.6, t), 4, 1.0f);
        kid(c, p, {-0.32f, 0.12f}, 0.08f, t, false);
        tag(c, p, rl::T_SPK, {0.3f, 0.32f}, SP(V[5] + 0.4, 0.5, t), CREAM, INK);
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out38/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
