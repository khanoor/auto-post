// s28 "Patang kaise udti hai? Makar Sankranti special" - flat explainer. Character: Patangi (a kite).
#include "flat.hpp"
#include "timeline28.hpp"
#include "reel28.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 KC[6] = {hx(0xff4d6d), hx(0xffc83d), hx(0x3fbf7f), hx(0x4f8bff), hx(0xb06cff), hx(0xff8a3d)};
static Face kf(double t, bool happy = false) {
    Face f; f.sep = 0.04f; f.er = 0.018f; f.ey = 0.01f; f.my = -0.03f; f.mw = 0.02f; f.happy = happy;
    f.blink = std::fmod(t, 3.1) < 0.12 ? (float)std::sin(PI * std::fmod(t, 3.1) / 0.12) : 0.f;
    return f;
}
// diamond kite: ctr, half-size s, tilt (radians), two colours; tail wiggles; face optional
static void patang(V3& c, V2 p, V2 ctr, float s, float tilt, double t, V3 a, V3 b, const Face* f) {
    V2 q = rot(p - ctr, -tilt) * (1.f / s);
    // tail
    float tw = 1e9f; V2 prev{0, -1.f};
    for (int i = 1; i <= 8; i++) {
        V2 nx{0.12f * (float)std::sin(t * 4 - i * 0.8), -1.f - 0.18f * i};
        tw = std::min(tw, sdSeg(q, prev, nx));
        if (i % 2 == 0) { V2 bq = q - nx; fill(c, (std::min(len(bq - V2{-0.06f, 0}), len(bq - V2{0.06f, 0})) - 0.055f) * s, i % 4 ? a : b); }
        prev = nx;
    }
    fill(c, (tw - 0.012f) * s, INK);
    if (std::fabs(q.x) + std::fabs(q.y) * 0.8f > 1.3f) return;
    float d = (std::fabs(q.x) + std::fabs(q.y) * 0.8f - 0.8f) * 0.7f;
    ink(c, d * s, q.x * q.y > 0 ? a : b, 0.004f);
    if (d < 0) { fill(c, (std::fabs(q.x) - 0.012f) * s, INK, 0.7f); fill(c, (std::fabs(q.y - 0.25f) - 0.012f) * s, INK, 0.5f); }
    if (f) { Face ff = *f; face(c, (q - V2{0, 0.02f}) * (0.1f / 0.75f), s * 0.75f / 0.1f, ff); }
}
static void rooftops(V3& c, V2 p, float y0) {
    for (int i = -3; i <= 3; i++) {
        float x0 = i * 0.17f, h = y0 + 0.06f * (float)rnd(i + 10, 55);
        float d = sdBox(p - V2{x0, h - 0.3f}, {0.075f, 0.3f});
        fill(c, d, mix(hx(0xd96b4a), hx(0xe9b07a), (float)rnd(i + 10, 56)));
        fill(c, std::fabs(d) - 0.003f, INK, 0.6f);
        for (int k = 0; k < 2; k++) fill(c, sdBox(p - V2{x0 - 0.03f + 0.06f * k, h - 0.06f}, {0.015f, 0.02f}), hx(0x5a3a2a));
    }
}
static void windLines(V3& c, V2 p, double t, float al, float y0 = -0.2f, float y1 = 0.3f) {
    for (int i = 0; i < 6; i++) {
        float yy = y0 + (y1 - y0) * i / 5.f;
        float x0 = (float)std::fmod(t * 0.5 + rnd(i, 61), 1.4) - 0.7f;
        fill(c, sdSeg(p, {x0, yy}, {x0 + 0.15f, yy}) - 0.004f, WHT, al * 0.7f);
    }
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c = vgrad(p, hx(0x3f9ae8), hx(0xcbeaff));
    switch (s.sc) {
    case 0: {
        windLines(c, p, t, 0.8f);
        float in = (float)spring(-0.2, 0.9, t);
        Face f = kf(t); f.open = t > PH[0][1] && t < PH[0][1] + 1.2; f.look = {0.4f, 0.5f};
        patang(c, p, {0, 0.12f + 0.02f * (float)std::sin(t * 2)}, 0.16f * (0.9f + 0.1f * in), 0.1f * (float)std::sin(t * 1.4), t, KC[0], KC[1], &f);
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.3f, 0.3f}) - 0.075f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.3f, 0.305f}, qp, RED); }
        break; }
    case 1: {  // Sankranti sky full of kites
        sun(c, p, {0.34f, 0.38f}, 0.07f, t);
        for (int i = 0; i < 9; i++) {
            float g = SP(V[1] + 0.15 * i, 0.5, t);
            if (g <= 0) continue;
            V2 o{-0.42f + 0.105f * i, -0.05f + 0.32f * (float)rnd(i, 63) + 0.02f * (float)std::sin(t * 2 + i)};
            patang(c, p, o, 0.045f * g, 0.2f * (float)std::sin(t + i), t + i, KC[i % 6], KC[(i + 2) % 6], nullptr);
        }
        rooftops(c, p, -0.3f);
        tag(c, p, rl::T_KAI, {0, -0.17f}, SP(PH[1][1], 0.6, t), YEL, RED);
        break; }
    case 2: {  // tilted kite, wind hits underneath and pushes up
        V2 kc{0.05f, 0.06f};
        float tilt = -0.5f;
        for (int i = 0; i < 4; i++) {  // wind arrows hitting the underside and bouncing down
            float g = E(V[2] + 0.2 + 0.2 * i, V[2] + 0.8 + 0.2 * i, t);
            V2 a{-0.5f, -0.12f + 0.06f * i}, h = kc + V2{-0.07f + 0.04f * i, -0.06f + 0.04f * i};
            arrow(c, p, a, a + (h - a) * std::max(0.05f, g), 0.008f, WHT, g > 0 ? 1.f : 0.f);
            float g2 = E(PH[2][1], PH[2][1] + 0.6, t);
            if (g2 > 0) arrow(c, p, h, h + V2{0.08f, -0.12f} * g2, 0.006f, hx(0xdff2ff), 0.8f);
        }
        tag(c, p, rl::T_WIND, {-0.42f, -0.2f}, SP(V[2] + 0.4, 0.5, t), CREAM, BLUE);
        Face f = kf(t, t > PH[2][2]);
        patang(c, p, kc, 0.15f, tilt, t, KC[3], KC[1], &f);
        float up = SP(PH[2][2], 0.6, t);
        if (up > 0) { arrow(c, p, kc + V2{0.02f, 0.16f}, kc + V2{0.02f, 0.16f + 0.18f * up}, 0.014f, YEL, 1);
            tag(c, p, rl::T_PUSH, kc + V2{0.2f, 0.3f}, up, YEL, INK); }
        break; }
    case 3: {  // the string holds it
        rooftops(c, p, -0.3f);
        V2 hand{-0.3f, -0.18f}, kc{0.2f, 0.25f};
        // kid on the roof
        ink(c, rbox(p, hand + V2{-0.04f, -0.06f}, {0.045f, 0.06f}, 0.02f), hx(0xffc83d));
        ink(c, len(p - (hand + V2{-0.04f, 0.05f})) - 0.04f, hx(0xf2c29a));
        fill(c, std::max(len(p - (hand + V2{-0.04f, 0.065f})) - 0.04f, -(p.y - (hand.y + 0.07f))), hx(0x3b2a20));
        { Face kk; kk.sep = 0.016f; kk.er = 0.007f; kk.ey = -0.003f; kk.my = -0.018f; kk.mw = 0.008f; kk.happy = true; kk.cheek = 1;
          face(c, p - (hand + V2{-0.04f, 0.05f}), 1, kk); }
        float sag = 0.04f * (1 - SP(V[3] + 0.6, 0.5, t));
        float ds = 1e9f;
        for (int k = 0; k < 12; k++) {
            float u0 = k / 12.f, u1 = (k + 1) / 12.f;
            V2 a = hand + (kc - hand) * u0 - V2{0, sag * 4 * u0 * (1 - u0)}, b = hand + (kc - hand) * u1 - V2{0, sag * 4 * u1 * (1 - u1)};
            ds = std::min(ds, sdSeg(p, a, b));
        }
        fill(c, ds - 0.003f, WHT);
        Face f = kf(t, true);
        patang(c, p, kc + V2{0.01f * (float)std::sin(t * 3), 0}, 0.12f, -0.4f, t, KC[4], KC[1], &f);
        float tp = SP(V[3] + 0.8, 0.6, t);
        if (tp > 0) { V2 m = hand + (kc - hand) * 0.55f; arrow(c, p, m, m - (kc - hand) * 0.25f * tp, 0.012f, RED, 1); tag(c, p, rl::T_PULL, m + V2{0.12f, -0.07f}, tp, CREAM, RED); }
        break; }
    case 4: {  // both together -> high
        windLines(c, p, t, 0.7f);
        float rise = E(V[4], SC[5] - 0.2, t);
        V2 kc{0.08f, 0.0f + 0.22f * rise};
        V2 hand{-0.38f, -0.42f};
        fill(c, sdSeg(p, hand, kc) - 0.003f, WHT);
        Face f = kf(t, true);
        patang(c, p, kc, 0.12f, -0.4f, t, KC[2], KC[0], &f);
        float g1 = SP(V[4] + 0.3, 0.5, t), g2 = SP(V[4] + 0.8, 0.5, t);
        if (g1 > 0) { arrow(c, p, kc + V2{0.0f, 0.13f}, kc + V2{0.0f, 0.13f + 0.16f * g1}, 0.013f, YEL, 1); tag(c, p, rl::T_PUSH, kc + V2{0.17f, 0.25f}, g1, YEL, INK); }
        if (g2 > 0) { V2 dir = (hand - kc) * (1.f / len(hand - kc)); arrow(c, p, kc + dir * 0.13f, kc + dir * (0.13f + 0.16f * g2), 0.013f, RED, 1);
            tag(c, p, rl::T_PULL, kc + dir * 0.32f + V2{0.12f, 0}, g2, CREAM, RED); }
        break; }
    case 5: {
        sunburst(c, p, {0, 0.06f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.7f, 1.2f, hx(0xfff0a0));
        for (int i = 0; i < 6; i++) {
            V2 o{-0.42f + 0.17f * i, 0.36f - 0.06f * (i % 2) + 0.02f * (float)std::sin(t * 2 + i)};
            patang(c, p, o, 0.035f, 0.2f * (float)std::sin(t + i), t + i, KC[i % 6], KC[(i + 3) % 6], nullptr);
        }
        rooftops(c, p, -0.32f);
        Face f = kf(t, t < PH[5][2]);
        patang(c, p, {0, 0.04f + 0.03f * (float)std::sin(t * 2.5)}, 0.15f, 0.1f * (float)std::sin(t * 1.8), t, KC[0], KC[1], &f);
        tag(c, p, rl::T_KAI, {0, -0.2f}, SP(SC[5] + 0.4, 0.6, t), YEL, RED);
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out28/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
