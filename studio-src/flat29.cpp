// s29 "Internet ka taar samundar ke neeche kaise jaata hai?" - flat explainer. Character: Taaru (a cable plug).
#include "flat.hpp"
#include "timeline29.hpp"
#include "reel29.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 CABLE = hx(0x2b2f45), PLUG = hx(0xffc83d), METAL = hx(0xc9ced9), SAND = hx(0xe3c48a), DEEP = hx(0x0b1d3f),
                GLOW = hx(0x7ff3ff), HULL = hx(0xd9473c);
static Face tf(double t, bool happy = false) {
    Face f; f.sep = 0.032f; f.er = 0.015f; f.ey = 0.008f; f.my = -0.028f; f.mw = 0.016f; f.happy = happy;
    f.blink = std::fmod(t, 3.0) < 0.12 ? (float)std::sin(PI * std::fmod(t, 3.0) / 0.12) : 0.f;
    return f;
}
// Taaru: plug head with a face, metal tip on top, cable tail wiggling down to `tail`
static void taaru(V3& c, V2 p, V2 ctr, float s, double t, const Face& f, V2 tail) {
    float dt_ = 1e9f; V2 prev = ctr + V2{0, -0.08f * s};
    for (int i = 1; i <= 10; i++) {
        float u = i / 10.f;
        V2 nx = prev + (tail - prev) * (1.f / (11 - i)) + V2{0.012f * std::sin((float)t * 3 + i), 0};
        dt_ = std::min(dt_, sdSeg(p, prev, nx));
        prev = nx; (void)u;
    }
    ink(c, dt_ - 0.014f * s, CABLE, 0.003f);
    V2 q = (p - ctr) * (1.f / s);
    if (len(q) > 0.25f) return;
    ink(c, rbox(q, {0, 0.1f}, {0.045f, 0.03f}, 0.008f) * s, METAL);
    if (rbox(q, {0, 0.1f}, {0.045f, 0.03f}, 0.008f) < 0) for (int k = 0; k < 4; k++) fill(c, sdBox(q - V2{-0.027f + 0.018f * k, 0.115f}, {0.004f, 0.012f}) * s, hx(0xd4a640));
    ink(c, rbox(q, {0, 0}, {0.075f, 0.085f}, 0.035f) * s, PLUG);
    face(c, q * 1.0f, s, f);
}
static void bubbles(V3& c, V2 p, double t, float y0, float y1, int n, int seed) {
    for (int i = 0; i < n; i++) {
        float u = (float)std::fmod(t * (0.08 + 0.05 * rnd(i, seed)) + rnd(i, seed + 1), 1.0);
        V2 o{((float)rnd(i, seed + 2) - 0.5f) * 1.05f + 0.01f * std::sin((float)t * 3 + i), y0 + (y1 - y0) * u};
        float r = 0.006f + 0.008f * (float)rnd(i, seed + 3);
        fill(c, std::fabs(len(p - o) - r) - 0.0025f, WHT, 0.6f);
    }
}
static V3 underwater(V2 p, float surf) { return mix(hx(0x2f86d6), DEEP, sstep(surf, -0.8f, p.y)); }
static void fish(V3& c, V2 p, V2 o, float s, V3 col, float dir) {
    V2 q = (p - o) * (1.f / s); q.x *= dir;
    float b = len(V2{q.x, q.y * 1.8f}) - 0.04f;
    float tl_ = std::max(std::fabs(q.y) - (q.x - 0.03f) * 0.9f, -(q.x - 0.03f));
    tl_ = std::max(tl_, q.x - 0.075f);
    ink(c, std::min(b, tl_) * s * 0.7f, col, 0.002f);
    fill(c, (len(q - V2{-0.018f, 0.006f}) - 0.006f) * s, INK);
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c;
    switch (s.sc) {
    case 0: {
        float surf = 0.3f;
        c = p.y > surf ? vgrad(p, hx(0x5aa6ee), hx(0xcfeaff)) : underwater(p, surf);
        if (p.y > surf) sun(c, p, {-0.32f, 0.42f}, 0.05f, t);
        sea(c, p, surf, t, hx(0x2f86d6));
        if (p.y < surf - 0.02f) c = mix(c, underwater(p, surf), 0.0f);
        bubbles(c, p, t, -0.45f, surf, 18, 11);
        fill(c, p.y + 0.42f + 0.02f * std::sin(p.x * 6), SAND);
        fish(c, p, {0.3f + 0.05f * (float)std::sin(t), -0.05f}, 1.2f, hx(0xff9a4a), 1);
        float in = (float)spring(-0.2, 0.9, t);
        Face f = tf(t); f.open = t > PH[0][1] && t < PH[0][1] + 1.3; f.look = {0.3f, 0.6f};
        taaru(c, p, {-0.05f, 0.02f + 0.015f * (float)std::sin(t * 2)}, 1.5f * (0.9f + 0.1f * in), t, f, {-0.25f, -0.42f});
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.24f, 0.2f}) - 0.075f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.24f, 0.205f}, qp, BLUE); }
        break; }
    case 1: {  // map: continents joined by glowing sea cables
        c = vgrad(p, hx(0x16306a), hx(0x0b1d3f));
        for (int i = 0; i < 6; i++) fill(c, std::fabs(p.y - (-0.4f + 0.16f * i) - 0.01f * std::sin(p.x * 10 + (float)t + i)) - 0.002f, hx(0x2a4f8f), 0.6f);
        V2 L{-0.33f, 0.05f}, R{0.34f, 0.08f};
        float dl = std::min(len(V2{(p.x - L.x) * 1.1f, p.y - L.y}) - 0.12f, len(V2{p.x - L.x - 0.03f, (p.y - L.y + 0.14f) * 1.2f}) - 0.06f);
        float dr = std::min(len(V2{(p.x - R.x) * 1.0f, p.y - R.y}) - 0.12f, len(V2{p.x - R.x + 0.02f, p.y - R.y - 0.15f}) - 0.06f);
        ink(c, dl, LAND, 0.004f); ink(c, dr, hx(0x6ccf7a), 0.004f);
        tag(c, p, rl::T_INDIA, L + V2{0.0f, 0.02f}, SP(V[1] + 0.3, 0.5, t), CREAM, INK);
        tag(c, p, rl::T_WORLD, R + V2{0.0f, 0.02f}, SP(V[1] + 0.5, 0.5, t), CREAM, INK);
        for (int k = 0; k < 3; k++) {  // three cable routes, each a sagging arc
            V2 a = L + V2{0.11f, -0.08f + 0.07f * k}, b = R + V2{-0.11f, -0.06f + 0.07f * k};
            float g = E(V[1] + 0.4 + 0.3 * k, V[1] + 1.6 + 0.3 * k, t);
            float sag = 0.12f + 0.05f * k;
            auto pt = [&](float u) { return a + (b - a) * u - V2{0, sag * 4 * u * (1 - u)}; };
            float d = 1e9f;
            for (int j = 0; j < 16; j++) { float u0 = j / 16.f, u1 = (j + 1) / 16.f; if (u0 > g) break; d = std::min(d, sdSeg(p, pt(u0), pt(std::min(u1, g)))); }
            fill(c, d - 0.012f, GLOW, 0.25f);
            fill(c, d - 0.005f, GLOW);
            if (g >= 1) for (int j = 0; j < 4; j++) {
                float u = (float)std::fmod(t * 0.35 + j / 4.0 + k * 0.13, 1.0);
                if (k == 1) u = 1 - u;
                fill(c, len(p - pt(u)) - 0.013f, WHT);
            }
        }
        break; }
    case 2: {  // cable ship lays the cable
        float surf = 0.2f, tt = (float)(t - SC[2]);
        c = p.y > surf ? vgrad(p, hx(0x5aa6ee), hx(0xcfeaff)) : underwater(p, surf);
        if (p.y > surf) for (int i = 0; i < 2; i++) ink(c, sdCloud(p, {-0.35f + 0.7f * i - 0.01f * tt, 0.4f}, 0.05f), WHT, 0.003f);
        V2 sh{-0.05f + 0.012f * tt, surf + 0.005f * (float)std::sin(t * 2)};
        float bed = -0.42f;
        // cable: from the stern down to the seabed, then along the seabed behind the ship
        V2 stern = sh + V2{-0.2f, 0.02f}, touch{sh.x - 0.42f, bed + 0.01f};
        float dc = 1e9f; V2 prev = stern;
        for (int j = 1; j <= 12; j++) { float u = j / 12.f; V2 nx = stern + (touch - stern) * u + V2{-0.08f * std::sin(u * (float)PI), 0}; dc = std::min(dc, sdSeg(p, prev, nx)); prev = nx; }
        dc = std::min(dc, sdSeg(p, touch, {-0.7f, bed + 0.01f}));
        ink(c, dc - 0.006f, CABLE, 0.002f);
        // ship
        float hull = std::max(rbox(p, sh + V2{0, -0.01f}, {0.25f, 0.045f}, 0.02f), -(p.y - (sh.y - 0.06f + 0.25f * std::fabs(p.x - sh.x) * 0.0f)));
        ink(c, rbox(p, sh + V2{0.08f, 0.08f}, {0.08f, 0.05f}, 0.01f), WHT);
        for (int k = 0; k < 3; k++) fill(c, len(p - (sh + V2{0.04f + 0.04f * k, 0.09f})) - 0.01f, hx(0x7fb7f0));
        ink(c, rbox(p, sh + V2{0.12f, 0.16f}, {0.015f, 0.04f}, 0.005f), HULL, 0.003f);
        V2 drum = sh + V2{-0.1f, 0.075f};
        ink(c, len(p - drum) - 0.055f, hx(0x8a93a8));
        fill(c, std::fabs(len(p - drum) - 0.035f) - 0.006f, CABLE);
        { V2 q = rot(p - drum, (float)t * 3); fill(c, std::min(sdBox(q, {0.05f, 0.004f}), sdBox(q, {0.004f, 0.05f})), DGREY); }
        ink(c, hull, HULL);
        fill(c, std::fabs(p.y - (sh.y - 0.03f)) - 0.006f, WHT, hull < 0 ? 1.f : 0.f);
        sea(c, p, surf, t, hx(0x2f86d6));
        if (p.y < surf - 0.01f) { c = mix(c, underwater(p, surf), 0.35f); ink(c, dc - 0.006f, CABLE, 0.002f); }
        fill(c, p.y - bed + 0.01f * std::sin(p.x * 9), SAND);
        bubbles(c, p, t, bed, surf - 0.02f, 10, 23);
        tag(c, p, rl::T_SHIP, sh + V2{0.0f, 0.27f}, SP(V[2] + 0.6, 0.5, t), CREAM, INK);
        Face f = tf(t, true);
        taaru(c, p, touch + V2{0.12f, 0.12f}, 0.7f, t, f, touch + V2{0.05f, -0.0f});
        break; }
    case 3: {  // shore: buried by a plough; deep: lies on the seabed
        auto bedY = [](float x) { return x < -0.15f ? -0.02f - (x + 0.6f) * 0.15f : -0.09f - (x + 0.15f) * 1.1f; };
        float by = std::max(bedY(p.x), -0.44f);
        float surf = 0.32f;
        c = p.y > surf ? vgrad(p, hx(0x5aa6ee), hx(0xcfeaff)) : underwater(p, surf + 0.2f);
        sea(c, p, surf, t, hx(0x2f86d6));
        if (p.y < surf - 0.01f) c = mix(c, underwater(p, surf + 0.2f), 0.4f);
        float sandD = p.y - by;
        fill(c, sandD, p.x < -0.15f ? SAND : hx(0x6f7fa3));
        // cable: in a trench (dashed, under sand) on the shore side, on top of the bed in the deep
        float plx = -0.42f + 0.24f * E(SC[3], PH[3][2], t);
        float cy = by + (p.x < -0.15f ? -0.03f : 0.012f);
        float dcab = std::fabs(p.y - cy) - 0.011f;
        bool laid = p.x < plx || p.x > -0.15f;
        if (laid) {
            if (p.x < -0.15f) { fill(c, dcab, hx(0x6b5a40), 0.8f); }
            else { fill(c, dcab - 0.01f, GLOW, 0.25f); ink(c, dcab, CABLE, 0.002f); }
        }
        if (p.x > -0.15f) for (int i = 0; i < 3; i++) {  // glowing deep-sea fish
            V2 o{0.15f + 0.12f * i, -0.2f + 0.05f * (float)std::sin(t * 1.5 + i)};
            fill(c, len(p - (o + V2{-0.04f, 0.03f})) - 0.01f, GLOW, 0.9f);
            fish(c, p, o, 0.9f, hx(0x5a6b9a), -1);
        }
        // plough (yellow sled) on the shore bed
        V2 pl{plx, bedY(plx) + 0.03f};
        ink(c, rbox(rot(p - pl, 0.15f), {0, 0}, {0.06f, 0.028f}, 0.01f), PLUG, 0.003f);
        ink(c, sdSeg(p, pl + V2{0.03f, -0.02f}, pl + V2{0.035f, -0.06f}) - 0.008f, DGREY, 0.002f);
        fill(c, sdSeg(p, pl + V2{0.04f, 0.02f}, pl + V2{0.2f, 0.42f}) - 0.003f, INK, 0.7f);  // tow line to the ship
        tag(c, p, rl::T_PLOUGH, pl + V2{0.02f, 0.12f}, SP(PH[3][1], 0.5, t), CREAM, INK);
        tag(c, p, rl::T_DEEP, {0.28f, -0.05f}, SP(PH[3][2], 0.5, t), CREAM, BLUE);
        break; }
    case 4: {  // inside the cable
        c = vgrad(p, hx(0x16306a), hx(0x0b1d3f));
        V2 cc{0, 0.12f};
        float r = len(p - cc), ang = std::atan2(p.y - cc.y, p.x - cc.x);
        float g = SP(V[4] + 0.2, 0.7, t);
        float R = 0.22f * g;
        if (g > 0) {
            ink(c, r - R, hx(0x23263a));
            fill(c, r - R * 0.82f, hx(0x3a3f58));
            for (int k = 0; k < 18; k++) { float a = k * 2 * (float)PI / 18; fill(c, len(p - (cc + V2{std::cos(a), std::sin(a)} * R * 0.7f)) - R * 0.1f, METAL); }
            fill(c, r - R * 0.55f, hx(0xd98a3a));
            fill(c, r - R * 0.47f, hx(0xf1e9d4));
            fill(c, r - R * 0.38f, hx(0x1b2340));
            float pulse = 0.5f + 0.5f * (float)std::sin(t * 6);
            for (int k = 0; k < 8; k++) {
                float a = k * 2 * (float)PI / 8 + 0.2f;
                V2 o = cc + V2{std::cos(a), std::sin(a)} * R * 0.22f;
                fill(c, len(p - o) - R * 0.1f, GLOW, 0.3f + 0.3f * pulse);
                fill(c, len(p - o) - R * 0.05f, RAINBOW[k % 7]);
            }
            (void)ang;
        }
        // a single fibre, zoomed: light pulses racing along it
        float fg = E(PH[4][1] - 0.4, PH[4][1] + 0.4, t);
        if (fg > 0) {
            float fy = -0.27f, x1 = -0.5f + 1.0f * fg;
            if (p.x < x1) {
                fill(c, std::fabs(p.y - fy) - 0.03f, hx(0x2a4f8f), 0.8f);
                fill(c, std::fabs(p.y - fy) - 0.012f, hx(0xbfefff), 0.6f);
                for (int j = 0; j < 6; j++) {
                    float px = (float)std::fmod(t * 0.9 + j / 6.0, 1.0) - 0.5f;
                    if (px > x1) continue;
                    float d = len(V2{(p.x - px) * 0.25f, p.y - fy}) - 0.012f;
                    fill(c, d - 0.01f, GLOW, 0.5f);
                    fill(c, d, WHT);
                }
            }
            fill(c, sdSeg(p, cc + V2{0.03f, -0.04f}, {0.1f, fy + 0.03f}) - 0.002f, WHT, 0.5f * fg);
            tag(c, p, rl::T_FIBER, {0.32f, fy + 0.08f}, SP(PH[4][1], 0.5, t), CREAM, BLUE);
        }
        break; }
    case 5: {
        float surf = -0.12f;
        c = p.y > surf ? vgrad(p, hx(0x5aa6ee), hx(0xcfeaff)) : underwater(p, surf);
        if (p.y > surf) sunburst(c, p, {0, 0.15f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.6f, 1.2f, hx(0xfff0a0));
        sea(c, p, surf, t, hx(0x2f86d6));
        fill(c, p.y + 0.44f + 0.015f * std::sin(p.x * 7), SAND);
        float cd = std::fabs(p.y + 0.4f) - 0.007f;
        ink(c, cd, CABLE, 0.002f);
        for (int j = 0; j < 5; j++) { float px = (float)std::fmod(t * 0.4 + j / 5.0, 1.0) * 1.2f - 0.6f; fill(c, len(p - V2{px, -0.4f}) - 0.01f, GLOW); }
        // kid with a tablet on a little island
        V2 k{0.0f, 0.1f};
        ink(c, std::max(len(p - V2{0, surf - 0.12f}) - 0.2f, -(p.y - surf + 0.02f)), SAND, 0.003f);
        ink(c, rbox(p, k + V2{0, -0.1f}, {0.06f, 0.08f}, 0.03f), hx(0x3f8fd8));
        ink(c, len(p - k) - 0.06f, hx(0xf2c29a));
        fill(c, std::max(len(p - (k + V2{0, 0.02f})) - 0.06f, -(p.y - (k.y + 0.03f))), hx(0x3b2a20));
        { Face kf; kf.sep = 0.024f; kf.er = 0.009f; kf.ey = -0.004f; kf.my = -0.026f; kf.mw = 0.012f; kf.happy = true; kf.cheek = 1; face(c, p - k, 1, kf); }
        ink(c, rbox(p, k + V2{0.0f, -0.1f}, {0.07f, 0.045f}, 0.01f), INK, 0.003f);
        fill(c, rbox(p, k + V2{0.0f, -0.1f}, {0.06f, 0.036f}, 0.006f), hx(0xff4d6d));
        { V2 q = p - (k + V2{0.003f, -0.1f}); fill(c, std::max(std::fabs(q.y) * 1.2f + q.x * 0.6f - 0.012f, -q.x - 0.012f), WHT); }
        tag(c, p, rl::T_THANKS, {0.0f, 0.36f}, SP(PH[5][1] + 0.4, 0.6, t), YEL, INK);
        Face f = tf(t, t < PH[5][2]); f.look = {0, 0.6f};
        taaru(c, p, {0.32f, -0.26f + 0.015f * (float)std::sin(t * 2)}, 0.8f, t, f, {0.32f, -0.4f});
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out29/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
