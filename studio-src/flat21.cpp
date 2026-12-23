// s21 "Indradhanush kaise banta hai?" - flat explainer. Character: Boondi (a raindrop).
#include "flat.hpp"
#include "timeline21.hpp"
#include "reel21.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 DROP = hx(0x6cc4ff);
static Face bf(double t, bool happy = false) {
    Face f; f.sep = 0.04f; f.er = 0.022f; f.ey = 0.01f; f.my = -0.035f; f.mw = 0.022f; f.happy = happy;
    f.blink = std::fmod(t, 3.1) < 0.12 ? (float)std::sin(PI * std::fmod(t, 3.1) / 0.12) : 0.f;
    return f;
}
static void boondi(V3& c, V2 p, V2 ctr, float r, const Face& f, float glassy = 0) {
    float d = sdDrop(p, ctr, r);
    if (d > 0.02f) return;
    ink(c, d, mix(DROP, hx(0xd8f0ff), glassy), OW, 1 - 0.35f * glassy);
    fill(c, len(p - (ctr + V2{-r * 0.45f, r * 0.35f})) - r * 0.16f, WHT, 0.8f);
    face(c, (p - ctr) * (0.1f / r), r / 0.1f, f);
}
// rainbow bands: k = 0 violet (inside) .. 6 red (outside); `bands` = how many are drawn (fractional = growing)
static void rainbowArc(V3& c, V2 p, V2 ctr, float rin, float w, float bands, float al = 1) {
    float r = len(p - ctr);
    if (p.y < ctr.y - 0.01f) return;
    for (int k = 0; k < 7; k++) {
        float g = clampf(bands - k, 0, 1);
        if (g <= 0) break;
        float ang = std::atan2(p.y - ctr.y, p.x - ctr.x);
        if (ang < (float)PI * (1 - g)) continue;  // grows from the left foot over the top
        float d = std::fabs(r - (rin + w * (k + 0.5f))) - w * 0.5f;
        fill(c, d, RAINBOW[k], al);
    }
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c;
    switch (s.sc) {
    case 0: {
        c = vgrad(p, hx(0x4f86d8), hx(0xbfe0ff));
        rainbowArc(c, p, {0, -0.42f}, 0.48f, 0.035f, 7, 0.9f);
        ink(c, sdCloud(p, {-0.38f, 0.42f}, 0.06f), WHT, 0.003f);
        hills(c, p, -0.33f, hx(0x5fbf6a)); ground(c, p, -0.42f, hx(0x3e9c52));
        float in = (float)spring(-0.2, 0.9, t);
        Face f = bf(t); f.look = {0.4f, 0.8f}; f.open = t > PH[0][1] && t < PH[0][1] + 1.2;
        boondi(c, p, {0, -0.12f + 0.01f * (float)std::sin(t * 3)}, 0.11f * (0.9f + 0.1f * in), f);
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.25f, 0.1f}) - 0.075f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.25f, 0.105f}, qp, BLUE); }
        break; }
    case 1: {  // after the rain: drops floating everywhere
        c = vgrad(p, hx(0x5d8fd6), hx(0xd3eaff));
        ink(c, sdCloud(p, {-0.3f, 0.44f}, 0.08f), hx(0xe6ecf5), 0.003f);
        sun(c, p, {0.32f, 0.42f}, 0.07f, t);
        for (int i = 0; i < 40; i++) {
            V2 o{((float)rnd(i, 91) - 0.5f) * 1.1f, -0.35f + 0.75f * (float)rnd(i, 92)};
            o.y += 0.012f * (float)std::sin(t * 2 + i);
            float r = 0.008f + 0.008f * (float)rnd(i, 93);
            float app = S(V[1] + rnd(i, 94) * 1.5, V[1] + rnd(i, 94) * 1.5 + 0.3, t);
            if (app > 0) ink(c, sdDrop(p, o, r * app), DROP, 0.002f);
        }
        ground(c, p, -0.42f, hx(0x3e9c52));
        Face f = bf(t, true);
        boondi(c, p, {0.0f, -0.1f}, 0.08f, f);
        break; }
    case 2: {  // light enters the drop and bends
        c = vgrad(p, hx(0x16204a), hx(0x2e3a74));
        stars(c, p, {0, 0}, 0.4f, 0, (float)t);
        V2 ctr{0.05f, -0.12f}; float r = 0.2f;
        Face f = bf(t); f.look = {-1, 0.3f};
        boondi(c, p, ctr, r, f, 0.4f);
        V2 a{-0.55f, 0.02f}, hit{ctr.x - r * 0.95f, -0.05f}, bend = ctr + V2{0.12f, -0.12f};
        float u1 = E(V[2], V[2] + 1.0, t), u2 = E(PH[2][1] - 0.4, PH[2][1] + 0.4, t);
        fill(c, sdSeg(p, a, a + (hit - a) * u1) - 0.011f, WHT);
        if (u2 > 0) fill(c, sdSeg(p, hit, hit + (bend - hit) * u2) - 0.009f, hx(0xfffbe0));
        float hp = SP(PH[2][1], 0.5, t);
        if (hp > 0) fill(c, std::fabs(len(p - hit) - 0.03f * hp) - 0.004f, YEL);
        break; }
    case 3: {  // white splits into 7
        c = vgrad(p, hx(0x16204a), hx(0x2e3a74));
        stars(c, p, {0, 0}, 0.4f, 0, (float)t);
        V2 ctr{-0.1f, 0.0f}; float r = 0.17f;
        V2 a{-0.55f, 0.16f}, hit{ctr.x - r * 0.9f, 0.08f};
        fill(c, sdSeg(p, a, hit) - 0.011f, WHT);
        V2 out0 = ctr + V2{r * 0.6f, -r * 0.5f};
        for (int k = 0; k < 7; k++) {
            float g = E(V[3] + 0.3 + 0.12 * k, V[3] + 0.9 + 0.12 * k, t);
            if (g <= 0) continue;
            float ang = -0.9f + 0.09f * k;
            V2 e = out0 + V2{std::cos(ang), std::sin(ang)} * (0.5f * g);
            fill(c, sdSeg(p, out0, e) - 0.012f, RAINBOW[k]);
        }
        Face f = bf(t, t > PH[3][1]);
        boondi(c, p, ctr, r, f, 0.4f);
        break; }
    case 4: {  // the bow grows band by band
        c = vgrad(p, hx(0x4f86d8), hx(0xbfe0ff));
        float bands = (float)std::clamp((t - (V[4] + 0.1)) / 0.5 + 0.3, 0.0, 7.0);
        rainbowArc(c, p, {0, -0.42f}, 0.4f, 0.045f, bands);
        hills(c, p, -0.33f, hx(0x5fbf6a)); ground(c, p, -0.42f, hx(0x3e9c52));
        Face f = bf(t, true); f.look = {0, 1};
        boondi(c, p, {0, -0.2f}, 0.08f, f);
        break; }
    case 5: {  // sun behind you, rainbow in front
        c = vgrad(p, hx(0x4f86d8), hx(0xd3eaff));
        sunburst(c, p, {0.18f, 0.05f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.7f, 1.1f, hx(0xfff0a0));
        rainbowArc(c, p, {0.22f, -0.38f}, 0.25f, 0.035f, 7);
        hills(c, p, -0.33f, hx(0x5fbf6a)); ground(c, p, -0.42f, hx(0x3e9c52));
        sun(c, p, {-0.42f, -0.2f}, 0.07f, t);
        arrow(c, p, {-0.33f, -0.17f}, {0.0f, 0.02f}, 0.008f, YEL, SP(SC[5] + 0.5, 0.5, t) > 0.05f ? 1.f : 0.f);
        // kid seen from behind, looking at the bow
        V2 k{-0.12f, -0.33f};
        ink(c, rbox(p, k + V2{0, 0.03f}, {0.045f, 0.06f}, 0.02f), RED);
        ink(c, len(p - (k + V2{0, 0.13f})) - 0.04f, hx(0x3b2a20));
        Face f = bf(t, true);
        boondi(c, p, {0.05f, 0.1f + 0.02f * std::fabs((float)std::sin(t * 4))}, 0.07f, f);
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out21/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
