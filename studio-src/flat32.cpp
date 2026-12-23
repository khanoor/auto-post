// s32 "Oont registaan mein kaise zinda rehta hai?" - flat explainer. Character: Oonti (a camel).
#include "flat.hpp"
#include "timeline32.hpp"
#include "reel32.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 CAM = hx(0xd9a45a), CAMD = hx(0xb8833e), DUNE = hx(0xf0c27a), DUNED = hx(0xe0a95c), FAT = hx(0xffe08a), WATER = hx(0x4fb3ff);
static V2 mul(V2 a, V2 b) { return {a.x * b.x, a.y * b.y}; }
static V2 mix2(V2 a, V2 b, float u) { return a + (b - a) * u; }
static Face cf(double t, bool happy = false) {
    Face f; f.sep = 0.022f; f.er = 0.012f; f.ey = 0.008f; f.my = -0.022f; f.mw = 0.012f; f.happy = happy; f.cheek = 1;
    f.blink = std::fmod(t, 3.0) < 0.12 ? (float)std::sin(PI * std::fmod(t, 3.0) / 0.12) : 0.f;
    return f;
}
// Oonti facing right. walk = leg phase, neckDown 0..1 lowers the head to drink, hump scale, xray shows fat
static void oonti(V3& c, V2 p, V2 o, float s, double t, const Face& f, float walk, float neckDown = 0, float hump = 1, float xray = 0) {
    if (len(p - o) > 0.7f * s) return;
    for (int k = 0; k < 4; k++) {  // legs
        float lx = (-0.12f + 0.08f * k + (k >= 2 ? 0.06f : 0.f)) * s;
        float sw = 0.04f * s * std::sin(walk + k * 1.6f);
        V2 hip = o + V2{lx, -0.05f * s}, ft = o + V2{lx + sw, -0.27f * s};
        ink(c, sdSeg(p, hip, ft) - 0.018f * s, k % 2 ? CAMD : CAM, 0.004f);
        ink(c, len(mul(p - ft, V2{1.f, 2.2f})) - 0.026f * s, hx(0x8a5a3a), 0.003f);
    }
    fill(c, sdSeg(p, o + V2{-0.2f * s, 0.02f * s}, o + V2{-0.24f * s, -0.08f * s}) - 0.007f * s, CAMD);
    V2 hc = o + V2{-0.02f * s, 0.1f * s};
    float dh = len(mul(p - hc, V2{1.f, 1.15f / std::max(0.3f, hump)})) - 0.1f * s;
    ink(c, dh, CAM);
    ink(c, len(mul(p - o, V2{0.8f, 1.25f})) - 0.15f * s, CAM);
    fill(c, dh, CAM);
    if (xray > 0 && dh < 0 && p.y > o.y + 0.05f * s) {
        fill(c, dh + 0.012f * s, hx(0xfff4cc), xray * 0.9f);
        for (int i = 0; i < 7; i++) {
            V2 b = hc + V2{(-0.05f + 0.017f * i) * s, (0.0f + 0.025f * std::sin(i * 2.3f)) * s};
            ink(c, len(p - b) - 0.022f * s * hump, FAT, 0.002f, xray);
        }
    }
    // neck + head
    V2 nb = o + V2{0.14f * s, 0.04f * s};
    V2 hd = mix2(o + V2{0.28f * s, 0.24f * s}, o + V2{0.33f * s, -0.15f * s}, neckDown);
    ink(c, sdSeg(p, nb, hd + V2{-0.03f * s, 0}) - 0.035f * s, CAM);
    ink(c, len(mul(p - (hd + V2{0.03f * s, 0}), V2{0.8f, 1.2f})) - 0.06f * s, CAM);
    ink(c, len(mul(p - (hd + V2{-0.04f * s, 0.05f * s}), V2{1.8f, 1.f})) - 0.015f * s, CAMD, 0.003f);
    face(c, (p - (hd + V2{0.04f * s, 0.01f * s})) * (1.f / s), s, f);
}
static void dunes(V3& c, V2 p, double t, float y0, float scroll = 0) {
    fill(c, p.y - (y0 + 0.08f + 0.05f * std::sin((p.x + scroll) * 4 + 1) + 0.03f * std::sin((p.x + scroll) * 9)), DUNED);
    fill(c, p.y - (y0 + 0.03f * std::sin((p.x + scroll * 1.6f) * 6) + 0.015f * std::sin((p.x + scroll * 1.6f) * 13 + 2)), DUNE);
}
static void palm(V3& c, V2 p, V2 b, float s) {
    fill(c, sdSeg(p, b, b + V2{0.02f, 0.18f} * s) - 0.01f * s, hx(0x8a5a3a));
    for (int j = 0; j < 5; j++) fill(c, sdSeg(p, b + V2{0.02f, 0.18f} * s, b + V2{0.02f, 0.18f} * s + rot(V2{0.09f, 0}, j * 0.8f + 0.1f) * s) - 0.01f * s, hx(0x2e9e4f));
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c = vgrad(p, hx(0x5aa6ee), hx(0xffe2b0));
    switch (s.sc) {
    case 0: {
        sun(c, p, {-0.33f, 0.4f}, 0.07f, t);
        dunes(c, p, t, -0.34f, (float)t * 0.03f);
        float in = (float)spring(-0.2, 0.9, t);
        Face f = cf(t); f.open = t > PH[0][1] && t < PH[0][1] + 1.2;
        oonti(c, p, {-0.08f, -0.08f}, 1.25f * (0.9f + 0.1f * in), t, f, (float)t * 5);
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.33f, 0.3f}) - 0.075f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.33f, 0.305f}, qp, RED); }
        break; }
    case 1: {  // the hump holds fat, not water
        dunes(c, p, t, -0.34f);
        float xr = E(V[1] + 0.4, V[1] + 1.2, t);
        Face f = cf(t, t > PH[1][1] + 1.0);
        oonti(c, p, {0, -0.1f}, 1.4f, t, f, 0, 0, 1, xr);
        float np = SP(V[1] + 0.8, 0.5, t);
        if (np > 0) {  // crossed-out water drop
            V2 d{-0.3f, 0.26f};
            ink(c, sdDrop(p, d, 0.05f * np), WATER, 0.003f);
            fill(c, std::min(sdSeg(p, d + V2{-0.06f, -0.06f}, d + V2{0.06f, 0.06f}), sdSeg(p, d + V2{-0.06f, 0.06f}, d + V2{0.06f, -0.06f})) - 0.01f * np, RED);
            tag(c, p, rl::T_NOWATER, d + V2{0, -0.11f}, np, CREAM, RED);
        }
        tag(c, p, rl::T_FAT, {0.25f, 0.26f}, SP(PH[1][1] + 1.0, 0.5, t), FAT, INK);
        break; }
    case 2: {  // days without water
        float day = (float)(t - SC[2]) * 0.55f;  // fast day/night cycle
        float sunA = (float)PI * std::fmod(day, 1.f);
        float night = sstep(0.05f, -0.15f, std::sin(sunA)) + (std::fmod(day, 2.f) > 1.f ? 1.f : 0.f);
        night = clampf(night, 0, 1) * 0.0f + (std::fmod(day, 2.f) > 1.f ? 0.75f : 0.f);
        c = mix(c, vgrad(p, hx(0x101a3a), hx(0x3a3a6a)), night);
        if (night > 0.5f) stars(c, p, {0, 0}, 0.4f, 0, (float)t);
        V2 sp{-0.5f + std::fmod(day, 1.f) * 1.0f, 0.15f + 0.25f * std::sin(sunA)};
        if (night < 0.5f) sun(c, p, sp, 0.06f, t); else moon(c, p, sp, 0.05f);
        dunes(c, p, t, -0.34f, (float)t * 0.05f);
        Face f = cf(t, true);
        oonti(c, p, {0, -0.08f}, 1.2f, t, f, (float)t * 5, 0, 1.0f - 0.25f * E(V[2], SC[3], t));
        tag(c, p, rl::T_DAYS, {0.0f, 0.28f}, SP(V[2] + 0.5, 0.5, t), CREAM, INK);
        break; }
    case 3: {  // oasis: ~100 litres in minutes
        dunes(c, p, t, -0.34f);
        V2 po{0.3f, -0.35f};
        ink(c, len(mul(p - po, V2{1.f, 3.2f})) - 0.2f, WATER, 0.004f);
        palm(c, p, {0.42f, -0.32f}, 1.0f); palm(c, p, {0.1f, -0.34f}, 0.8f);
        float dr = E(V[3], V[3] + 0.8, t);
        Face f = cf(t, t > PH[3][1]); f.open = false;
        oonti(c, p, {-0.12f, -0.08f}, 1.1f, t, f, 0, dr, 0.75f + 0.25f * E(V[3] + 1, SC[4], t));
        // gauge 0 -> 100 L
        float lv = E(V[3] + 0.8, PH[3][1] + 0.6, t);
        V2 g{-0.36f, 0.2f};
        ink(c, rbox(p, g, {0.05f, 0.13f}, 0.02f), hx(0xe8f6ff), 0.004f);
        fill(c, std::max(rbox(p, g, {0.04f, 0.12f}, 0.015f), p.y - (g.y - 0.12f + 0.24f * lv)), WATER);
        tag(c, p, rl::T_100L, {0.08f, 0.33f}, SP(V[3] + 1.0, 0.5, t), CREAM, BLUE);
        break; }
    case 4: {  // lashes + wide feet: two zoom circles
        c = vgrad(p, hx(0xf6c27a), hx(0xffe2b0));
        for (int i = 0; i < 30; i++) {  // blowing sand
            float u = (float)std::fmod(t * 0.6 + rnd(i, 41), 1.0);
            V2 o{-0.6f + 1.2f * u, -0.4f + 0.85f * (float)rnd(i, 42)};
            fill(c, sdSeg(p, o, o + V2{0.03f, 0}) - 0.003f, hx(0xc8904a), 0.6f);
        }
        float g1 = SP(V[4] + 0.2, 0.6, t), g2 = SP(PH[4][1], 0.6, t);
        V2 e{-0.2f, 0.18f}, fo{0.2f, -0.18f};
        if (g1 > 0) {
            float d = len(p - e) - 0.2f * g1;
            ink(c, d, CAM, 0.006f);
            if (d < 0) {
                V2 q = (p - e) * (1.f / g1);
                ink(c, len(mul(q, V2{0.8f, 1.6f})) - 0.08f, WHT, 0.004f);
                fill(c, len(q) - 0.035f, hx(0x3b2a20)); fill(c, len(q - V2{-0.012f, 0.012f}) - 0.01f, WHT);
                float blink = std::fmod(t, 2.0) < 0.15 ? 1.f : 0.f;
                fill(c, std::max(len(mul(q, V2{0.8f, 1.6f})) - 0.085f, q.y - (0.05f - 0.1f * blink)), CAMD, blink);
                for (int k = 0; k < 9; k++) {  // two rows of long lashes
                    float a = 0.4f + k * 0.29f;
                    V2 r0 = V2{std::cos(a) * 0.1f, std::sin(a) * 0.05f + 0.005f};
                    fill(c, sdSeg(q, r0, r0 + V2{std::cos(a) * 0.07f, std::sin(a) * 0.07f + 0.02f}) - 0.004f, INK);
                    fill(c, sdSeg(q, r0 * 0.9f, r0 * 0.9f + V2{std::cos(a + 0.15f) * 0.05f, std::sin(a + 0.15f) * 0.05f + 0.015f}) - 0.003f, INK);
                }
            }
        }
        if (g2 > 0) {
            float d = len(p - fo) - 0.2f * g2;
            ink(c, d, DUNE, 0.006f);
            if (d < 0) {
                V2 q = (p - fo) * (1.f / g2);
                fill(c, q.y + 0.04f + 0.01f * std::sin(q.x * 30), DUNED);
                ink(c, rbox(q, {0.0f, 0.08f}, {0.03f, 0.1f}, 0.02f), CAM, 0.004f);
                ink(c, len(mul(q - V2{0, -0.035f}, V2{1.f, 2.4f})) - 0.11f, hx(0x8a5a3a), 0.004f);
                fill(c, len(mul(q - V2{0, -0.04f}, V2{1.f, 2.4f})) - 0.08f, hx(0xa8754a));
            }
            tag(c, p, rl::T_FEET, fo + V2{0, -0.24f}, g2, CREAM, INK);
        }
        break; }
    case 5: {
        sunburst(c, p, {0, 0.05f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.6f, 1.2f, hx(0xfff0a0));
        dunes(c, p, t, -0.34f, (float)t * 0.06f);
        Face f = cf(t, t < PH[5][2]); f.look = {0, -0.3f};
        V2 o{0.0f, -0.06f + 0.015f * std::fabs((float)std::sin(t * 4))};
        oonti(c, p, o, 1.3f, t, f, (float)t * 6);
        // little ship sail on the hump: "jahaaz"
        V2 m = o + V2{-0.03f, 0.27f};
        fill(c, sdSeg(p, m, m + V2{0, 0.16f}) - 0.006f, hx(0x8a5a3a));
        { float a1 = m.x + 0.008f - p.x, a2 = m.y + 0.03f - p.y, a3 = ((p.x - m.x) - (m.y + 0.15f - p.y) * 0.65f) / 1.19f;
          ink(c, std::max(a1, std::max(a2, a3)), WHT, 0.003f); }
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out32/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
