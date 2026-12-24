// s43 "Barf paani par tairti kyun hai?" - flat explainer. Character: Barfi (an ice cube).
#include "flat.hpp"
#include "timeline43.hpp"
#include "reel43.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 ICE = hx(0xcfeeff), ICED = hx(0x8cc8ec), WATER = hx(0x3f9be0), WATERD = hx(0x2a6fb0), MOL = hx(0x3f8fd8), HYD = hx(0xf2f4f8),
                WAX = hx(0xf2c94c), SNOW = hx(0xf4f8ff);
static float ell(V2 v, V2 cc, V2 r) { V2 d{(v.x - cc.x) / r.x, (v.y - cc.y) / r.y}; return (len(d) - 1) * std::min(r.x, r.y); }
static Face bf(double t, bool happy = false) {
    Face f; f.sep = 0.045f; f.er = 0.022f; f.ey = 0.01f; f.my = -0.04f; f.mw = 0.022f; f.happy = happy;
    f.blink = std::fmod(t, 3.2) < 0.12 ? (float)std::sin(PI * std::fmod(t, 3.2) / 0.12) : 0.f;
    return f;
}
static void barfi(V3& c, V2 p, V2 o, float s, double t, const Face& f, float tilt = 0) {
    V2 q = rot((p - o) * (1.f / s), -tilt);
    if (std::fabs(q.x) > 0.2f || std::fabs(q.y) > 0.2f) return;
    ink(c, rbox(q, {0, 0}, {0.13f, 0.13f}, 0.03f) * s, ICE);
    fill(c, rbox(q, {-0.05f, 0.06f}, {0.04f, 0.015f}, 0.012f) * s, WHT, 0.8f);
    fill(c, std::max(rbox(q, {0, 0}, {0.13f, 0.13f}, 0.03f), -(q.x + q.y + 0.08f)) * s, ICED, 0.35f);
    face(c, q - V2{0, -0.02f}, s, f);
}
static void mol(V3& c, V2 p, V2 o, float r, float a) {  // one water molecule (O + 2 H)
    for (int k = -1; k <= 1; k += 2) ink(c, len(p - o - rot(V2{0, r * 0.95f}, a + k * 0.9f)) - r * 0.55f, HYD, 0.0025f);
    ink(c, len(p - o) - r, MOL, 0.0025f);
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c = vgrad(p, hx(0xdff3ff), hx(0xa9d8f5));
    switch (s.sc) {
    case 0: {  // Barfi floats in a glass
        V2 g{0, -0.12f};
        float wl = g.y + 0.12f + 0.008f * (float)std::sin(p.x * 20 + t * 2);
        float glass = rbox(p, g, {0.2f, 0.25f}, 0.03f);
        if (glass < 0 && p.y < wl) fill(c, -1, WATER, 0.6f);
        Face f = bf(t); f.open = t > PH[0][1] && t < PH[0][1] + 1.3; f.look = {0.4f, 0.5f};
        barfi(c, p, {0.0f, wl + 0.03f + 0.01f * (float)std::sin(t * 2)}, 0.85f, t, f, 0.08f * (float)std::sin(t * 1.5));
        if (glass < 0 && p.y < wl) fill(c, -1, WATER, 0.35f);
        fill(c, std::fabs(glass) - 0.005f, hx(0x6a8aa8));
        fill(c, std::max(std::fabs(glass + 0.012f) - 0.003f, -(p.x + 0.17f)), WHT, 0.6f * (p.x < -0.15f ? 1.f : 0.f));
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.33f, 0.3f}) - 0.07f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.33f, 0.305f}, qp * 0.9f, BLUE); }
        break; }
    case 1: {  // most things shrink when they freeze; water grows
        float g = E(V[1] + 0.8, V[1] + 2.2, t);
        V2 l{-0.22f, -0.15f}, r{0.22f, -0.15f};
        fill(c, p.y + 0.27f, hx(0xd9c7a8));
        float sl = 0.1f * (1 - 0.25f * g), sr = 0.1f * (1 + 0.25f * E(rl::ULTA, rl::ULTA + 1.0, t));
        ink(c, rbox(p, l + V2{0, -0.12f + sl}, {sl, sl}, 0.015f), WAX);
        ink(c, rbox(p, r + V2{0, -0.12f + sr}, {sr, sr}, 0.02f), ICE);
        barfi(c, p, r + V2{0, -0.12f + sr}, sr / 0.13f, t, bf(t, true));
        arrow(c, p, l + V2{0.15f, 0.12f}, l + V2{0.15f, -0.02f}, 0.008f, RED, g);
        arrow(c, p, r + V2{0.17f, -0.05f}, r + V2{0.17f, 0.12f}, 0.008f, GRN, E(rl::ULTA, rl::ULTA + 0.5, t));
        tag(c, p, rl::T_HEAVY, l + V2{0, 0.15f}, SP(V[1] + 0.9, 0.5, t), CREAM, INK);
        tag(c, p, rl::T_ULTA, r + V2{0, 0.2f}, SP(rl::ULTA, 0.5, t), SAFF, INK);
        break; }
    case 2: {  // freezing: molecules spread into a lattice
        c = vgrad(p, hx(0xeaf6ff), hx(0xc4e4f8));
        float fz = E(V[2] + 0.6, V[2] + 2.6, t);
        for (int i = 0; i < 5; i++) for (int j = 0; j < 6; j++) {
            float hxp = (i - 2) * 0.17f + (j % 2 ? 0.085f : 0), hyp = (j - 2.5f) * 0.12f;
            V2 lat{hxp, hyp};
            V2 jig{0.05f * (float)std::sin(t * 4 + i * 3 + j * 1.7f), 0.05f * (float)std::cos(t * 3.4 + i * 1.3 + j * 2.1f)};
            V2 liq = lat * 0.68f + jig;
            V2 pt = liq * (1 - fz) + lat * fz;
            if (fz > 0.5f && i < 4) fill(c, sdSeg(p, pt, pt + V2{0.17f, 0}) - 0.003f, ICED, fz);
            if (fz > 0.5f && j < 5) fill(c, sdSeg(p, pt, pt + V2{(j % 2 ? 0.085f : -0.085f), 0.12f}) - 0.003f, ICED, fz);
            mol(c, p, pt, 0.028f, (float)t * (1 - fz) + i + j);
        }
        tag(c, p, rl::T_JAALI, {0, 0.42f}, SP(V[2] + 2.2, 0.5, t), CREAM, INK);
        break; }
    case 3: {  // empty spaces: ice is lighter (balance)
        float tilt = 0.18f * E(V[3] + 1.2, V[3] + 2.2, t);
        V2 piv{0, -0.05f};
        ink(c, rbox(p, {0, -0.25f}, {0.12f, 0.025f}, 0.01f), hx(0x8a6a4a));
        fill(c, sdSeg(p, piv, {0, -0.24f}) - 0.012f, hx(0x8a6a4a));
        V2 a = piv + rot(V2{-0.3f, 0}, tilt), b = piv + rot(V2{0.3f, 0}, tilt);
        fill(c, sdSeg(p, a, b) - 0.01f, INK);
        for (int k = 0; k < 2; k++) {
            V2 e = k ? b : a;
            fill(c, std::min(sdSeg(p, e, e + V2{-0.08f, -0.12f}), sdSeg(p, e, e + V2{0.08f, -0.12f})) - 0.003f, INK);
            ink(c, rbox(p, e + V2{0, -0.13f}, {0.1f, 0.012f}, 0.006f), hx(0xb0b6c4));
            if (k == 0) ink(c, rbox(p, e + V2{0, -0.06f}, {0.06f, 0.06f}, 0.01f), WATER);
            else {
                ink(c, rbox(p, e + V2{0, -0.06f}, {0.06f, 0.06f}, 0.015f), ICE);
                for (int h = 0; h < 4; h++) fill(c, len(p - e - V2{-0.03f + 0.06f * (h % 2), -0.09f + 0.06f * (h / 2)}) - 0.012f, WHT, 0.9f);
            }
        }
        tag(c, p, rl::T_GAPS, {0.3f, 0.3f}, SP(V[3] + 0.3, 0.5, t), CREAM, INK);
        tag(c, p, rl::T_LIGHT, b + V2{0, 0.12f}, SP(V[3] + 2.2, 0.5, t), GRN, WHT);
        break; }
    case 4: {  // lighter things float: iceberg
        c = vgrad(p, hx(0xbfe6ff), hx(0xeaf6ff));
        float wl = 0.05f + 0.01f * (float)std::sin(p.x * 9 + t * 1.5);
        V2 ib[6] = {{-0.12f, 0.05f}, {-0.05f, 0.2f}, {0.02f, 0.16f}, {0.1f, 0.25f}, {0.16f, 0.05f}, {0.02f, 0.0f}};
        V2 under[5] = {{-0.25f, 0.05f}, {0.3f, 0.05f}, {0.22f, -0.3f}, {-0.05f, -0.42f}, {-0.3f, -0.2f}};
        if (p.y < wl) c = mix(hx(0x2f7fd0), hx(0x123a6a), sstep(wl, -0.6f, p.y));
        float dt = sdPoly(ib, 6, p), du = sdPoly(under, 5, p);
        ink(c, std::max(dt, -(p.y - wl)), SNOW);
        if (p.y < wl) fill(c, du, ICE, 0.45f);
        if (p.y < wl) fill(c, std::fabs(du) - 0.003f, WHT, 0.6f);
        fill(c, std::fabs(p.y - wl) - 0.004f, WHT, 0.8f);
        Face f = bf(t, true);
        face(c, (p - V2{0.03f, 0.12f}) * (1 / 0.7f), 0.7f, f);
        tag(c, p, rl::T_BERG, {-0.28f, 0.33f}, SP(rl::BERG, 0.5, t), CREAM, INK);
        break; }
    case 5: {  // lake freezes on top, fish below
        c = vgrad(p, hx(0xbfe6ff), hx(0xeaf6ff));
        sunburst(c, p, {0, 0.32f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.4f, 0.8f, hx(0xfff0a0));
        float top = 0.08f;
        if (p.y < top) c = mix(hx(0x3f8fd8), hx(0x1a4f8a), sstep(top, -0.5f, p.y));
        ink(c, std::max(p.y - top, -(p.y - top + 0.06f)), ICE);
        barfi(c, p, {-0.2f, top + 0.07f}, 0.5f, t, bf(t, true));
        for (int k = 0; k < 3; k++) {
            float fx = (float)std::fmod((t * 0.08 + k * 0.33), 1.0) * 1.3f - 0.65f;
            V2 fp{k % 2 ? -fx : fx, -0.12f - 0.12f * k};
            float dir = k % 2 ? -1.f : 1.f;
            V2 q = p - fp; q.x *= dir;
            ink(c, ell(q, {0, 0}, {0.06f, 0.032f}), k == 1 ? hx(0xf2994a) : hx(0xf2c94c), 0.003f);
            V2 tail[3] = {{-0.05f, 0}, {-0.09f, 0.03f}, {-0.09f, -0.03f}};
            ink(c, sdPoly(tail, 3, q), k == 1 ? hx(0xf2994a) : hx(0xf2c94c), 0.003f);
            fill(c, len(q - V2{0.03f, 0.008f}) - 0.007f, INK);
            for (int b = 0; b < 2; b++) {
                float u = (float)std::fmod(t * 0.7 + k * 0.4 + b * 0.5, 1.0);
                fill(c, std::fabs(len(p - fp - V2{0.07f * dir, 0.03f + 0.12f * u}) - 0.008f) - 0.002f, WHT, 0.8f * (1 - u));
            }
        }
        tag(c, p, rl::T_LAKE, {0.2f, 0.25f}, SP(V[5] + 0.4, 0.5, t), CREAM, INK);
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out43/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
