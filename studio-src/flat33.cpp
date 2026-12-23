// s33 "Mount Everest par insaan zinda kaise rehta hai?" - flat explainer. Characters: Everest (a snowy peak) and Chotu (a climber).
#include "flat.hpp"
#include "timeline33.hpp"
#include "reel33.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 MTN = hx(0x6b7a99), MTND = hx(0x56637f), SNOW = hx(0xf4f8ff), SUIT = hx(0xff7a1c), SKIN = hx(0xf2c29a), O2 = hx(0x4fb3ff);
static V2 mul(V2 a, V2 b) { return {a.x * b.x, a.y * b.y}; }
static Face ef(double t, bool happy = false) {
    Face f; f.sep = 0.05f; f.er = 0.02f; f.ey = 0.0f; f.my = -0.035f; f.mw = 0.022f; f.happy = happy;
    f.blink = std::fmod(t, 3.3) < 0.12 ? (float)std::sin(PI * std::fmod(t, 3.3) / 0.12) : 0.f;
    return f;
}
// peak with snow cap above `snowY`
static float sdPeak(V2 p, V2 tip, float w, float base) {
    float hh = tip.y - base;
    float u = clampf((tip.y - p.y) / hh, 0, 1);
    return std::max(std::fabs(p.x - tip.x) - w * u, std::max(base - p.y, p.y - tip.y)) * 0.8f;
}
static void peak(V3& c, V2 p, V2 tip, float w, float base, V3 col, float snow = 0.35f) {
    float d = sdPeak(p, tip, w, base);
    ink(c, d, col);
    float sy = tip.y - (tip.y - base) * snow + 0.015f * std::sin(p.x * 50);
    fill(c, std::max(d, sy - p.y), SNOW);
    fill(c, std::max(d, -(p.x - tip.x) - 0.0f), MTND, 0.25f);
}
static void range(V3& c, V2 p, float base) {
    peak(c, p, {-0.42f, 0.0f}, 0.3f, base, hx(0x8794b0), 0.3f);
    peak(c, p, {0.4f, 0.04f}, 0.3f, base, hx(0x8794b0), 0.3f);
}
// Chotu the climber: puffy orange suit, goggles, backpack with O2 cylinder, optional mask
static void chotu(V3& c, V2 p, V2 o, float s, double t, Face f, bool mask, float lean = 0) {
    V2 q = rot(p - o, lean) * (1.f / s);
    if (len(q) > 0.3f) return;
    float step = (float)std::sin(t * 5);
    ink(c, rbox(q, {-0.03f + 0.02f * step, -0.17f}, {0.022f, 0.05f}, 0.018f) * s, hx(0x2b2f45));
    ink(c, rbox(q, {0.03f - 0.02f * step, -0.17f}, {0.022f, 0.05f}, 0.018f) * s, hx(0x2b2f45));
    ink(c, rbox(q, {-0.085f, -0.04f}, {0.03f, 0.07f}, 0.02f) * s, hx(0x3f5f9f));  // backpack
    ink(c, rbox(q, {-0.11f, -0.02f}, {0.014f, 0.06f}, 0.012f) * s, O2, 0.003f);   // cylinder
    ink(c, rbox(q, {0, -0.06f}, {0.065f, 0.08f}, 0.04f) * s, SUIT);
    for (int k = 0; k < 3; k++) fill(c, (std::fabs(q.y + 0.1f - 0.035f * k) - 0.002f) * s, hx(0xd85a10), rbox(q, {0, -0.06f}, {0.065f, 0.08f}, 0.04f) < 0 ? 0.6f : 0.f);
    ink(c, (len(q - V2{0, 0.07f}) - 0.06f) * s, SUIT);  // hood
    ink(c, (len(q - V2{0.008f, 0.065f}) - 0.043f) * s, SKIN, 0.003f);
    fill(c, rbox(q, {0.008f, 0.08f}, {0.04f, 0.013f}, 0.012f) * s, hx(0x2b2f45));  // goggles
    fill(c, (len(q - V2{-0.008f, 0.08f}) - 0.009f) * s, hx(0x7fd0ff));
    fill(c, (len(q - V2{0.024f, 0.08f}) - 0.009f) * s, hx(0x7fd0ff));
    if (mask) { ink(c, (len(mul(q - V2{0.01f, 0.045f}, V2{1.f, 1.3f})) - 0.022f) * s, hx(0x5a6070), 0.002f);
        fill(c, sdSeg(q, {-0.005f, 0.035f}, {-0.1f, 0.0f}) * s - 0.003f, hx(0x5a6070)); }
    else { f.ey = 0.0f; f.er = 0.0f; f.my = 0.04f; f.mw = 0.012f; face(c, q - V2{0.008f, 0.0f}, s, f); }
}
static void snowfall(V3& c, V2 p, double t, int n, float sp) {
    for (int i = 0; i < n; i++) {
        float u = (float)std::fmod(t * sp * (0.6 + 0.4 * rnd(i, 51)) + rnd(i, 52), 1.0);
        V2 o{((float)rnd(i, 53) - 0.5f) * 1.1f + 0.1f * std::sin((float)t + i) - 0.3f * u * sp, 0.55f - 1.1f * u};
        fill(c, len(p - o) - 0.006f, WHT, 0.85f);
    }
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c = vgrad(p, hx(0x3c7fd6), hx(0xd6ecff));
    switch (s.sc) {
    case 0: {
        range(c, p, -0.36f);
        float in = (float)spring(-0.2, 0.9, t);
        V2 tip{0, 0.32f * (0.9f + 0.1f * in)};
        peak(c, p, tip, 0.42f, -0.36f, MTN);
        Face f = ef(t); f.open = t > PH[0][1] && t < PH[0][1] + 1.2; f.look = {0.3f, 0.5f};
        face(c, (p - V2{0, 0.0f}) * (1.f / 1.4f), 1.4f, f);
        ground(c, p, -0.36f, SNOW);
        snowfall(c, p, t, 25, 0.15f);
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.3f, 0.33f}) - 0.075f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.3f, 0.335f}, qp, BLUE); }
        break; }
    case 1: {  // 8,849 m: height ruler
        range(c, p, -0.38f);
        V2 tip{0.06f, 0.36f};
        peak(c, p, tip, 0.45f, -0.38f, MTN);
        Face f = ef(t, true);
        face(c, (p - V2{0.06f, -0.02f}) * (1.f / 1.3f), 1.3f, f);
        ground(c, p, -0.38f, SNOW);
        float g = E(V[1] + 0.2, V[1] + 1.8, t);
        V2 rb{-0.38f, -0.38f};
        float rh = (tip.y - rb.y) * g;
        ink(c, rbox(p, rb + V2{0, rh * 0.5f}, {0.012f, rh * 0.5f + 0.006f}, 0.006f), YEL, 0.003f);
        for (int k = 0; k <= 9; k++) { float yy = rb.y + (tip.y - rb.y) * k / 9.f; if (yy <= rb.y + rh) fill(c, sdSeg(p, {rb.x - 0.03f, yy}, {rb.x + 0.012f, yy}) - 0.003f, INK); }
        fill(c, std::fabs(p.y - tip.y) - 0.002f, WHT, g >= 1 && p.x > rb.x && p.x < tip.x ? 0.8f : 0.f);
        tag(c, p, rl::T_M, {rb.x + 0.02f, tip.y + 0.05f}, SP(V[1] + 1.8, 0.5, t), YEL, INK);
        flag(c, p, tip, SP(PH[1][2], 0.6, t) * 0.5f, t);
        // a plane cruising near the top, for scale
        V2 pl{-0.6f + (float)std::fmod((t - SC[1]) * 0.12, 1.2), 0.44f};
        ink(c, rbox(p, pl, {0.04f, 0.008f}, 0.008f), WHT, 0.002f);
        break; }
    case 2: {  // thin air: O2 dots, sea level vs top
        c = vgrad(p, hx(0x274a8a), hx(0x9cc6f0));
        V2 a{-0.22f, -0.05f}, b{0.22f, -0.05f};
        float ga = SP(V[2] + 0.2, 0.6, t), gb = SP(PH[2][1], 0.6, t);
        for (int side = 0; side < 2; side++) {
            V2 o = side ? b : a; float g = side ? gb : ga;
            if (g <= 0) continue;
            float d = len(p - o) - 0.18f * g;
            ink(c, d, side ? hx(0xdbe8ff) : hx(0xbfe6ff), 0.005f);
            int n = side ? 10 : 30;
            if (d < 0) for (int i = 0; i < n; i++) {
                V2 q = o + V2{0.14f * std::sin(i * 2.4f + (float)t * (0.5f + 0.1f * (i % 3))), 0.14f * std::cos(i * 1.7f + (float)t * 0.6f)} * g;
                ink(c, len(p - q) - 0.016f, O2, 0.002f);
            }
            tag(c, p, side ? rl::T_TOP : rl::T_SEA, o + V2{0, -0.24f}, g, CREAM, INK);
        }
        if (gb > 0) {  // tiny peak icon over the right jar, wave icon over the left
            peak(c, p, b + V2{0, 0.3f}, 0.06f, b.y + 0.22f, MTN, 0.4f);
            fill(c, std::fabs(p.y - (a.y + 0.25f) - 0.012f * std::sin(p.x * 60)) - 0.004f, hx(0x3f8fd8), std::fabs(p.x - a.x) < 0.07f ? 1.f : 0.f);
        }
        break; }
    case 3: {  // slow climb camp to camp, with oxygen
        auto path = [](float u) {  // zigzag up the slope
            float seg = u * 4; int k = std::min(3, (int)seg); float f = seg - k;
            V2 pts[5] = {{-0.35f, -0.36f}, {0.12f, -0.22f}, {-0.2f, -0.05f}, {0.1f, 0.1f}, {-0.05f, 0.24f}};
            return pts[k] + (pts[k + 1] - pts[k]) * f;
        };
        peak(c, p, {0.0f, 0.42f}, 0.6f, -0.4f, MTN, 0.6f);
        ground(c, p, -0.4f, SNOW);
        for (int j = 0; j < 40; j++) { float u0 = j / 40.f; if (j % 2) continue; fill(c, sdSeg(p, path(u0), path(u0 + 1 / 40.f)) - 0.003f, hx(0x8a5a3a), 0.7f); }
        for (int k = 0; k < 4; k++) {  // tents
            V2 tc = path(k / 4.f) + V2{0.04f, 0.0f};
            float dt = std::max(std::fabs(p.x - tc.x) * 1.2f + (p.y - tc.y) - 0.04f, tc.y - p.y);
            ink(c, dt, k % 2 ? YEL : RED, 0.003f);
        }
        tag(c, p, rl::T_BASE, path(0) + V2{0.17f, -0.03f}, SP(V[3] + 0.3, 0.5, t), CREAM, INK);
        float u = E(V[3] + 0.3, SC[4] - 0.3, t) * 0.95f;
        Face f = ef(t, true);
        chotu(c, p, path(u) + V2{0, 0.06f}, 0.6f, t, f, t > PH[3][1]);
        break; }
    case 4: {  // the cold: down suit, sherpa leading on a rope
        c = vgrad(p, hx(0x6f8fc0), hx(0xe6f0ff));
        peak(c, p, {0.0f, 0.5f}, 0.9f, -0.4f, hx(0x8794b0), 0.9f);
        snowfall(c, p, t, 60, 0.4f);
        V2 sh{0.2f, -0.08f}, ch{-0.15f, -0.14f};
        fill(c, sdSeg(p, sh + V2{-0.05f, -0.03f}, ch + V2{0.06f, -0.03f}) - 0.004f, YEL);
        Face f = ef(t, false); f.happy = true;
        chotu(c, p, ch, 0.95f, t, f, true, 0.05f);
        float sp = SP(PH[4][1], 0.6, t);
        if (sp > 0) {
            Face sf; sf.happy = true;
            chotu(c, p, sh, 0.95f * sp, t + 1, sf, false, 0.05f);
            tag(c, p, rl::T_SHERPA, sh + V2{0, 0.2f}, sp, CREAM, INK);
        }
        // thermometer
        V2 th{-0.38f, 0.14f};
        ink(c, rbox(p, th, {0.02f, 0.12f}, 0.02f), WHT, 0.003f);
        ink(c, len(p - (th + V2{0, -0.13f})) - 0.032f, hx(0x3f8fd8), 0.003f);
        fill(c, rbox(p, th + V2{0, -0.1f}, {0.009f, 0.03f}, 0.009f), hx(0x3f8fd8));
        tag(c, p, rl::T_COLD, th + V2{0.1f, 0.12f}, SP(V[4] + 0.6, 0.5, t), hx(0xbfe6ff), INK);
        break; }
    case 5: {  // summit!
        sunburst(c, p, {0, 0.12f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.6f, 1.2f, hx(0xfff0a0));
        range(c, p, -0.42f);
        V2 tip{0, 0.06f};
        peak(c, p, tip, 0.5f, -0.42f, MTN, 0.7f);
        Face f = ef(t, true); f.happy = t < PH[5][2];
        chotu(c, p, tip + V2{-0.03f, 0.13f}, 0.75f, t, f, false);
        flag(c, p, tip + V2{0.035f, -0.035f}, 0.65f, t);
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out33/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
