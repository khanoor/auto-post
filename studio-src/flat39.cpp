// s39 "Bhookamp kyun aata hai?" - flat explainer. Character: Dhartu (the Earth).
#include "flat.hpp"
#include "timeline39.hpp"
#include "reel39.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 MANT = hx(0xe8642c), MANTD = hx(0xc2441c), L1 = hx(0xc9a26b), L2 = hx(0xb08850), L3 = hx(0xd8b47e), GRASS = hx(0x6fbf6a),
                WALL = hx(0xf3e3c6), WOOD = hx(0xa0683c), SKIN = hx(0xf2c29a);
static float ell(V2 v, V2 cc, V2 r) { V2 d{(v.x - cc.x) / r.x, (v.y - cc.y) / r.y}; return (len(d) - 1) * std::min(r.x, r.y); }
static Face ef(double t, bool happy = false) {
    Face f; f.sep = 0.042f; f.er = 0.021f; f.ey = 0.01f; f.my = -0.035f; f.mw = 0.022f; f.happy = happy;
    f.blink = std::fmod(t, 3.0) < 0.12 ? (float)std::sin(PI * std::fmod(t, 3.0) / 0.12) : 0.f;
    return f;
}
static void dhartu(V3& c, V2 p, V2 o, float r, double t, const Face& f) {
    earth(c, p, o, r, t);
    if (len(p - o) < r) face(c, (p - o) * (0.1f / r) * 1.4f, r / 0.14f, f);
}
static void house(V3& c, V2 p, V2 b, float s, float tilt) {
    V2 q = rot((p - b) * (1.f / s), -tilt);
    if (std::fabs(q.x) > 0.1f || q.y < -0.01f || q.y > 0.15f) return;
    ink(c, rbox(q, {0, 0.035f}, {0.05f, 0.035f}, 0.004f) * s, WALL, 0.003f);
    ink(c, std::max(std::fabs(q.x) * 0.9f + (q.y - 0.07f) - 0.06f, 0.07f - q.y) * s, RED, 0.003f);
    fill(c, rbox(q, {0.018f, 0.035f}, {0.012f, 0.012f}, 0.002f) * s, hx(0x5a8fd8));
}
static void tree(V3& c, V2 p, V2 b, float s, float tilt) {
    V2 q = rot((p - b) * (1.f / s), -tilt);
    if (std::fabs(q.x) > 0.06f || q.y < -0.01f || q.y > 0.14f) return;
    fill(c, std::max(std::fabs(q.x) - 0.006f, std::max(-q.y, q.y - 0.06f)) * s, WOOD);
    ink(c, (len(q - V2{0, 0.08f}) - 0.04f) * s, hx(0x3f9a4a), 0.003f);
}
// crust cross-section: left plate raised by lift, folds near the join by bend, surface bulge mt (mountains)
static void section(V3& c, V2 p, double t, float lift, float bend, float mt, float jx = 0) {
    float bx = jx + 0.015f * std::sin(p.y * 40);
    float side = p.x < bx ? 1.f : 0.f;
    float bulge = mt * 0.32f * std::exp(-(p.x - jx) * (p.x - jx) / 0.025f) * (1 + 0.15f * std::sin(p.x * 60));
    float top = 0.02f + bulge + side * lift + 0.01f * std::sin(p.x * 7);
    float yy = p.y - side * lift + bend * 0.06f * std::exp(-std::fabs(p.x - jx) * 7) - bulge * 0.8f;
    if (p.y < -0.32f) {
        c = mix(MANT, MANTD, sstep(-0.32f, -0.5f, p.y));
        fill(c, std::fabs(std::fmod(p.x * 4 + (float)t * 0.2f + 10.f, 1.f) - 0.5f) - 0.02f, hx(0xffa060), 0.3f);
    } else if (p.y < top) {
        int band = (int)std::floor((yy + 1.f) / 0.07f);
        c = band % 3 == 0 ? L1 : band % 3 == 1 ? L2 : L3;
        if (mt > 0 && p.y > top - 0.06f && bulge > 0.12f) c = WHT;
        else if (p.y > top - 0.025f) c = GRASS;
    }
    fill(c, std::fabs(p.y - top) - 0.004f, INK);
    fill(c, std::max(std::fabs(p.x - bx) - 0.004f, std::max(p.y - top, -0.32f - p.y)), INK);
    fill(c, std::fabs(p.y + 0.32f) - 0.003f, INK, 0.6f);
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    float shake = s.sc == 3 ? (float)(std::max(0.0, 1 - (t - PH[3][1]) / 1.6) * (t > PH[3][1] ? 1 : 0)) : 0.f;
    if (shake > 0) p = p + V2{0.025f * shake * (float)std::sin(t * 70), 0.018f * shake * (float)std::sin(t * 53 + 1)};
    V3 c = vgrad(p, hx(0x7bc2f2), hx(0xe2f3ff));
    switch (s.sc) {
    case 0: {
        c = vgrad(p, hx(0x1a1f45), hx(0x3a3f7a));
        stars(c, p, {0, 0}, 1);
        float in = SP(0.0, 0.8, t);
        Face f = ef(t); f.open = t > PH[0][1] && t < PH[0][1] + 1.2; f.look = {0.4f, 0.5f};
        V2 o{0.0f + 0.008f * (float)std::sin(t * 9) * (t > PH[0][1] ? 1.f : 0.f), 0.0f};
        dhartu(c, p, o, 0.27f * (0.85f + 0.15f * in), t, f);
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.3f, 0.33f}) - 0.075f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.3f, 0.335f}, qp, BLUE); }
        break; }
    case 1: {  // the crust is made of big pieces: plates
        c = vgrad(p, hx(0x1a1f45), hx(0x3a3f7a));
        stars(c, p, {0, 0}, 1);
        V2 o{0, 0.0f}; float r = 0.36f;
        Face f = ef(t, true);
        dhartu(c, p, o, r, t * 0.3, f);
        float a = E(V[1] + 0.4, PH[1][1] + 0.5, t);
        if (len(p - o) < r - 0.004f) {
            V2 q = (p - o) * (1 / r);
            float d1 = std::fabs(q.y - (0.35f + 0.12f * std::sin(q.x * 5 + 1))), d2 = std::fabs(q.y - (-0.4f + 0.1f * std::sin(q.x * 6 + 2)));
            float d3 = std::max(std::fabs(q.x - (0.15f + 0.12f * std::sin(q.y * 4))), q.y - 0.4f);
            float d4 = std::max(std::fabs(q.x + 0.45f + 0.08f * std::sin(q.y * 6)), q.y + 0.4f);
            float d = std::min({d1, d2, d3, d4}) * r;
            int id = (q.y > 0.35f + 0.12f * std::sin(q.x * 5 + 1)) ? 0 : (q.y < -0.4f + 0.1f * std::sin(q.x * 6 + 2)) ? 1 : (q.x > 0.15f + 0.12f * std::sin(q.y * 4)) ? 2 : 3;
            fill(c, -1, RAINBOW[(id * 2 + 1) % 7], 0.18f * E(PH[1][2], PH[1][2] + 0.6, t));
            fill(c, d - 0.009f, RED, a);
            fill(c, d - 0.004f, hx(0xffd27a), a);
            face(c, (p - o) * (0.1f / r) * 1.4f, r / 0.14f, f);
        }
        tag(c, p, rl::T_PLATES, {0.28f, -0.36f}, SP(PH[1][2], 0.5, t), CREAM, INK);
        break; }
    case 2: {  // the plates creep and push each other
        float mv = 0.01f * (float)(t - V[2]);
        section(c, p, t, 0, E(V[2] + 1, V[3], t) * 0.4f, 0);
        house(c, p, {-0.3f, 0.02f}, 1.f, 0); tree(c, p, {-0.15f, 0.03f}, 1.f, 0);
        house(c, p, {0.28f, 0.02f}, 1.f, 0); tree(c, p, {0.15f, 0.03f}, 1.f, 0);
        float a = E(V[2] + 0.2, V[2] + 0.8, t);
        arrow(c, p, {-0.45f + mv, -0.17f}, {-0.12f + mv, -0.17f}, 0.016f, YEL, a);
        arrow(c, p, {0.45f - mv, -0.17f}, {0.12f - mv, -0.17f}, 0.016f, YEL, a);
        break; }
    case 3: {  // pressure builds, then the rocks slip suddenly
        float pr = E(V[3], PH[3][1], t);
        bool slip = t >= PH[3][1];
        float lift = slip ? 0.05f * E(PH[3][1], PH[3][1] + 0.15, t) : 0.f;
        section(c, p, t, lift, slip ? 0.f : pr, 0);
        float tl = shake * 0.25f * (float)std::sin(t * 40);
        house(c, p, {-0.3f, 0.02f + lift}, 1.f, tl); tree(c, p, {-0.15f, 0.03f + lift}, 1.f, -tl);
        house(c, p, {0.28f, 0.02f}, 1.f, -tl); tree(c, p, {0.15f, 0.03f}, 1.f, tl);
        if (!slip) {
            arrow(c, p, {-0.45f, -0.17f}, {-0.12f, -0.17f}, 0.016f, YEL, 1);
            arrow(c, p, {0.45f, -0.17f}, {0.12f, -0.17f}, 0.016f, YEL, 1);
        }
        V2 mc{0.0f, 0.36f};  // pressure bar
        ink(c, rbox(p, mc, {0.2f, 0.03f}, 0.03f), hx(0x2a2f45), 0.003f);
        float fw = 0.19f * (slip ? 1 - E(PH[3][1], PH[3][1] + 0.6, t) : pr);
        if (fw > 0.005f) fill(c, rbox(p, mc + V2{-0.19f + fw, 0}, {fw, 0.02f}, 0.02f), mix(YEL, RED, pr));
        text(c, p, rl::T_PRESS, mc + V2{0, 0.06f}, 1, INK);
        float bp = SP(PH[3][1], 0.4, t);
        if (slip) {
            for (int k = 0; k < 8; k++) { float u = (float)std::fmod((t - PH[3][1]) * 0.8 + k * 0.125, 1.0); fill(c, len(p - V2{-0.4f + 0.11f * k, 0.06f + 0.1f * u}) - 0.012f * (1 - u), hx(0xc9b08a), 1 - u); }
            text(c, p, rl::T_BOOM, {0, 0.24f}, bp * (1 + 0.05f * shake), RED);
        }
        break; }
    case 4: {  // the same push built the Himalaya
        float mt = E(V[4] - 0.2, PH[4][2] + 0.6, t);
        section(c, p, t, 0, 0.3f, mt);
        house(c, p, {-0.38f, 0.02f}, 0.8f, 0); tree(c, p, {0.4f, 0.03f}, 0.9f, 0);
        arrow(c, p, {-0.48f, -0.17f}, {-0.2f, -0.17f}, 0.016f, YEL, 1);
        arrow(c, p, {0.48f, -0.17f}, {0.2f, -0.17f}, 0.016f, YEL, 1);
        tag(c, p, rl::T_INDIA, {-0.33f, -0.25f}, SP(V[4] + 0.3, 0.5, t), CREAM, INK);
        tag(c, p, rl::T_ASIA, {0.33f, -0.25f}, SP(V[4] + 0.5, 0.5, t), CREAM, INK);
        tag(c, p, rl::T_HIM, {-0.22f, 0.3f}, SP(PH[4][1], 0.5, t), CREAM, INK);
        break; }
    case 5: {  // drop, cover, hold on
        c = vgrad(p, WALL, hx(0xe8d2ad));
        ink(c, rbox(p, {-0.3f, 0.25f}, {0.1f, 0.12f}, 0.01f), hx(0x9fd6ff), 0.005f);
        fill(c, std::max(std::fabs(p.x + 0.3f) - 0.004f, std::fabs(p.y - 0.25f) - 0.12f), WOOD);
        fill(c, std::max(std::fabs(p.y - 0.25f) - 0.004f, std::fabs(p.x + 0.3f) - 0.1f), WOOD);
        fill(c, p.y + 0.36f, hx(0xb98a5a));
        fill(c, std::fabs(p.y + 0.36f) - 0.004f, INK);
        float wob = 0.006f * (float)std::sin(t * 30) * (1 - E(V[5], V[5] + 1.5, t));
        V2 tc{0.02f + wob, -0.02f};
        ink(c, rbox(p, tc, {0.3f, 0.025f}, 0.008f), WOOD, 0.004f);
        for (int k = -1; k <= 1; k += 2) ink(c, rbox(p, tc + V2{k * 0.26f, -0.17f}, {0.015f, 0.15f}, 0.004f), WOOD, 0.004f);
        float hide = E(V[5] - 0.1, PH[5][0] + 1.3, t);
        V2 kc = V2{0.42f, -0.24f} * (1 - hide) + V2{0.02f, -0.24f} * hide;
        float cover = E(PH[5][1] - 0.1, PH[5][1] + 0.3, t), hold = E(PH[5][2] - 0.1, PH[5][2] + 0.3, t);
        V2 hd = kc + V2{0, 0.07f - 0.02f * cover};
        if (hold > 0) fill(c, sdSeg(p, kc + V2{0.05f, 0.01f}, kc + V2{0.05f, 0.01f} + (tc + V2{0.245f, -0.2f} - kc - V2{0.05f, 0.01f}) * hold) - 0.014f, hx(0x2f80ed));
        ink(c, ell(p, kc, {0.09f, 0.07f}), hx(0x2f80ed));
        ink(c, len(p - hd) - 0.065f, SKIN);
        fill(c, std::max(len(p - hd) - 0.068f, (hd.y + 0.02f) - p.y + 0.012f * std::sin(p.x * 70)), INK);
        Face f; f.sep = 0.025f; f.er = 0.011f; f.ey = -0.01f; f.my = -0.035f; f.mw = 0.014f; f.happy = cover > 0.5f;
        face(c, p - hd, 1.f, f);
        if (cover > 0) for (int k = -1; k <= 1; k += 2) {
            V2 hnd = hd + V2{k * 0.045f, 0.05f} * cover + V2{k * 0.08f, -0.08f} * (1 - cover);
            fill(c, sdSeg(p, kc + V2{k * 0.05f, 0.03f}, hnd) - 0.013f, hx(0x2f80ed));
            ink(c, len(p - hnd) - 0.018f, SKIN, 0.003f);
        }
        Face g = ef(t, t < PH[5][3]);
        dhartu(c, p, {0.32f, 0.26f}, 0.09f, t, g);
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out39/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
