// s45 "Jugnu kaise chamakta hai?" - story reel. The power goes out in the village; Chiku asks Nani where the fireflies keep their battery.
// Belly chemical + oxygen = cold light; the blinking is their language. In the end Chiku blinks his torch and a firefly comes to him.
#include "story.hpp"
#include "timeline45.hpp"
#include "reel45.hpp"
using namespace tl;
static St prep(int f) { return prepStory(f, SC, END); }
static const V3 LUME = hx(0xe6ff5a), LUME2 = hx(0xb4f03c), NIGHT = hx(0x101a3e), DUSK = hx(0x35407e), HEADC = hx(0xf0a45e), SHELL = hx(0x5a3a2e), CHEMC = hx(0xc060e0), OXYC = hx(0x59b8ff);

static float blinkGlow(double t, float ph) { float x = (float)std::fmod(t * 0.55 + ph, 1.0); return sstep(0.0f, 0.12f, x) * (1 - sstep(0.3f, 0.6f, x)); }
// firefly seen from the front: head, dark jacket, round glowing belly; g = belly glow, open = see-through belly
static void jugnu(V3& c, V2 p, V2 o, float s, double t, float g, Face f, bool girl = false, float open = 0) {
    glow(c, p, o + V2{0, -0.11f} * s, 0.42f * s, LUME, 0.65f * g);
    V2 q = (p - o) * (1.f / s);
    if (len(q) > 0.36f) return;
    float fl = 0.35f * (float)std::sin(t * 38);
    for (int k = -1; k <= 1; k += 2) {
        V2 w = rot(q - V2{k * 0.05f, 0.03f}, -k * (0.25f + fl));
        float d = ell(w, {k * 0.1f, 0.05f}, {0.115f, 0.045f});
        fill(c, d * s, hx(0xdff0ff), 0.45f); fill(c, (std::fabs(d) - 0.003f) * s, INK, 0.7f);
    }
    V3 bel = mix(hx(0x9aa05a), mix(LUME2, LUME, g), 0.25f + 0.75f * g);
    float b = ell(q, {0, -0.115f}, {0.08f, 0.1f});
    ink(c, b * s, open > 0 ? mix(bel, hx(0x3a4a2a), open * (1 - g) * 0.8f) : bel);
    fill(c, std::max(b + 0.006f, len(q - V2{-0.03f, -0.085f}) - 0.022f) * s, WHT, 0.35f);
    if (open <= 0) for (int k = 0; k < 2; k++) fill(c, std::max(b, std::fabs(q.y + 0.13f + 0.032f * k + 1.6f * q.x * q.x) - 0.0022f) * s, hx(0x7a8a30), 0.8f);
    ink(c, ell(q, {0, -0.01f}, {0.07f, 0.055f}) * s, SHELL, 0.0035f);
    fill(c, std::max(ell(q, {0, -0.01f}, {0.07f, 0.055f}), std::fabs(q.x) - 0.002f) * s, INK);
    for (int k = -1; k <= 1; k += 2) {
        fill(c, (sdSeg(q, {k * 0.055f, -0.01f}, {k * 0.105f, -0.035f + 0.008f * (float)std::sin(t * 4 + k)}) - 0.006f) * s, INK);
        V2 a{k * 0.03f, 0.15f}, e{k * 0.065f, 0.215f + 0.006f * (float)std::sin(t * 5 + k)};
        fill(c, (sdSeg(q, a, e) - 0.004f) * s, INK); ink(c, (len(q - e) - 0.011f) * s, girl ? PINK : SAFF, 0.0025f);
    }
    ink(c, (len(q - V2{0, 0.09f}) - 0.078f) * s, HEADC, 0.0035f);
    if (girl) for (int k = -1; k <= 1; k += 2) { V2 tr[3] = {{0.03f, 0.165f}, {0.03f + k * 0.035f, 0.185f}, {0.03f + k * 0.035f, 0.145f}}; ink(c, sdPoly(tr, 3, q) * s, PINK, 0.0025f); }
    f.sep = 0.034f; f.er = 0.02f; f.my = -0.034f; f.mw = 0.018f; f.blink = blinkAt(t, girl ? 2.1 : 0.9);
    face(c, q - V2{0, 0.09f}, s, f);
}
static void swarm(V3& c, V2 p, double t, float y0, float y1, int n, float amt, uint32_t seed) {  // far fireflies: drifting, blinking dots
    for (int i = 0; i < n; i++) {
        V2 o{(float)rnd(i, seed) * 1.16f - 0.58f + 0.05f * (float)std::sin(t * 0.7 + i * 2.1), y0 + (y1 - y0) * (float)rnd(i, seed + 1) + 0.035f * (float)std::sin(t * 1.1 + i)};
        if (len(p - o) > 0.09f) continue;
        float g = blinkGlow(t, (float)rnd(i, seed + 2)) * amt;
        glow(c, p, o, 0.075f, LUME, 0.8f * g);
        fill(c, len(p - o) - 0.0045f, mix(hx(0x3a3a30), LUME, g), amt);
    }
}
static void hut(V3& c, V2 p, V2 b, float s, float lit) {
    V2 q = (p - b) * (1 / s); if (std::fabs(q.x) > 0.24f || q.y > 0.36f || q.y < -0.02f) return;
    ink(c, rbox(q, {0, 0.09f}, {0.14f, 0.09f}, 0.004f) * s, hx(0x6a5470), 0.003f);
    for (int k = 0; k < 7; k++) fill(c, len(q - V2{-0.12f + 0.04f * k, 0.025f}) * s - 0.006f * s, hx(0xb9a4b8), 0.6f);
    V2 rf[4] = {{-0.19f, 0.165f}, {0.19f, 0.165f}, {0.07f, 0.3f}, {-0.07f, 0.3f}};
    float r = sdPoly(rf, 4, q); ink(c, r * s, hx(0x5a4a4a), 0.003f);
    fill(c, std::max(r, std::fabs(std::fmod(q.x * (1 + q.y) + 1.f, 0.035f) - 0.0175f) - 0.0016f) * s, hx(0x3c3040));
    ink(c, rbox(q, {-0.05f, 0.06f}, {0.032f, 0.06f}, 0.003f) * s, hx(0x3a2a3a), 0.003f);
    ink(c, rbox(q, {0.06f, 0.095f}, {0.032f, 0.03f}, 0.003f) * s, mix(hx(0x232a4a), hx(0xffd36a), lit), 0.003f);
    fill(c, std::min(std::fabs(q.x - 0.06f), std::fabs(q.y - 0.095f)) * s - 0.002f * s + (std::fabs(q.x - 0.06f) > 0.032f || std::fabs(q.y - 0.095f) > 0.03f ? 1.f : 0.f), INK);
    glow(c, p, b + V2{0.06f, 0.095f} * s, 0.16f * s, hx(0xffd36a), 0.5f * lit);
}
static void village(V3& c, V2 p, double t, float lit) {
    c = vgrad(p, NIGHT, DUSK, 0.85f, -0.35f);
    stars(c, p, {0, 0}, 0.8f * sstep(0.02f, 0.35f, p.y), 0, (float)t);
    moon(c, p, {0.38f, 0.44f}, 0.055f); glow(c, p, {0.38f, 0.44f}, 0.2f, hx(0xdfe6ff), 0.25f);
    hills(c, p, -0.1f, hx(0x232d5c));
    for (int k = 0; k < 2; k++) {  // power line
        float X = k ? 0.5f : -0.5f; ink(c, sdSeg(p, {X, -0.2f}, {X, 0.22f}) - 0.007f, hx(0x2a2438), 0.002f); fill(c, sdSeg(p, {X - 0.05f, 0.19f}, {X + 0.05f, 0.19f}) - 0.005f, hx(0x2a2438));
    }
    fill(c, std::fabs(p.y - (0.12f + 0.3f * p.x * p.x)) - 0.0018f + (std::fabs(p.x) > 0.5f ? 1.f : 0.f), hx(0x1a1628));
    hut(c, p, {-0.32f, -0.21f}, 0.95f, lit); hut(c, p, {0.3f, -0.2f}, 0.8f, lit);
    ink(c, p.y - (-0.21f + 0.008f * std::sin(p.x * 9)), hx(0x2c4a4a));
    float gx = std::fmod(p.x + 2.f, 0.045f) - 0.0225f; int gi = (int)((p.x + 2.f) / 0.045f);
    if (p.y > -0.3f && p.y < -0.15f) { float hh = 0.02f + 0.025f * h2(gi, 4); V2 bl[3] = {{-0.012f, -0.215f}, {0.012f, -0.215f}, {0.012f * h2(gi, 5), -0.215f + hh}}; fill(c, sdPoly(bl, 3, V2{gx, p.y}), hx(0x2c4a4a)); }
}
static void lens(V3& c, V2 p, V2 o, float r, V3 bg) { ink(c, len(p - o) - r - 0.012f, CREAM, 0.004f); ink(c, len(p - o) - r, bg, 0.003f); }
static void battery(V3& c, V2 p, V2 o, float s) {
    if (s <= 0.01f) return; V2 q = (p - o) * (1 / s);
    ink(c, rbox(q, {0, 0.075f}, {0.018f, 0.012f}, 0.004f) * s, GREY, 0.003f);
    float d = rbox(q, {0, 0}, {0.038f, 0.068f}, 0.009f); ink(c, d * s, hx(0x3a3f55), 0.003f);
    fill(c, std::max(d, 0.03f - q.y) * s, SAFF);
    fill(c, std::min(sdSeg(q, {-0.013f, -0.02f}, {0.013f, -0.02f}), sdSeg(q, {0, -0.033f}, {0, -0.007f})) * s - 0.004f * s, WHT);
}
static void torch(V3& c, V2 p, V2 o, float a, float s, float on) {
    V2 d = rot(V2{1, 0}, a), q = rot(p - o, -a) * (1 / s);
    if (on > 0 && dot(p - o, d) > 0) { float L = q.x; if (L < 0.95f) fill(c, (std::fabs(q.y) - 0.03f - 0.24f * L) * s, hx(0xfff2a8), 0.5f * on * (1 - L / 0.95f)); }
    V2 hd[4] = {{0.03f, -0.02f}, {0.075f, -0.034f}, {0.075f, 0.034f}, {0.03f, 0.02f}};
    ink(c, std::min(rbox(q, {-0.01f, 0}, {0.05f, 0.018f}, 0.006f), sdPoly(hd, 4, q)) * s, RED, 0.003f);
    ink(c, rbox(q, {0.079f, 0}, {0.006f, 0.033f}, 0.003f) * s, mix(GREY, hx(0xfff2a8), on), 0.0025f);
}
static void bulb(V3& c, V2 p, V2 o, float s, double t, float on) {
    glow(c, p, o, 0.36f * s, hx(0xffc04a), 0.75f * on);
    V2 q = (p - o) * (1 / s);
    ink(c, smin(len(q) - 0.09f, rbox(q, {0, -0.09f}, {0.035f, 0.04f}, 0.01f), 0.04f) * s, mix(hx(0xe8edf5), hx(0xffd94a), on), 0.0035f);
    for (int k = 0; k < 3; k++) ink(c, rbox(q, {0, -0.137f - 0.017f * k}, {0.038f - 0.003f * k, 0.009f}, 0.005f) * s, hx(0x9aa0b0), 0.0025f);
    fill(c, (std::fabs(q.y - 0.02f - 0.016f * std::sin(q.x * 150)) - 0.004f + (std::fabs(q.x) > 0.035f ? 1.f : 0.f)) * s, ORNG);
    fill(c, std::min(sdSeg(q, {-0.035f, 0.02f}, {-0.02f, -0.1f}), sdSeg(q, {0.035f, 0.02f}, {0.02f, -0.1f})) * s - 0.0025f * s, hx(0x8a6a4a));
    for (int k = 0; k < 3; k++) {  // heat waves
        float X = -0.09f + 0.09f * k, u = (float)std::fmod(t * 0.6 + k * 0.3, 1.0), y = 0.13f + 0.08f * u;
        fill(c, std::max(std::fabs(q.x - X - 0.014f * std::sin(q.y * 70 + (float)t * 4)) - 0.0045f, std::fabs(q.y - y) - 0.035f) * s, RED, on * std::sin(u * (float)PI));
    }
}
static void drawScene(V3& c, V2 p, const St& s) {
    double t = s.t;
    switch (s.sc) {
    case 0: {
        village(c, p, t, t < rl::DARK ? (t > 0.75 && std::sin(t * 60) > 0 ? 0.3f : 1.f) : 0.f);
        swarm(c, p, t, -0.18f, 0.42f, 26, E(rl::SEE - 0.3, rl::SEE + 1.2, t), 11);
        float pt = E(rl::SEE + 0.7, rl::SEE + 1.2, t);
        Face n; n.look = {-0.8f, -0.2f}; if (t > rl::SEE) n.look = {-0.5f, 0.7f};
        nani(c, p, {0.19f, -0.47f}, 0.98f, t, {0.1f, 0.19f}, {-0.1f, 0.2f}, n);
        Face k; k.look = t < rl::SEE ? V2{0.2f, 0.f} : V2{0.4f, 0.9f}; k.open = (t > rl::DARK && t < rl::DARK + 0.6) || talk(t, rl::ASK, V[0] + D[0]);
        kid(c, p, {-0.2f, -0.48f}, 1.15f, t, CHIKU, V2{0.09f, 0.11f} * (1 - pt) + V2{0.12f, 0.36f + 0.008f * (float)std::sin(t * 6)} * pt, {-0.09f, 0.11f}, k);
        float g = E(rl::SEE + 0.3, rl::SEE + 1.0, t);
        if (g > 0) { Face f; f.happy = true; jugnu(c, p, {0.0f + 0.05f * (float)std::sin(t * 1.3), 0.16f + 0.4f * (1 - g) + 0.025f * (float)std::sin(t * 2.4)}, 0.62f, t, 0.25f + 0.75f * blinkGlow(t, 0.3f), f); }
        float b = SP(rl::ASK, 0.5, t);
        bubble(c, p, {-0.33f, 0.23f}, {0.17f, 0.105f}, {-0.23f, 0.05f}, b);
        battery(c, p, {-0.39f, 0.225f}, b); text(c, p, rl::QM, {-0.26f, 0.232f}, b, RED);
        break; }
    case 1: {  // Nani: no battery, the belly glows
        village(c, p, t, 0);
        swarm(c, p, t, -0.1f, 0.42f, 14, 1, 31);
        Face n; n.happy = t < rl::NAME; n.look = {-0.4f, 0.8f}; n.open = talk(t, V[1] + 0.9, V[1] + D[1]);
        nani(c, p, {0.3f, -0.48f}, 0.95f, t, {0.1f, 0.18f}, {-0.15f, 0.44f + 0.01f * (float)std::sin(t * 4)}, n);
        Face k; k.look = {0.5f, 0.9f};
        kid(c, p, {-0.36f, -0.48f}, 0.98f, t, CHIKU, {0.08f, 0.12f}, {-0.08f, 0.12f}, k);
        float a = SP(rl::NAME, 0.7, t); V2 o{-0.03f, 0.19f};
        if (a > 0) {
            float r = 0.27f * a; lens(c, p, o, r, hx(0x1f2c5e));
            if (len(p - o) < r) { V3 in = hx(0x1f2c5e); Face f; f.happy = t > rl::BELLY; float gl = t < rl::BELLY ? 0.15f : 0.6f + 0.4f * (float)std::sin((t - rl::BELLY) * 5);
                jugnu(in, p, o + V2{0, 0.015f + 0.01f * (float)std::sin(t * 3)}, 1.08f * a, t, gl, f); c = mix(c, in, cov(len(p - o) - r + 0.002f)); }
        }
        float nb = SP(rl::NOBAT, 0.5, t);
        if (nb > 0) { V2 bo{0.31f, 0.36f}; ink(c, len(p - bo) - 0.1f * nb, WHT, 0.0035f); battery(c, p, bo, nb * 0.85f); cross(c, p, bo, 0.09f, SP(rl::NOBAT + 0.7, 0.4, t)); }
        if (t > rl::BELLY) arrow(c, p, {-0.4f, -0.03f}, {-0.16f, 0.06f}, 0.009f, YEL, E(rl::BELLY, rl::BELLY + 0.2, t));
        break; }
    case 2: {  // fire in the belly?!
        village(c, p, t, 0);
        swarm(c, p, t, -0.1f, 0.3f, 10, 1, 51);
        Face k; k.open = talk(t, rl::FIRE, V[2] + D[2]) || t < rl::FIRE; k.look = {0.6f, 0.9f};
        float hd = E(rl::BURN, rl::BURN + 0.3, t);
        kid(c, p, {-0.2f, -0.52f}, 1.45f, t, CHIKU, V2{0.09f, 0.33f} * (1 - hd) + V2{0.125f, 0.27f} * hd, V2{-0.09f, 0.33f} * (1 - hd) + V2{-0.125f, 0.27f} * hd, k);
        float a = SP(rl::FIRE - 0.15, 0.6, t); V2 o{0.13f, 0.32f};
        think(c, p, o, 0.155f, {-0.05f, 0.12f}, a);
        if (a > 0) {
            Face f; f.open = true; float sh = 0.006f * (float)std::sin(t * 40);
            jugnu(c, p, o + V2{0.03f + sh, 0.0f}, 0.62f * a, t, 0.1f, f);
            flame(c, p, o + V2{0.03f + sh, -0.12f}, 0.115f * a, t, 1);
            text(c, p, rl::QM, o + V2{-0.13f, -0.02f}, SP(rl::BURN, 0.5, t) * 1.05f, RED);
        }
        break; }
    case 3: {  // inside the belly: chemical + oxygen = light
        c = vgrad(p, hx(0x162250), hx(0x2f3f80), 0.8f, -0.4f);
        stars(c, p, {0, 0}, 0.4f, 0, (float)t);
        float in = E(SC[3], SC[3] + 0.9, t), z = 1.15f + 0.8f * in; V2 o{0.0f, 0.12f - 0.06f * in};
        float lit = E(rl::LIT, rl::LIT + 0.35, t) * (0.88f + 0.12f * (float)std::sin(t * 9));
        if (lit > 0) sunburst(c, p, o + V2{0, -0.115f} * z, (float)t * 0.4f, lit * 0.6f, 0.62f, LUME);
        Face f; f.look = {0, -0.9f}; f.happy = lit > 0.5f;
        jugnu(c, p, o, z, t * 0.6, lit, f, false, 1);
        V2 bo = o + V2{0, -0.115f} * z; float R = 0.075f * z;
        if (len(p - bo) < 0.5f) {
            float ch = E(rl::CHEM + 0.3, rl::CHEM + 1.1, t);
            for (int i = 0; i < 9; i++) {  // the chemical, always in the belly
                V2 m = bo + V2{0.75f * R * (float)std::sin(i * 2.4 + t * 0.7), 0.95f * R * (float)std::cos(i * 1.7 + t * 0.55) * 0.85f};
                ink(c, len(p - m) - 0.0165f * ch, CHEMC, 0.0025f);
            }
            for (int i = 0; i < 8; i++) {  // oxygen pairs fly in from both sides
                float u = E(rl::OXY + 0.12 * i, rl::OXY + 1.3 + 0.12 * i, t); if (u <= 0) continue;
                float sd = i % 2 ? 1.f : -1.f; V2 a{sd * 0.56f, bo.y + 0.12f * (float)std::sin(i * 2.3)}, e = bo + V2{0.6f * R * (float)std::sin(i * 2.9 + t), 0.7f * R * (float)std::cos(i * 2.1 + t)};
                V2 m = a + (e - a) * u, d = rot(V2{0.0125f, 0}, (float)t * 2 + i);
                ink(c, std::min(len(p - m - d), len(p - m + d)) - 0.0145f, OXYC, 0.0025f);
                float x = (float)std::fmod(t * 1.6 + i * 0.37, 1.0);
                if (u >= 1 && lit > 0) for (int k = 0; k < 4; k++) fill(c, sdSeg(p, e + rot(V2{0.02f, 0}, k * 1.571f + i), e + rot(V2{0.02f + 0.022f * x, 0}, k * 1.571f + i)) - 0.0035f, WHT, 1 - x);
            }
        }
        float a1 = SP(rl::CHEM + 0.8, 0.5, t), a2 = SP(rl::OXY + 0.3, 0.5, t), a3 = SP(rl::LIT, 0.5, t);
        if (a1 > 0 && a3 <= 0) { fill(c, sdSeg(p, {-0.34f, 0.12f}, bo + V2{-0.07f, 0.06f}) - 0.003f, WHT, a1); }
        tag(c, p, rl::T_RAS, {-0.34f, 0.14f}, a1, CHEMC, WHT);
        tag(c, p, rl::T_OXY, {0.38f, 0.14f}, a2, OXYC, INK);
        tag(c, p, rl::T_LIGHT, {0.34f, -0.24f}, a3 * 1.25f, LUME, INK);
        break; }
    case 4: {  // hot bulb, cool firefly
        bool L = p.x < 0; float hot = E(rl::BULB, rl::BULB + 0.8, t);
        c = L ? vgrad(p, hx(0x5a2a2a), hx(0xb8553a), 0.8f, -0.5f) : vgrad(p, hx(0x12305e), hx(0x2f7f8c), 0.8f, -0.5f);
        bulb(c, p, {-0.3f, 0.2f}, 1.25f, t, 0.35f + 0.65f * hot);
        thermo(c, p, {-0.1f, -0.1f}, 0.36f, 0.25f + 0.7f * hot, RED);
        Face f; f.happy = true;
        jugnu(c, p, {0.33f, 0.18f + 0.012f * (float)std::sin(t * 2.5)}, 1.15f, t, 0.75f + 0.25f * (float)std::sin(t * 3), f);
        thermo(c, p, {0.1f, -0.1f}, 0.36f, 0.22f, hx(0x3f9be0));
        for (int i = 0; i < 3; i++) { V2 o{0.47f - 0.05f * i, -0.18f - 0.06f * (i % 2)}; for (int k = 0; k < 3; k++) fill(c, sdSeg(p, o + rot(V2{0.022f, 0}, k * 1.047f + (float)t * 0.4f), o - rot(V2{0.022f, 0}, k * 1.047f + (float)t * 0.4f)) - 0.003f, hx(0xcfeeff), 0.8f); }
        fill(c, std::fabs(p.x) - 0.006f, INK);
        tag(c, p, rl::T_HOT, {-0.3f, -0.24f}, SP(rl::BULB + 0.5, 0.5, t) * 1.2f, RED, WHT);
        tag(c, p, rl::T_COLD, {0.3f, -0.24f}, SP(rl::COOL + 0.1, 0.5, t) * 1.2f, hx(0x8fe0ff), INK);
        break; }
    case 5: {  // but why do they blink?
        village(c, p, t, 0);
        swarm(c, p, t * 1.4, -0.1f, 0.5f, 34, 1, 71);
        for (int i = 0; i < 3; i++) { Face f; f.happy = i == 1; jugnu(c, p, {-0.08f + 0.22f * i, 0.36f - 0.12f * (i % 2) + 0.015f * (float)std::sin(t * 2 + i)}, 0.5f, t + i, blinkGlow(t * 1.6, 0.33f * i), f, i == 1); }
        Face n; n.look = {-0.8f, -0.3f}; nani(c, p, {0.27f, -0.48f}, 1.02f, t, {0.09f, 0.18f}, {-0.13f, 0.22f}, n);
        Face k; k.look = {0.6f, 0.7f}; k.open = talk(t, V[5], V[5] + D[5]);
        kid(c, p, {-0.2f, -0.49f}, 1.25f, t, CHIKU, {0.13f, 0.35f + 0.02f * (float)std::sin(t * 7)}, {-0.09f, 0.11f}, k);
        text(c, p, rl::QM, {-0.36f, 0.16f}, SP(rl::BLINK, 0.5, t) * 1.7f, YEL);
        break; }
    case 6: {  // flashes are words
        c = vgrad(p, hx(0x0f1c46), hx(0x2a4a7a), 0.8f, -0.4f);
        stars(c, p, {0, 0}, 0.7f, 0, (float)t);
        swarm(c, p, t, 0.1f, 0.5f, 9, 0.7f, 91);
        for (int r = 0; r < 2; r++) {  // big grass
            float w = 0.07f, x = p.x + 3 + r * 0.03f; int i = (int)(x / w); float gx = std::fmod(x, w) - w * 0.5f, hh = 0.16f + 0.14f * h2(i, r), sw = 0.02f * (float)std::sin(t * 1.4 + i);
            V2 bl[3] = {{-0.03f, -0.5f}, {0.03f, -0.5f}, {sw, -0.5f + hh - r * 0.05f}}; ink(c, sdPoly(bl, 3, V2{gx, p.y}), r ? hx(0x2f7a4a) : hx(0x1f5a44), 0.0025f);
        }
        fill(c, p.y + 0.47f, hx(0x1f5a44));
        float app = 0.03f * E(rl::WHERE, SC[7], t);
        double ta = t - rl::HERE, tb = t - rl::WHERE;
        auto pulse = [](double x) { return x < 0 ? 0.12f : 0.12f + 0.88f * std::pow(std::fabs((float)std::sin(x * 5.2)), 0.6f); };
        float ga = t < rl::HERE ? pulse(std::max(0.0, t - rl::MSG)) * (t < rl::WHERE ? 1 : 0.4f) : pulse(ta), gb = pulse(tb);
        for (int k = 0; k < 3; k++) {  // light rings travelling between them
            float u = (float)std::fmod(t * 0.8 + k / 3.0, 1.0);
            if (t > rl::MSG) { V2 q = p - V2{-0.28f, -0.1f}; if (q.x > 0) fill(c, std::max(std::fabs(len(q) - 0.1f - 0.3f * u) - 0.004f, std::fabs(q.y) - q.x * 0.6f), LUME, 0.7f * (1 - u)); }
            if (t > rl::WHERE) { V2 q = p - V2{0.28f, -0.1f}; if (q.x < 0) fill(c, std::max(std::fabs(len(q) - 0.1f - 0.3f * u) - 0.004f, std::fabs(q.y) + q.x * 0.6f), hx(0xffc0d8), 0.7f * (1 - u)); }
        }
        Face a; a.look = {0.9f, 0}; a.open = talk(t, rl::HERE, rl::WHERE); Face b; b.look = {-0.9f, 0}; b.happy = t > rl::WHERE + 0.7;
        jugnu(c, p, {-0.28f + app, 0.02f + 0.015f * (float)std::sin(t * 2.3)}, 1.05f, t, ga, a);
        jugnu(c, p, {0.28f - app, 0.02f + 0.015f * (float)std::sin(t * 2.3 + 2)}, 1.05f, t, gb, b, true);
        say(c, p, rl::T_HERE, {-0.24f, 0.36f}, {-0.27f, 0.2f}, SP(rl::HERE, 0.5, t));
        say(c, p, rl::T_WHERE, {0.26f, 0.45f}, {0.28f, 0.25f}, SP(rl::WHERE, 0.5, t));
        break; }
    case 7: {  // Chiku blinks his torch, a firefly answers
        village(c, p, t, 0);
        swarm(c, p, t, -0.1f, 0.5f, 30, 1, 11);
        sunburst(c, p, {0.12f, 0.12f}, (float)t * 0.25f, 0.28f * E(rl::COME + 0.8, rl::COME + 1.6, t), 0.9f, LUME);
        float in = E(rl::COME - 0.3, rl::COME + 1.0, t); V2 a{0.62f, 0.5f}, e{0.1f, 0.08f};
        V2 jo = a + (e - a) * in + V2{0.02f * (float)std::sin(t * 2.1), 0.03f * (float)std::sin(t * 3.1) + 0.12f * std::sin(in * (float)PI)};
        bool on = t < rl::COME + 0.3 ? std::sin((t - V[7]) * 9) > 0 : false;
        Face n; n.happy = true; nani(c, p, {0.35f, -0.48f}, 0.96f, t, {0.09f, 0.2f}, {-0.1f, 0.22f}, n);
        Face k; k.look = {0.7f, 0.6f}; k.open = t > rl::COME && t < rl::COME + 1.0; k.happy = t >= rl::COME + 1.0;
        V2 kb{-0.23f, -0.49f}; float ks = 1.22f; V2 hd{0.13f, 0.27f};
        V2 rh = hd * (1 - E(rl::COME + 0.6, rl::COME + 1, t)) + V2{0.14f, 0.32f} * E(rl::COME + 0.6, rl::COME + 1, t);
        if (t < rl::COME + 0.8) torch(c, p, kb + hd * ks + V2{0.03f, 0.02f}, 0.62f, 1.1f, on ? 1.f : 0.f);
        kid(c, p, kb, ks, t, CHIKU, rh, {-0.09f, 0.12f}, k);
        Face f; f.happy = in >= 1; jugnu(c, p, jo, 0.75f, t, in < 1 ? (std::sin((t - V[7]) * 9 + 3) > 0 ? 1.f : 0.15f) : 0.75f + 0.25f * (float)std::sin(t * 6), f);
        for (int i = 0; i < 3; i++) { float u = (float)std::fmod((t - rl::COME - 1) * 0.5 + i / 3.0, 1.0); if (t > rl::COME + 1) heart(c, p, jo + V2{0.05f * (float)std::sin(i * 3 + u * 4), 0.15f + 0.2f * u}, 0.022f, RED, 1 - u); }
        break; }
    }
}
static V3 pixel(const St& s, float x, float y) {
    V2 P{x, y}; float z = 1 + 0.07f * s.push; V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c; drawScene(c, p, s); finishLook(c, P, s.t);
    drawUI(c, P, s.t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out45/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
