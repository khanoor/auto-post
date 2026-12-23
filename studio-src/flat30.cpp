// s30 "Jwaalamukhi kaise phat-ta hai?" - flat explainer. Character: Jwalu (a volcano).
#include "flat.hpp"
#include "timeline30.hpp"
#include "reel30.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 ROCK = hx(0x8a5a44), ROCKD = hx(0x5e3a2c), LAVA = hx(0xff6a1a), LAVAY = hx(0xffc23a), MAG = hx(0xe8432a),
                ASH = hx(0x6e6a78), COOL = hx(0x3a3440);
static Face vf(double t, bool happy = false) {
    Face f; f.sep = 0.05f; f.er = 0.02f; f.ey = 0.01f; f.my = -0.035f; f.mw = 0.022f; f.happy = happy;
    f.blink = std::fmod(t, 3.2) < 0.12 ? (float)std::sin(PI * std::fmod(t, 3.2) / 0.12) : 0.f;
    return f;
}
// cone from base y0 up to y0+h, half width hw at the base and cw at the top
static float sdVolc(V2 p, float cx, float y0, float h, float hw, float cw) {
    float u = clampf((p.y - y0) / h, 0, 1);
    float w = hw + (cw - hw) * u;
    return std::max(std::fabs(p.x - cx) - w, std::max(y0 - p.y, p.y - (y0 + h))) * 0.85f;
}
static void smoke(V3& c, V2 p, V2 o, double t, float amt, float spread = 1) {
    for (int i = 0; i < 7; i++) {
        float u = (float)std::fmod(t * 0.25 + i / 7.0, 1.0);
        V2 q = o + V2{(0.06f * (float)std::sin(i * 2.1f) + 0.05f * u) * spread, 0.35f * u};
        fill(c, len(p - q) - (0.03f + 0.07f * u) * amt, ASH, (1 - u) * 0.85f);
    }
}
static void jwalu(V3& c, V2 p, V2 base, float s, double t, const Face& f, float glow) {
    float h = 0.36f * s, hw = 0.36f * s, cw = 0.08f * s;
    float d = sdVolc(p, base.x, base.y, h, hw, cw);
    if (d < 0.02f) {
        ink(c, d, ROCK);
        // lava streak glow down the sides
        if (d < 0) {
            float rel = (p.y - base.y) / h;
            fill(c, std::fabs(p.x - base.x - 0.02f * std::sin(rel * 12)) - 0.012f * s * (1 - rel) - 0.004f, LAVA, glow * sstep(0.4f, 0.95f, rel));
            fill(c, p.y - (base.y + 0.06f * s) + 0.01f * std::sin(p.x * 30), ROCKD, 0.5f);
        }
    }
    float cr = len(V2{(p.x - base.x) * 1.f, (p.y - (base.y + h)) * 3.f}) - cw * 1.0f;
    fill(c, cr, mix(ROCKD, LAVA, glow));
    face(c, (p - (base + V2{0, h * 0.45f})) * (1.f / s), s, f);
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float shake = 0;
    if (s.sc == 3) shake = 0.012f * S(PH[3][2] - 0.05, PH[3][2], t) * (1 - S(PH[3][2] + 0.3, PH[3][2] + 1.5, t));
    x += shake * (float)std::sin(t * 70); y += shake * (float)std::cos(t * 63);
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c;
    switch (s.sc) {
    case 0: {
        c = vgrad(p, hx(0x6aa8e8), hx(0xffd9a8));
        hills(c, p, -0.32f, hx(0x7cbf6a));
        float in = (float)spring(-0.2, 0.9, t);
        smoke(c, p, {0, 0.22f}, t, 0.7f);
        Face f = vf(t); f.open = t > PH[0][1] && t < PH[0][1] + 1.2; f.look = {0.3f, 0.6f};
        jwalu(c, p, {0, -0.38f}, 1.6f * (0.9f + 0.1f * in), t, f, 0.3f);
        ground(c, p, -0.4f, hx(0x5fa456));
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.3f, 0.3f}) - 0.075f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.3f, 0.305f}, qp, RED); }
        break; }
    case 1: {  // inside the Earth: layers and melting rock
        c = vgrad(p, hx(0x101530), hx(0x24183a));
        stars(c, p, {0, 0}, 0.5f, 0, (float)t);
        V2 ec{0, -0.55f};
        float r = len(p - ec);
        float g = SP(V[1] + 0.1, 0.8, t);
        if (r < 0.62f * g + 0.01f) {
            ink(c, r - 0.62f * g, hx(0x7a5a46));
            fill(c, r - 0.56f * g, hx(0xd2582a));
            fill(c, r - 0.36f * g, hx(0xff8a2a));
            fill(c, r - 0.18f * g, LAVAY);
            fill(c, r - 0.1f * g, hx(0xfff1a8));
            if (r < 0.56f * g) {  // swirling heat
                float a = std::atan2(p.y - ec.y, p.x - ec.x);
                fill(c, std::fabs(std::sin(a * 6 + r * 30 - (float)t * 2)) - 0.15f, LAVAY, 0.25f);
            }
        }
        for (int i = 0; i < 6; i++) {  // rocks drifting down and melting
            float u = (float)std::fmod((t - V[1]) * 0.35 + i / 6.0, 1.0);
            V2 o{-0.4f + 0.16f * i, 0.25f - 0.35f * u};
            V3 col = mix(ROCKD, MAG, sstep(0.3f, 0.9f, u));
            float sz = 0.035f * (1 - 0.4f * u);
            ink(c, len(V2{p.x - o.x, (p.y - o.y) * (1 + u)}) - sz, col, 0.003f, 1 - sstep(0.9f, 1.f, u));
        }
        tag(c, p, rl::T_CORE, {0.0f, 0.38f}, SP(V[1] + 0.8, 0.5, t), CREAM, RED);
        break; }
    case 2: {  // magma rises, gas builds
        c = vgrad(p, hx(0x6aa8e8), hx(0xffd9a8));
        float gy = -0.05f;
        float rise = E(V[2] + 0.3, SC[3] - 0.2, t);
        jwalu(c, p, {0, gy}, 1.0f, t, vf(t, false), 0.2f + 0.5f * rise);
        if (p.y < gy) {
            c = mix(hx(0x9a6a48), hx(0x5e3a2c), sstep(gy, -0.5f, p.y));
            for (int i = 0; i < 4; i++) fill(c, std::fabs(p.y - (gy - 0.1f * i - 0.05f) - 0.01f * std::sin(p.x * 20 + i)) - 0.003f, hx(0x4a2c22), 0.5f);
        }
        // chamber + conduit filled up to `lvl`
        V2 ch{0, -0.38f};
        float dch = len(V2{p.x - ch.x, (p.y - ch.y) * 1.8f}) - 0.16f;
        float dpipe = std::max(std::fabs(p.x) - 0.022f, std::max(ch.y - p.y, p.y - (gy + 0.36f)));
        float dm = std::min(dch, dpipe);
        float lvl = ch.y + 0.1f + (gy + 0.36f - ch.y - 0.1f) * rise;
        ink(c, dm, hx(0x3a2a22), 0.003f);
        fill(c, std::max(dm, p.y - lvl), MAG);
        fill(c, std::max(dm + 0.006f, p.y - lvl), LAVA, 0.6f + 0.2f * (float)std::sin(t * 4 + p.y * 20));
        for (int i = 0; i < 8; i++) {  // gas bubbles in the magma
            float u = (float)std::fmod(t * 0.4 + i / 8.0, 1.0);
            V2 o = i < 5 ? ch + V2{-0.1f + 0.05f * i, -0.04f + 0.1f * u} : V2{0, ch.y + 0.15f + (lvl - ch.y - 0.15f) * u};
            if (o.y < lvl && t > PH[2][1] - 0.3) fill(c, std::fabs(len(p - o) - 0.012f) - 0.003f, WHT, 0.9f);
        }
        tag(c, p, rl::T_MAGMA, ch + V2{0.27f, 0.0f}, SP(V[2] + 0.4, 0.5, t), CREAM, RED);
        tag(c, p, rl::T_GAS, ch + V2{-0.27f, 0.08f}, SP(PH[2][1], 0.5, t), CREAM, INK);
        break; }
    case 3: {  // eruption
        float boom = S(PH[3][2] - 0.1, PH[3][2] + 0.2, t);
        c = mix(vgrad(p, hx(0x6aa8e8), hx(0xffd9a8)), vgrad(p, hx(0x3a1d2a), hx(0xff7a3a)), boom);
        V2 top{0, 0.0f};
        if (boom > 0) {
            sunburst(c, p, top, (float)t * 0.5f, boom * 0.6f, 1.1f, hx(0xffb04a));
            smoke(c, p, top, t, 1.6f * boom, 2.5f);
            for (int i = 0; i < 14; i++) {  // lava bombs
                float tt = (float)(t - PH[3][2]);
                float ph = (float)std::fmod(tt * 0.7 + rnd(i, 31), 1.0);
                float vx = ((float)rnd(i, 32) - 0.5f) * 0.9f, vy = 0.9f + 0.5f * (float)rnd(i, 33);
                V2 o = top + V2{vx * ph, vy * ph - 1.4f * ph * ph};
                ink(c, len(p - o) - 0.026f, i % 3 ? LAVA : LAVAY, 0.003f);
            }
            float fh = 0.46f * boom * (0.9f + 0.1f * (float)std::sin(t * 12));
            fill(c, std::max(std::fabs(p.x) - 0.075f * (1 - (p.y - top.y) / fh * 0.7f), std::max(top.y - p.y, p.y - top.y - fh)), LAVA);
            fill(c, std::max(std::fabs(p.x) - 0.035f, std::max(top.y - p.y, p.y - top.y - fh * 0.8f)), LAVAY);
        } else smoke(c, p, top, t, 0.6f);
        Face f = vf(t); f.open = true;
        jwalu(c, p, {0, -0.36f}, 1.0f, t, f, 0.5f + 0.5f * boom);
        ground(c, p, -0.4f, mix(hx(0x5fa456), hx(0x4a3a30), boom));
        float tp = SP(PH[3][2], 0.4, t);
        if (tp > 0) text(c, p, rl::T_BOOM, {0.0f, 0.36f}, tp, YEL);
        break; }
    case 4: {  // lava flows, cools into new rock
        float cool = E(PH[4][2], PH[4][2] + 1.6, t);
        c = vgrad(p, hx(0x52466e), hx(0xffb07a));
        smoke(c, p, {0, 0.02f}, t, 0.9f);
        jwalu(c, p, {0, -0.34f}, 1.0f, t, vf(t, true), 0.7f * (1 - cool));
        ground(c, p, -0.38f, hx(0x4a3a30));
        // lava river down the right flank then across the ground
        float fl = E(V[4], V[4] + 1.5, t);
        auto riv = [&](float u) { return u < 0.5f ? V2{0.02f + 0.3f * u * 2, 0.02f - 0.4f * u * 2} : V2{0.32f + 0.2f * (u - 0.5f) * 2, -0.38f - 0.04f * (u - 0.5f) * 2}; };
        float dr = 1e9f;
        for (int j = 0; j < 20; j++) { float u0 = j / 20.f, u1 = (j + 1) / 20.f; if (u0 > fl) break; dr = std::min(dr, sdSeg(p, riv(u0), riv(std::min(u1, fl)))); }
        V3 lc = mix(LAVA, COOL, cool);
        ink(c, dr - 0.03f, lc, 0.003f);
        if (dr < 0.03f) {
            fill(c, std::fabs(std::sin(p.x * 60 + p.y * 40 + (float)t * 3 * (1 - cool))) - 0.2f, mix(LAVAY, hx(0x5a5060), cool), 0.6f);
            if (cool > 0.5f) fill(c, std::fabs(std::sin(p.x * 45) * std::sin(p.y * 55)) - 0.04f, LAVA, (cool - 0.5f) * 0.7f);
        }
        // thermometer
        V2 th{-0.36f, 0.05f};
        ink(c, rbox(p, th, {0.02f, 0.13f}, 0.02f), WHT, 0.003f);
        ink(c, len(p - (th + V2{0, -0.14f})) - 0.035f, RED, 0.003f);
        fill(c, rbox(p, th + V2{0, -0.05f + 0.08f * (1 - cool) - 0.08f}, {0.009f, 0.09f + 0.08f * (1 - cool) - 0.08f + 0.08f}, 0.009f), RED);
        tag(c, p, rl::T_LAVA, {0.36f, -0.2f}, SP(V[4] + 0.6, 0.5, t) * (1 - cool), YEL, INK);
        tag(c, p, rl::T_ROCK, {0.36f, -0.2f}, SP(PH[4][2] + 0.8, 0.5, t), CREAM, INK);
        break; }
    case 5: {  // Barren Island
        c = vgrad(p, hx(0x5aa6ee), hx(0xcfeaff));
        sunburst(c, p, {0, 0.05f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.6f, 1.2f, hx(0xfff0a0));
        smoke(c, p, {0, 0.14f}, t, 0.7f);
        ink(c, std::max(len(V2{p.x * 0.7f, p.y + 0.24f}) - 0.3f, -(p.y + 0.24f)), hx(0x6fbf6a), 0.003f);
        Face f = vf(t, t < PH[5][2]); f.look = {0, -0.3f};
        jwalu(c, p, {0, -0.14f}, 0.75f, t, f, 0.3f);
        sea(c, p, -0.24f, t, hx(0x2f86d6));
        for (int k = 0; k < 2; k++) {  // palm trees
            V2 b{-0.3f + 0.6f * k, -0.22f};
            fill(c, sdSeg(p, b, b + V2{0.02f, 0.12f}) - 0.008f, hx(0x8a5a3a));
            for (int j = 0; j < 4; j++) fill(c, sdSeg(p, b + V2{0.02f, 0.12f}, b + V2{0.02f, 0.12f} + rot(V2{0.07f, 0}, j * 1.05f + 0.3f)) - 0.008f, hx(0x2e9e4f));
        }
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out30/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
