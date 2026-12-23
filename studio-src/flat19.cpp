// s19 "Aasmaan neela kyun hai?" - flat explainer. Character: Suraj (the Sun).
#include "flat.hpp"
#include "timeline19.hpp"
#include "reel19.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static Face sunFace(double t, bool happy = false) {
    Face f; f.sep = 0.055f; f.er = 0.026f; f.ey = 0.02f; f.my = -0.05f; f.mw = 0.032f; f.happy = happy;
    f.blink = std::fmod(t, 2.9) < 0.12 ? (float)std::sin(PI * std::fmod(t, 2.9) / 0.12) : 0.f;
    return f;
}
// coloured scattered dots leaving point o; k = colour index (0..6), u = 0..1 progress
static void scatterDots(V3& c, V2 p, V2 o, double t0, double t, int n, int seed, bool blueOnly = false) {
    for (int i = 0; i < n; i++) {
        double ti = t0 + rnd(i, seed) * 0.9;
        if (t < ti) continue;
        float u = (float)(t - ti);
        int k = blueOnly ? 2 : (int)(rnd(i, seed + 1) * 7) % 7;
        float a = (float)(rnd(i, seed + 2) * 2 * PI), sp = (k <= 2 ? 0.32f : 0.14f) * (0.6f + 0.6f * (float)rnd(i, seed + 3));
        V2 q = o + V2{std::cos(a), std::sin(a)} * (sp * u);
        float al = 1 - sstep(1.2f, 2.0f, u);
        fill(c, len(p - q) - 0.011f, RAINBOW[k], al);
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
        c = vgrad(p, hx(0x2f6fd6), hx(0x9fd3ff));
        for (int i = 0; i < 3; i++) ink(c, sdCloud(p, V2{-0.4f + 0.4f * i + 0.02f * (float)std::sin(t * 0.6 + i), 0.42f - 0.12f * (i % 2) - (i == 1 ? 0.25f : 0.f)} + V2{i == 1 ? 0.3f : 0.f, i == 1 ? 0.5f : 0.f}, 0.05f), WHT, 0.003f);
        hills(c, p, -0.33f, hx(0x5fbf6a)); ground(c, p, -0.42f, hx(0x3e9c52));
        float in = (float)spring(-0.2, 0.9, t);
        sun(c, p, {0.0f, 0.08f}, 0.15f * (0.9f + 0.1f * in), t, nullptr);
        { Face f = sunFace(t); f.look = {0.6f, 0.7f}; f.open = t > PH[0][1] && t < PH[0][1] + 1.2; V2 q = (p - V2{0, 0.08f}) * (1 / 0.15f) * 0.2f; face(c, q, 0.75f, f); }
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.27f, 0.33f}) - 0.08f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.27f, 0.335f}, qp, BLUE); }
        break; }
    case 1: {  // white light splits into 7 colours
        c = vgrad(p, hx(0x101433), hx(0x232858));
        stars(c, p, {0, 0}, 0.7f, 0, (float)t);
        V2 so{-0.36f, 0.3f}, pr{-0.02f, 0.05f};
        float u = E(V[1], V[1] + 0.8, t);
        V2 e = so + (pr - so) * u;
        ink(c, sdSeg(p, so, e) - 0.018f, WHT, 0.003f);
        for (int k = 0; k < 7; k++) {
            double tk = V[1] + 0.9 + k * 0.28;
            float g = E(tk, tk + 0.5, t);
            if (g <= 0) continue;
            float a = -0.62f + 0.075f * k;
            V2 end = pr + V2{std::cos(a), std::sin(a)} * (0.55f * g);
            fill(c, sdSeg(p, pr, end) - 0.012f, RAINBOW[6 - k]);
        }
        const V2 tri[3] = {{-0.09f, -0.05f}, {0.07f, -0.05f}, {-0.01f, 0.16f}};
        ink(c, sdPoly(tri, 3, p), hx(0xbfe6ff), 0.004f, 0.85f);
        sun(c, p, so, 0.09f, t, nullptr);
        { Face f = sunFace(t); f.look = {1, -0.5f}; face(c, (p - so) * (1 / 0.09f) * 0.2f, 0.45f, f); }
        break; }
    case 2: {  // light hits air particles, colours scatter
        c = vgrad(p, hx(0x5d8fd6), hx(0xcfe6ff));
        V2 so{-0.36f, 0.36f};
        sun(c, p, so, 0.08f, t, nullptr);
        { Face f = sunFace(t); f.look = {1, -1}; face(c, (p - so) * (1 / 0.08f) * 0.2f, 0.4f, f); }
        V2 tgt{0.25f, -0.25f};
        float u = E(V[2], V[2] + 1.0, t);
        fill(c, sdSeg(p, so, so + (tgt - so) * u) - 0.014f, WHT, 0.9f);
        for (int i = 0; i < 6; i++) {
            V2 m{-0.25f + 0.11f * i + 0.04f * (float)rnd(i, 3), 0.33f - 0.11f * i + 0.05f * (float)rnd(i, 4)};
            float pulse = 1 + 0.08f * (float)std::sin(t * 6 + i);
            ink(c, len(p - m) - 0.03f * pulse, hx(0xa8b4c8), 0.003f);
            double hit = V[2] + 0.17 * (i + 1);
            scatterDots(c, p, m, hit, t, 10, 100 + i * 7);
        }
        tag(c, p, rl::T_AIR, {0.3f, 0.3f}, SP(V[2] + 0.4, 0.5, t), CREAM, INK);
        break; }
    case 3: {  // blue fills the sky
        float u = E(SC[3], PH[3][1], t);
        c = vgrad(p, mix(hx(0x8fb6e6), hx(0x1f5fd0), u), mix(hx(0xd8ecff), hx(0x6fb6ff), u));
        for (int i = 0; i < 70; i++) {
            float a = (float)(rnd(i, 51) * 2 * PI);
            V2 o{((float)rnd(i, 52) - 0.5f) * 1.2f, -0.2f + 1.1f * (float)rnd(i, 53)};
            V2 q = o + V2{std::cos(a + (float)t), std::sin(a * 1.3f + (float)t * 0.8f)} * 0.03f;
            bool blue = i % 7 != 0;
            fill(c, len(p - q) - 0.009f, blue ? RAINBOW[2] : RAINBOW[(i / 7) % 7], 0.85f * S(SC[3] + rnd(i, 54) * 1.2, SC[3] + rnd(i, 54) * 1.2 + 0.3, t));
        }
        hills(c, p, -0.33f, hx(0x5fbf6a)); ground(c, p, -0.42f, hx(0x3e9c52));
        sun(c, p, {-0.33f, 0.36f}, 0.08f, t, nullptr);
        { Face f = sunFace(t, t > PH[3][1]); face(c, (p - V2{-0.33f, 0.36f}) * (1 / 0.08f) * 0.2f, 0.4f, f); }
        break; }
    case 4: {  // sunset: long path through the air
        float u = E(SC[4], PH[4][2], t);
        c = vgrad(p, mix(hx(0x3d6fd0), hx(0x5b3d8a), u), mix(hx(0x9fd3ff), hx(0xff8c42), u), 0.7f, -0.3f);
        float sy = mixf(0.1f, -0.2f, E(SC[4], SC[5], t));
        V2 so{-0.4f, sy};
        sun(c, p, so, 0.09f, t, nullptr, mix(hx(0xffc93c), hx(0xff7a3c), u));
        { Face f = sunFace(t); f.look = {1, 0}; face(c, (p - so) * (1 / 0.09f) * 0.2f, 0.45f, f); }
        hills(c, p, -0.3f, mix(hx(0x4f9f5a), hx(0x3b3a5a), u)); ground(c, p, -0.4f, mix(hx(0x3e9c52), hx(0x2c2b45), u));
        // little house (the viewer)
        V2 h{0.36f, -0.34f};
        ink(c, rbox(p, h, {0.06f, 0.05f}, 0.004f), hx(0xf2d6a2), 0.003f);
        const V2 roof[3] = {h + V2{-0.08f, 0.045f}, h + V2{0.08f, 0.045f}, h + V2{0, 0.12f}};
        ink(c, sdPoly(roof, 3, p), RED, 0.003f);
        // path: blue peels off early, red/orange arrives
        V2 a = so + V2{0.1f, 0.0f}, b = h + V2{-0.1f, 0.12f};
        float g = E(V[4] + 0.8, V[4] + 2.4, t);
        arrow(c, p, a, a + (b - a) * std::max(0.05f, g), 0.009f, mix(WHT, hx(0xff6a3d), g), g > 0 ? 1.f : 0.f);
        for (int i = 0; i < 14; i++) {
            float ui = (i + 0.5f) / 14.f; if (ui > g) break;
            V2 o = a + (b - a) * ui;
            float rise = (float)(t - (V[4] + 0.8 + ui * 1.6));
            if (rise > 0) fill(c, len(p - (o + V2{0.02f * (float)std::sin(i * 3.f), 0.1f * rise})) - 0.01f, RAINBOW[i % 3], 1 - sstep(0.6f, 1.2f, rise));
        }
        tag(c, p, rl::T_LONG, (a + b) * 0.5f + V2{0, -0.07f}, SP(PH[4][1], 0.5, t), CREAM, INK);
        break; }
    case 5: {  // payoff: red sunset + sunburst
        c = vgrad(p, hx(0x4a2a7a), hx(0xff7a3c), 0.8f, -0.3f);
        sunburst(c, p, {0, -0.05f}, (float)t * 0.3f, SP(SC[5], 0.8, t), 1.2f, hx(0xffc04d));
        V2 so{0, -0.05f};
        sun(c, p, so, 0.15f, t, nullptr, hx(0xff8a3c));
        { Face f = sunFace(t, t < PH[5][1]); f.look = {0, -0.5f}; face(c, (p - so) * (1 / 0.15f) * 0.2f, 0.75f, f); }
        hills(c, p, -0.3f, hx(0x3b2a5a)); ground(c, p, -0.4f, hx(0x2c2140));
        for (int i = 0; i < 3; i++) {  // birds
            V2 b{-0.3f + 0.12f * i + 0.05f * (float)(t - SC[5]), 0.3f + 0.05f * (i % 2)};
            V2 q = p - b; float w = 0.03f * (1 + 0.3f * (float)std::sin(t * 8 + i));
            fill(c, std::min(sdSeg(q, {-w, 0.01f}, {0, 0}), sdSeg(q, {0, 0}, {w, 0.01f})) - 0.004f, INK);
        }
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out19/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
