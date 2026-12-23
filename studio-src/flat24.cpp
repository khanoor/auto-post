// s24 "Ped apna khaana kaise banaate hain?" - flat explainer. Character: Patti (a leaf).
#include "flat.hpp"
#include "timeline24.hpp"
#include "reel24.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static V2 mix2(V2 a, V2 b, float u) { return a + (b - a) * u; }
static const V3 LEAF = hx(0x4cbf5a), LEAFD = hx(0x2f8f45), BARK = hx(0x8a5a3a), SOIL = hx(0x6b4a33);
static float sdLeaf(V2 p, V2 ctr, float h, float w, float ang) {
    V2 q = rot(p - ctr, -ang);
    float R = (h * h + w * w) / (2 * w), d0 = R - w;
    return std::max(len(q - V2{d0, 0}), len(q + V2{d0, 0})) - R;
}
static Face lf(double t, bool happy = false) {
    Face f; f.sep = 0.045f; f.er = 0.022f; f.ey = 0.02f; f.my = -0.03f; f.mw = 0.022f; f.happy = happy;
    f.blink = std::fmod(t, 3.0) < 0.12 ? (float)std::sin(PI * std::fmod(t, 3.0) / 0.12) : 0.f;
    return f;
}
static void patti(V3& c, V2 p, V2 ctr, float s, double t, Face f, float glow = 0) {
    float ang = 0.08f * (float)std::sin(t * 1.7);
    float d = sdLeaf(p, ctr, 0.16f * s, 0.1f * s, ang);
    ink(c, sdSeg(p, ctr + rot(V2{0, -0.15f * s}, ang), ctr + rot(V2{0.02f * s, -0.24f * s}, ang)) - 0.008f * s, LEAFD, 0.003f);
    if (glow > 0) fill(c, d - 0.03f * glow, hx(0xfff3a0), 0.5f * glow);
    ink(c, d, mix(LEAF, hx(0x8fe07a), glow * 0.5f));
    V2 q = rot(p - ctr, -ang);
    if (d < 0) fill(c, std::fabs(q.x) - 0.003f * s, LEAFD, 0.6f);
    if (d < 0) for (int k = -2; k <= 2; k++) { float yy = k * 0.05f * s; fill(c, sdSeg(q, {0, yy}, {0.06f * s * (q.x < 0 ? -1.f : 1.f), yy + 0.04f * s}) - 0.002f * s, LEAFD, 0.45f); }
    face(c, q * (1.f / s), s, f);
}
static void tree(V3& c, V2 p, V2 base, float s, double t) {
    ink(c, rbox(p, base + V2{0, 0.15f * s}, {0.035f * s, 0.15f * s}, 0.01f), BARK);
    for (int i = 0; i < 4; i++) {
        V2 o = base + V2{(-0.09f + 0.06f * i) * s, (0.36f + 0.05f * (i % 2)) * s};
        ink(c, len(p - o) - 0.11f * s, i % 2 ? hx(0x3fa64f) : hx(0x48b858));
    }
}
static void bubble(V3& c, V2 p, V2 o, float r, int lab, V3 col, float al = 1) {
    if (al <= 0) return;
    ink(c, len(p - o) - r, col, 0.003f, al);
    fill(c, len(p - (o + V2{-r * 0.35f, r * 0.35f})) - r * 0.2f, WHT, 0.6f * al);
    text(c, p, lab, o, r / 0.04f * 0.8f, INK, al);
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c = vgrad(p, hx(0x4f9be6), hx(0xcfeaff));
    switch (s.sc) {
    case 0: {
        hills(c, p, -0.3f, hx(0x6fcf7a));
        tree(c, p, {-0.32f, -0.4f}, 0.8f, t); tree(c, p, {0.36f, -0.42f}, 0.6f, t);
        ground(c, p, -0.42f, hx(0x3e9c52));
        Face f = lf(t); f.look = {0.5f, 0.7f}; f.open = t > PH[0][1] && t < PH[0][1] + 1.2;
        patti(c, p, {0, 0.05f}, 1.1f * (0.9f + 0.1f * (float)spring(-0.2, 0.9, t)), t, f);
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.26f, 0.3f}) - 0.075f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.26f, 0.305f}, qp, BLUE); }
        break; }
    case 1: {  // catching sunlight
        sun(c, p, {-0.33f, 0.38f}, 0.09f, t);
        for (int i = 0; i < 4; i++) {
            float g = E(V[1] + 0.2 + i * 0.15, V[1] + 0.9 + i * 0.15, t);
            V2 a = V2{-0.25f, 0.3f} + V2{0.05f * i, -0.04f * i}, b = V2{-0.02f + 0.03f * i, 0.1f - 0.02f * i};
            arrow(c, p, a, a + (b - a) * std::max(0.05f, g), 0.007f, YEL, g > 0 ? 1.f : 0.f);
        }
        ground(c, p, -0.42f, hx(0x3e9c52));
        Face f = lf(t, t > PH[1][1]); f.look = {-0.7f, 0.7f};
        patti(c, p, {0.08f, -0.05f}, 1.2f, t, f, S(V[1] + 0.8, PH[1][1], t));
        break; }
    case 2: {  // water up from the roots, CO2 in from the air
        float gy = -0.18f;
        tree(c, p, {0.0f, gy}, 0.9f, t);
        fill(c, p.y - gy, SOIL);
        fill(c, std::fabs(p.y - gy) - 0.004f, INK);
        for (int k = -2; k <= 2; k++) {
            V2 a{0.0f, gy}, b{0.12f * k, gy - 0.22f + 0.03f * std::fabs((float)k)};
            fill(c, sdSeg(p, a, b) - 0.008f, BARK);
        }
        for (int i = 0; i < 8; i++) {  // water drops climbing
            float u = (float)std::fmod((t - V[2]) * 0.45 + i / 8.0, 1.0);
            if (t < V[2]) break;
            V2 o = u < 0.5f ? V2{0.12f * ((i % 5) - 2) * (1 - u * 2), gy - 0.2f + 0.4f * u} : V2{0.0f, gy + (u - 0.5f) * 0.6f};
            ink(c, sdDrop(p, o, 0.012f), hx(0x4fb3ff), 0.002f);
        }
        tag(c, p, rl::T_H2O, {0.24f, gy - 0.12f}, SP(V[2] + 0.4, 0.5, t), CREAM, BLUE);
        for (int i = 0; i < 4; i++) {
            double ti = PH[2][1] + i * 0.3; float u = E(ti, ti + 1.6, t);
            if (t < ti) continue;
            V2 a{0.5f, 0.1f + 0.08f * i}, b{0.1f, 0.2f + 0.04f * i};
            bubble(c, p, a + (b - a) * u, 0.035f, rl::T_CO2, hx(0xc9cdd8), 1 - S(ti + 1.4, ti + 1.7, t));
        }
        Face f = lf(t, true);
        patti(c, p, {0.18f, 0.2f}, 0.55f, t, f);
        break; }
    case 3: {  // the kitchen: light + water + CO2 -> glucose
        ground(c, p, -0.42f, hx(0x3e9c52));
        Face f = lf(t, t > PH[3][1]); f.open = t > V[3] && t < PH[3][1];
        patti(c, p, {0, -0.02f}, 1.0f, t, f, S(PH[3][1] - 0.3, PH[3][1], t) * (1 - S(PH[3][1] + 0.6, PH[3][1] + 1.2, t)));
        V2 tg{0, 0.0f};
        float g0 = E(V[3] + 0.1, V[3] + 1.0, t), g1 = E(V[3] + 0.6, V[3] + 1.5, t), g2 = E(V[3] + 1.1, V[3] + 2.0, t);
        sun(c, p, mix2(V2{-0.4f, 0.35f}, tg, g0 * 0.7f), 0.05f * (1 - g0 * 0.6f), t);
        ink(c, sdDrop(p, mix2(V2{-0.4f, -0.25f}, tg, g1 * 0.7f), 0.04f * (1 - g1 * 0.6f)), hx(0x4fb3ff), 0.003f);
        bubble(c, p, mix2(V2{0.4f, 0.3f}, tg, g2 * 0.7f), 0.045f * (1 - g2 * 0.6f), rl::T_CO2, hx(0xc9cdd8));
        float gp = SP(PH[3][1], 0.6, t);
        if (gp > 0) {  // glucose sugar cube
            V2 o{0.3f, -0.25f};
            ink(c, rbox(p, o, {0.06f * gp, 0.06f * gp}, 0.01f), WHT);
            for (int k = 0; k < 5; k++) fill(c, len(p - (o + V2{-0.03f + 0.015f * k, 0.02f * ((k * 7) % 3 - 1)})) - 0.005f * gp, hx(0xd9dde8));
            tag(c, p, rl::T_GLU, o + V2{0, -0.1f}, gp, YEL, INK);
        }
        break; }
    case 4: {  // oxygen out -> we breathe
        ground(c, p, -0.42f, hx(0x3e9c52));
        Face f = lf(t, true);
        patti(c, p, {-0.25f, 0.05f}, 0.9f, t, f);
        V2 kid{0.28f, -0.12f};
        ink(c, rbox(p, kid + V2{0, -0.17f}, {0.07f, 0.1f}, 0.03f), hx(0x3f8fd8));
        ink(c, len(p - kid) - 0.08f, hx(0xf2c29a));
        fill(c, std::max(len(p - (kid + V2{0, 0.03f})) - 0.08f, -(p.y - (kid.y + 0.04f))), hx(0x3b2a20));
        { Face kf; kf.sep = 0.03f; kf.er = 0.012f; kf.ey = -0.005f; kf.my = -0.035f; kf.mw = 0.012f; kf.happy = t > PH[4][1]; kf.open = t > PH[4][1] && std::fmod(t, 1.2) < 0.6; kf.cheek = 1;
          face(c, (p - kid), 1, kf); }
        for (int i = 0; i < 7; i++) {
            double ti = V[4] + 0.3 + i * 0.4; float u = (float)std::fmod(std::max(0.0, t - ti) * 0.55, 1.0);
            if (t < ti) continue;
            V2 a{-0.15f, 0.08f}, b = kid + V2{-0.03f, -0.03f};
            V2 o = a + (b - a) * u + V2{0, 0.05f * std::sin(u * 6.f + i)};
            bubble(c, p, o, 0.048f, rl::T_O2, hx(0xbfe6ff), 1 - sstep(0.85f, 1.f, u));
        }
        break; }
    case 5: {
        sunburst(c, p, {0, 0.0f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.7f, 1.2f, hx(0xfff0a0));
        hills(c, p, -0.3f, hx(0x6fcf7a));
        tree(c, p, {-0.33f, -0.4f}, 0.7f, t); tree(c, p, {0.34f, -0.4f}, 0.65f, t);
        ground(c, p, -0.42f, hx(0x3e9c52));
        float sp = SP(SC[5] + 0.6, 0.7, t);  // sapling pops up
        if (sp > 0) { ink(c, sdSeg(p, {0.0f, -0.42f}, {0.0f, -0.42f + 0.1f * sp}) - 0.008f, LEAFD, 0.003f);
            ink(c, sdLeaf(p, V2{-0.035f, -0.32f}, 0.04f * sp, 0.022f * sp, 1.0f), LEAF, 0.003f); ink(c, sdLeaf(p, V2{0.035f, -0.32f}, 0.04f * sp, 0.022f * sp, -1.0f), LEAF, 0.003f); }
        Face f = lf(t, t < PH[5][2]); f.look = {0, -0.5f};
        patti(c, p, {0, 0.08f + 0.02f * std::fabs((float)std::sin(t * 3))}, 1.0f, t, f);
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out24/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
