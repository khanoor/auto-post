// s42 "Taare tim-timaate kyun hain?" - flat explainer. Character: Chamku (a star).
#include "flat.hpp"
#include "timeline42.hpp"
#include "reel42.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 STAR = hx(0xffd84a), STARD = hx(0xf0a020), NIGHT = hx(0x0f1640), NIGHT2 = hx(0x2a2f6e), SPACE = hx(0x070a1c), BEAM = hx(0xfff3b0);
static Face cf(double t, bool happy = false) {
    Face f; f.sep = 0.045f; f.er = 0.022f; f.ey = 0.01f; f.my = -0.035f; f.mw = 0.022f; f.happy = happy;
    f.blink = std::fmod(t, 3.3) < 0.12 ? (float)std::sin(PI * std::fmod(t, 3.3) / 0.12) : 0.f;
    return f;
}
static float sdStar(V2 q, float r) {  // 5-point star, radius r
    V2 v[10];
    for (int k = 0; k < 10; k++) v[k] = rot(V2{0, k % 2 ? r * 0.48f : r}, -k * 0.6283f);
    return sdPoly(v, 10, q);
}
// Chamku: tw = twinkle wobble 0..1
static void chamku(V3& c, V2 p, V2 o, float s, double t, const Face& f, float tw = 0) {
    V2 q = (p - o) * (1.f / s);
    if (len(q) > 0.32f) return;
    float wob = 1 + tw * 0.12f * (float)std::sin(t * 23) * (float)std::sin(t * 9.7);
    fill(c, (len(q) - 0.25f * wob) * s, hx(0xfff6c8), 0.07f * (1 + tw) * (1 - sstep(0.1f, 0.25f, len(q))));
    ink(c, sdStar(q, 0.2f * wob) * s, mix(STAR, WHT, tw * 0.3f * (0.5f + 0.5f * (float)std::sin(t * 31))));
    fill(c, (sdStar(q - V2{0.01f, -0.012f}, 0.13f * wob)) * s, STARD, 0.25f);
    face(c, q - V2{0, -0.01f}, s, f);
}
static void sky(V3& c, V2 p, double t, float tw) {
    for (int i = 0; i < 70; i++) {
        V2 sp{(float)rnd(i, 7) * 1.2f - 0.6f, (float)rnd(i, 9) * 2.0f - 1.0f};
        float r = 0.002f + 0.004f * (float)rnd(i, 11);
        float b = 0.6f + 0.4f * (float)std::sin(t * (2 + 5 * tw) * (1 + rnd(i, 13)) + i);
        fill(c, len(p - sp) - r, WHT, b);
    }
}
static void kid(V3& c, V2 p, V2 b, double t) {  // a child on the ground looking up
    fill(c, sdSeg(p, b + V2{-0.02f, 0}, b + V2{-0.02f, 0.08f}) - 0.012f, hx(0x3a3f5c));
    fill(c, sdSeg(p, b + V2{0.02f, 0}, b + V2{0.02f, 0.08f}) - 0.012f, hx(0x3a3f5c));
    ink(c, rbox(p, b + V2{0, 0.13f}, {0.04f, 0.055f}, 0.018f), hx(0xe0574a), 0.003f);
    fill(c, sdSeg(p, b + V2{0.03f, 0.16f}, b + V2{0.08f, 0.24f}) - 0.01f, hx(0xe0574a));
    ink(c, len(p - (b + V2{0, 0.22f})) - 0.04f, hx(0xf2c29a), 0.003f);
    fill(c, len(p - (b + V2{0.012f, 0.228f})) - 0.006f, INK);
    fill(c, len(p - (b + V2{0.03f, 0.226f})) - 0.006f, INK);
    fill(c, std::max(len(p - (b + V2{-0.005f, 0.232f})) - 0.041f, -(p.y - b.y - 0.24f)), INK);
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c = vgrad(p, NIGHT, NIGHT2);
    switch (s.sc) {
    case 0: {
        sky(c, p, t, 0.5f);
        hills(c, p, -0.32f, hx(0x1f3b4a));
        float in = SP(0.0, 0.8, t);
        Face f = cf(t); f.open = t > PH[0][1] && t < PH[0][1] + 1.3; f.look = {0.4f, 0.5f};
        chamku(c, p, {0.0f, 0.02f + 0.015f * (float)std::sin(t * 2)}, 1.4f * (0.85f + 0.15f * in), t, f, 0.6f);
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.33f, 0.3f}) - 0.07f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.33f, 0.305f}, qp * 0.9f, BLUE); }
        break; }
    case 1: {  // stars are suns, far away
        c = vgrad(p, SPACE, NIGHT);
        sky(c, p, t, 0);
        float g = E(V[1] + 0.3, V[1] + 1.4, t);
        sun(c, p, {-0.22f, 0.08f}, 0.16f, t);
        Face f = cf(t, true);
        chamku(c, p, V2{-0.22f, 0.08f} * (1 - g) + V2{0.36f, 0.3f} * g, 0.9f * (1 - g) + 0.25f * g, t, f);
        if (g > 0.95f) arrow(c, p, {-0.02f, -0.2f}, {0.3f, 0.2f}, 0.008f, hx(0x9fb4ff), E(V[1] + 1.4, V[1] + 1.8, t));
        tag(c, p, rl::T_SUN, {-0.22f, -0.18f}, SP(V[1] + 0.4, 0.5, t), CREAM, INK);
        tag(c, p, rl::T_FAR, {0.25f, -0.0f}, SP(V[1] + 1.6, 0.5, t), CREAM, INK);
        break; }
    case 2: {  // the light travels trillions of km
        c = vgrad(p, SPACE, NIGHT);
        sky(c, p, t, 0);
        chamku(c, p, {-0.0f, 0.4f}, 0.45f, t, cf(t, true));
        earth(c, p, {0.0f, -0.42f}, 0.14f, t);
        for (int k = 0; k < 7; k++) {  // light packets flying down
            float u = (float)std::fmod((t - V[2]) * 0.5 + k / 7.0, 1.0);
            V2 pt{0.008f * (float)std::sin(k * 2.f), 0.34f - 0.64f * u};
            fill(c, len(p - pt) - 0.016f, BEAM, E(V[2], V[2] + 0.5, t));
            fill(c, len(p - pt) - 0.035f, BEAM, 0.25f * E(V[2], V[2] + 0.5, t));
        }
        tag(c, p, rl::T_KM, {0.25f, 0.05f}, SP(V[2] + 0.8, 0.5, t), CREAM, INK);
        break; }
    case 3: {  // through the moving layers of air
        c = vgrad(p, SPACE, NIGHT2);
        sky(c, p, t, 0);
        float on = E(V[3] + 0.8, V[3] + 1.6, t);
        for (int l = 0; l < 4; l++) {
            float y0 = 0.12f - 0.12f * l, w = y0 + 0.025f * (float)std::sin(p.x * (6 + l) + t * (1.5 + 0.6 * l) + l);
            V3 col = mix(hx(0x7ab8ff), hx(0xbfe3ff), l / 3.f);
            if (p.y < w && p.y > w - 0.12f) fill(c, -1, col, 0.22f + 0.06f * l);
            fill(c, std::fabs(p.y - w) - 0.003f, WHT, 0.5f * on);
        }
        // beam wobbling as it crosses the layers
        float bx = 0.0f;
        if (p.y < 0.36f && p.y > -0.4f) {
            float wob = p.y < 0.18f ? on * 0.04f * (float)std::sin(p.y * 25 + t * 5) * (0.18f - p.y) * 3 : 0.f;
            fill(c, std::fabs(p.x - bx - wob) - 0.01f, BEAM, 0.9f);
        }
        chamku(c, p, {0.0f, 0.42f}, 0.4f, t, cf(t));
        fill(c, p.y + 0.4f, hx(0x1f3b4a));
        tag(c, p, rl::T_AIR, {-0.28f, 0.22f}, SP(V[3] + 1.0, 0.5, t), CREAM, INK);
        break; }
    case 4: {  // the star looks like it twinkles
        sky(c, p, t, 1);
        hills(c, p, -0.3f, hx(0x1f3b4a));
        ground(c, p, -0.4f, hx(0x2c4a3a));
        kid(c, p, {-0.22f, -0.4f}, t);
        Face f = cf(t, true);
        chamku(c, p, {0.18f, 0.22f}, 0.8f, t, f, 1);
        text(c, p, rl::T_TIM, {0.18f, -0.02f}, SP(V[4] + 0.8, 0.4, t) * (1 + 0.08f * (float)std::sin(t * 12)), YEL);
        break; }
    case 5: {  // in space no air: no twinkle
        c = vgrad(p, SPACE, NIGHT);
        sky(c, p, 0, 0);
        sunburst(c, p, {0.0f, 0.1f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.25f, 1.0f, hx(0xfff0a0));
        earth(c, p, {-0.3f, -0.38f}, 0.22f, t);
        chamku(c, p, {0.05f, 0.12f}, 1.0f, t, cf(t, true), 0);
        tag(c, p, rl::T_STEADY, {0.05f, -0.12f}, SP(V[5] + 0.6, 0.5, t), CREAM, INK);
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out42/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
