// Horror-story toolkit (kid-safe, spooky not gory) on top of flat.hpp: moonlit night, fog, lamp light, glowing eyes,
// one figure rig for children and grown-ups (front or back view), haunted house, bare tree, and a dark caption look.
#pragma once
#include "flat.hpp"
static const V3 SKIN = hx(0xd99e76), HAIR = hx(0x231918), SILV = hx(0xdcdde6), WOOD = hx(0x7a4d31), WOODD = hx(0x4d2f20), BONE = hx(0xf0e6cf),
                BLOODR = hx(0xb8323a), GHOST = hx(0x8ff0d0), LAMP = hx(0xffb54a), GOLD = hx(0xe0b04a), PAPER = hx(0xe9d9b0), STONE = hx(0x7f869c), IRONC = hx(0x5d6478);
static inline float blinkAt(double t, double off = 0) { double k = std::fmod(t + off, 3.3); return k < 0.14 ? (float)std::sin(PI * k / 0.14) : 0.f; }
static inline bool talk(double t, double a, double b) { return t > a && t < b && std::sin(t * 17) + 0.5 * std::sin(t * 29) > 0; }
static inline float flick(double t) { return 1 + 0.05f * (float)std::sin(t * 11) + 0.04f * (float)std::sin(t * 23.7 + 1); }
static inline float trap(V2 q, float y0, float w0, float y1, float w1) { V2 v[4] = {{-w0, y0}, {w0, y0}, {w1, y1}, {-w1, y1}}; return sdPoly(v, 4, q) - 0.012f; }
static inline void glow(V3& c, V2 p, V2 o, float r, V3 col, float a) { float d = len(p - o) / r; if (d < 1) { float k = (1 - d) * (1 - d) * a; c = V3{std::min(1.f, c.x + col.x * k), std::min(1.f, c.y + col.y * k), std::min(1.f, c.z + col.z * k)}; } }
// darken everything except a pool of warm light round `o`
static inline void light(V3& c, V2 p, V2 o, float r, V3 amb, V3 col = V3{1.08f, 0.98f, 0.82f}) { float k = 1 - sstep(r * 0.25f, r, len(p - o)); c = c * mix(amb, col, k); }

// ---------------------------------------------------------------- figures (feet at 0,0; child ~0.43 tall, adult ~0.6)
struct Look { V3 top = BLUE, bot = hx(0x3a3f55), hair = HAIR; int hs = 0; bool adult = false, skirt = false, back = false, mous = false, glass = false, bindi = false; V3 trim = YEL; float ghost = 0; };
enum { SHORT, PLAITS, BUN, BALD, CAP, TOPI };
static void arm(V3& c, V2 q, float s, V2 sh, V2 hand, float L, float side, float w, V3 sleeve) {
    V2 d = hand - sh; float D0 = std::max(1e-4f, len(d)), D = std::min(D0, 2 * L - 0.001f); V2 n = d * (1 / D0);
    hand = sh + n * D;
    float b = side * clampf(-d.y / 0.04f, -1, 1);
    V2 el = sh + n * (D * 0.5f) + V2{-n.y, n.x} * (b * std::sqrt(std::max(0.f, L * L - D * D * 0.25f)));
    ink(c, (len(q - hand) - w * 1.05f) * s, SKIN, 0.003f);
    ink(c, (std::min(sdSeg(q, sh, el), sdSeg(q, el, el + (hand - el) * 0.84f)) - w) * s, sleeve, 0.003f);
}
// hand positions rh / lh are in figure units; the right hand is on the viewer's right
static void figure(V3& c0, V2 p, V2 b, float s, double t, const Look& L, V2 rh, V2 lh, Face f, float walk = 0) {
    V2 q = (p - b) * (1.f / s);
    if (std::fabs(q.x) > 0.36f || q.y < -0.05f || q.y > 0.68f) return;
    V3 c = c0;
    bool A = L.adult; float hip = A ? 0.18f : 0.12f, shy = A ? 0.4f : 0.232f, hy = A ? 0.5f : 0.335f, R = 0.085f, sx = A ? 0.064f : 0.045f, al = A ? 0.105f : 0.075f, aw = A ? 0.02f : 0.016f;
    fill(c, (len(V2{q.x, q.y * 3.f}) - 0.11f) * s * 0.4f, V3{0, 0, 0}, 0.3f);
    float st = walk > 0 ? (float)std::sin(t * 7) * 0.022f * walk : 0;
    q.y -= walk > 0 ? std::fabs((float)std::sin(t * 7)) * 0.008f * walk : 0;
    if (!L.skirt) for (int k = -1; k <= 1; k += 2) {
        float up = std::max(0.f, k * st);
        ink(c, (sdSeg(q, {k * 0.034f, hip}, {k * 0.036f, 0.027f + up}) - (A ? 0.022f : 0.018f)) * s, L.bot, 0.003f);
        ink(c, rbox(q, {k * 0.041f, 0.009f + up}, {0.029f, 0.013f}, 0.012f) * s, hx(0x3b2a28), 0.003f);
    }
    V2 h{0.004f * (float)std::sin(t * 1.7), hy + 0.003f * (float)std::sin(t * 1.9)};
    if (L.hs == PLAITS) for (int k = -1; k <= 1; k += 2) {
        V2 a = h + V2{k * 0.082f, -0.03f}, e = h + V2{k * 0.115f, -0.135f};
        ink(c, (sdSeg(q, a, e) - 0.019f) * s, L.hair, 0.003f); ink(c, (len(q - e) - 0.021f) * s, L.trim, 0.003f);
    }
    if (L.hs == PLAITS || L.hs == SHORT) ink(c, (len(q - h - V2{0, 0.008f}) - (L.hs == PLAITS ? 0.096f : 0.092f)) * s, L.hair, 0.003f);
    if (L.hs == BUN) { ink(c, (len(q - h - V2{0, 0.1f}) - 0.034f) * s, L.hair, 0.003f); ink(c, (len(q - h - V2{0, 0.006f}) - 0.094f) * s, L.hair, 0.003f); }
    float body = L.skirt ? trap(q, 0.012f, A ? 0.105f : 0.09f, shy, A ? 0.052f : 0.04f) : trap(q, A ? 0.15f : 0.1f, A ? 0.076f : 0.064f, shy, A ? 0.056f : 0.04f);
    arm(c, q, s, {-sx, shy - 0.012f}, lh, al, -1.f, aw, L.top);
    ink(c, body * s, L.top, 0.003f);
    if (L.skirt) { fill(c, std::max(body, std::fabs(q.y - 0.03f) - 0.01f) * s, L.trim); if (A) fill(c, std::max(body, std::fabs(q.x * 0.8f + q.y - 0.29f) - 0.012f) * s, L.trim); }
    else if (!L.back) fill(c, std::max(body, std::fabs(q.x) - 0.0022f) * s, INK);
    if (L.hs == BALD || L.hs == CAP || L.hs == TOPI) for (int k = -1; k <= 1; k += 2) ink(c, (len(q - h - V2{k * 0.082f, 0.006f}) - 0.024f) * s, L.hair, 0.003f);
    if (L.back) {
        ink(c, (len(q - h) - R - 0.004f) * s, L.hs == BALD ? SKIN : L.hair, 0.003f);
        if (L.hs == PLAITS) fill(c, std::max(std::fabs(q.x - h.x) - 0.002f, len(q - h) - R) * s, hx(0x4a3835));
    } else {
        ink(c, (len(q - h) - R + 0.001f) * s, SKIN, 0.0025f);
        if (L.hs == PLAITS || L.hs == BUN) fill(c, std::max(len(q - h) - R - 0.001f, h.y + 0.06f - 0.7f * std::fabs(q.x - h.x) - q.y) * s, L.hair);
        if (L.hs == SHORT) fill(c, std::max(len(q - h) - R - 0.001f, h.y + 0.043f + 0.012f * std::sin((q.x - h.x) * 90) - q.y) * s, L.hair);
        f.sep = 0.035f; f.er = A ? 0.0165f : 0.019f; f.ey = 0.f; f.my = -0.038f; f.mw = 0.019f; if (f.blink == 0) f.blink = blinkAt(t, s * 3 + b.x * 5);
        face(c, q - h - V2{0, -0.01f}, s, f);
        if (L.bindi) fill(c, (len(q - h - V2{0, 0.032f}) - 0.0055f) * s, RED);
        if (L.glass) for (int k = -1; k <= 1; k += 2) fill(c, (std::fabs(len(q - h - V2{k * 0.035f, -0.01f}) - 0.026f) - 0.0028f) * s, INK);
        if (L.mous) for (int k = -1; k <= 1; k += 2) ink(c, (sdSeg(q, h + V2{k * 0.007f, -0.036f}, h + V2{k * 0.036f, -0.042f}) - 0.0085f) * s, L.hair, 0.002f);
    }
    if (L.hs == CAP) { ink(c, std::max(len(V2{q.x - h.x, (q.y - h.y - 0.04f) * 1.25f}) - 0.092f, h.y + 0.04f - q.y) * s, L.bot, 0.003f); ink(c, rbox(q, h + V2{0, 0.04f}, {0.1f, 0.011f}, 0.01f) * s, hx(0x23263a), 0.003f); fill(c, (len(q - h - V2{0, 0.075f}) - 0.012f) * s, GOLD); }
    if (L.hs == TOPI) ink(c, std::max(rbox(q, h + V2{0, 0.07f}, {0.084f, 0.034f}, 0.02f), h.y + 0.038f - q.y) * s, BONE, 0.003f);
    arm(c, q, s, {sx, shy - 0.012f}, rh, al, 1.f, aw, L.top);
    c0 = L.ghost > 0 ? mix(c, c0, L.ghost) : c;
}
static const Look MEERA{hx(0xe0568a), hx(0xf3e8d0), HAIR, PLAITS, false, false, false, false, false, true};
static const Look CHHOTU{hx(0xf0a030), hx(0x3d5a8a)}, RAJU{hx(0x3fa66a), hx(0x4a4e6c)}, AARAV{hx(0xd9473c), hx(0x3d4a6a)};
static const Look RIYA{hx(0x8a6ae0), hx(0xf3e8d0), HAIR, PLAITS, false, true, false, false, false, true};
static const Look DADI{hx(0xe9e6ee), hx(0xe9e6ee), SILV, BUN, true, true, false, false, true, false, hx(0x7a86b8)};
static const Look UNCLE{hx(0xe6dcc0), hx(0xe6dcc0), SILV, TOPI, true, false, false, true, false};
static const Look KHAKI{hx(0xb59a62), hx(0x8a7448), HAIR, CAP, true, false, false, true, false};

// ---------------------------------------------------------------- night world
static void nightSky(V3& c, V2 p, double t, V2 mo, float mr, V3 top = hx(0x0b1030), V3 bot = hx(0x3f4a7c)) {
    c = vgrad(p, top, bot, 0.9f, -0.3f);
    stars(c, p, {0, 0}, 0.75f * sstep(-0.1f, 0.3f, p.y), 0, (float)t);
    if (mr > 0) {
        glow(c, p, mo, mr * 4.5f, hx(0x8fa0e0), 0.55f);
        ink(c, len(p - mo) - mr, hx(0xf3ecc8), 0.002f);
        static const float CR[4][3] = {{-0.35f, 0.3f, 0.2f}, {0.3f, 0.1f, 0.26f}, {-0.1f, -0.45f, 0.17f}, {0.35f, 0.6f, 0.12f}};
        for (auto& k : CR) fill(c, len(p - mo - V2{k[0], k[1]} * mr) - k[2] * mr, hx(0xd8cfa6));
    }
    for (int k = 0; k < 3; k++) {
        float w = 0.07f + 0.02f * k, x = -0.9f + (float)std::fmod(t * (0.018 + 0.006 * k) + 0.55 * k + 0.3, 1.8);
        fill(c, sdCloud(p, {x, 0.36f + 0.11f * k}, w), hx(0x232a54), 0.75f);
    }
}
static void fog(V3& c, V2 p, double t, float y0, float a, V3 col = hx(0x9fb0d8)) {
    float k = sstep(y0 + 0.16f, y0 - 0.12f, p.y); if (k <= 0) return;
    float n = fbm(V2{p.x * 2.2f + (float)t * 0.12f, p.y * 6.f + (float)t * 0.03f}, 3);
    c = mix(c, col, clampf(k * sstep(0.25f, 0.75f, n) * a, 0, 1));
}
static void bareTree(V3& c, V2 p, V2 b, float s, double t, V3 col = hx(0x12142c)) {
    V2 q = (p - b) * (1 / s); if (std::fabs(q.x) > 0.5f || q.y < -0.05f || q.y > 0.95f) return;
    q.x += 0.01f * (float)std::sin(t * 0.9) * q.y;
    static const float B[13][5] = {{0, 0, 0.02f, 0.4f, 0.034f}, {0.02f, 0.38f, -0.16f, 0.62f, 0.018f}, {0.02f, 0.4f, 0.14f, 0.66f, 0.018f}, {-0.16f, 0.62f, -0.34f, 0.7f, 0.009f}, {-0.16f, 0.62f, -0.14f, 0.84f, 0.009f},
        {0.14f, 0.66f, 0.32f, 0.74f, 0.009f}, {0.14f, 0.66f, 0.1f, 0.88f, 0.009f}, {0.01f, 0.28f, 0.2f, 0.42f, 0.012f}, {0.2f, 0.42f, 0.34f, 0.44f, 0.006f}, {0.2f, 0.42f, 0.26f, 0.55f, 0.006f}, {-0.26f, 0.665f, -0.3f, 0.8f, 0.005f}, {0.24f, 0.705f, 0.26f, 0.84f, 0.005f}, {0, 0.2f, -0.17f, 0.36f, 0.01f}};
    float d = 9; for (auto& k : B) { V2 a{k[0], k[1]}, e{k[2], k[3]}, ba = e - a; float h = clampf(dot(q - a, ba) / dot(ba, ba), 0, 1); d = std::min(d, len(q - a - ba * h) - k[4] * (1.25f - 0.6f * h)); }
    fill(c, d * s, col);
}
static void eyes(V3& c, V2 p, V2 o, float s, double t, V3 col, float a = 1) {
    if (a <= 0 || len(p - o) > 0.2f * s) return;
    float bl = std::max(0.12f, 1 - blinkAt(t, o.x * 7));
    for (int k = -1; k <= 1; k += 2) { V2 e = o + V2{k * 0.03f * s, 0}; glow(c, p, e, 0.06f * s, col, 0.5f * a); V2 q = rot(p - e, -k * 0.3f); fill(c, len(V2{q.x, q.y * 1.7f / bl}) - 0.017f * s, col, a); fill(c, len(V2{q.x * 2.4f, q.y / bl}) - 0.009f * s, INK, a); }
}
static void bats(V3& c, V2 p, double t, double t0, int n = 5) {
    for (int k = 0; k < n; k++) {
        float u = (float)(t - t0) * 0.35f - 0.08f * k; if (u < 0 || u > 1.5f) continue;
        V2 o{-0.62f + u * 1.1f, 0.2f + 0.09f * k * ((k & 1) ? 1.f : 0.5f) + 0.16f * u + 0.03f * (float)std::sin(t * 5 + k)}; V2 q = p - o; if (len(q) > 0.07f) continue;
        float w = 0.5f * (float)std::sin(t * 18 + k * 2), ax = std::fabs(q.x);
        float d = std::min(len(V2{q.x * 1.4f, q.y}) - 0.011f, std::max(std::fabs(q.y - w * ax - 0.004f) - 0.011f * (1 - ax / 0.05f), ax - 0.05f));
        fill(c, d, hx(0x0b0c1e));
    }
}
static void lantern(V3& c, V2 p, V2 o, float s, double t) {  // o = hand
    V2 q = (p - o) * (1 / s); if (len(q) > 0.22f) return;
    fill(c, (std::fabs(len(q - V2{0, -0.03f}) - 0.026f) - 0.003f) * s, INK);
    glow(c, p, o + V2{0, -0.08f} * s, 0.2f * s, LAMP, 0.5f * flick(t));
    ink(c, rbox(q, {0, -0.083f}, {0.023f, 0.032f}, 0.012f) * s, hx(0xffe0a0), 0.003f);
    fill(c, sdDrop(q, {0.002f * (float)std::sin(t * 13), -0.092f}, 0.0105f) * s, hx(0xff8a1f));
    ink(c, rbox(q, {0, -0.05f}, {0.026f, 0.007f}, 0.003f) * s, IRONC, 0.003f); ink(c, rbox(q, {0, -0.118f}, {0.028f, 0.009f}, 0.003f) * s, IRONC, 0.003f);
}
static void diya(V3& c, V2 p, V2 o, float s, double t) {
    V2 q = (p - o) * (1 / s); if (len(q) > 0.25f) return;
    glow(c, p, o + V2{0, 0.03f} * s, 0.2f * s, LAMP, 0.5f * flick(t));
    ink(c, std::max(len(V2{q.x, q.y * 1.5f}) - 0.034f, q.y) * s, hx(0xb5653a), 0.003f);
    fill(c, sdDrop(q, {0.002f * (float)std::sin(t * 12), 0.016f}, 0.011f) * s, hx(0xffc23c));
}
// crooked old house, door in the middle at the bottom; door 0 shut .. 1 open; win = window glow
static void house(V3& c, V2 p, V2 o, float s, double t, float door, float win, V3 wall = hx(0x3a3a5e)) {
    V2 q = (p - o) * (1 / s); if (std::fabs(q.x) > 0.5f || q.y < -0.02f || q.y > 0.95f) return;
    q.x += 0.03f * q.y;
    V3 roof = hx(0x23203c);
    ink(c, rbox(q, {0.2f, 0.62f}, {0.035f, 0.1f}, 0.004f) * s, hx(0x2c2a48), 0.003f);
    ink(c, rbox(q, {0, 0.22f}, {0.3f, 0.22f}, 0.004f) * s, wall, 0.004f);
    for (int k = 0; k < 6; k++) fill(c, std::max(std::fabs(q.y - 0.07f * k - 0.03f) - 0.0014f, std::fabs(q.x) - 0.3f) * s, INK, 0.35f);
    V2 r[4] = {{-0.37f, 0.42f}, {0.37f, 0.42f}, {0.2f, 0.58f}, {-0.2f, 0.58f}}; ink(c, sdPoly(r, 4, q) * s, roof, 0.004f);
    ink(c, rbox(q, {0, 0.6f}, {0.12f, 0.1f}, 0.003f) * s, wall, 0.004f);
    V2 r2[3] = {{-0.18f, 0.68f}, {0.18f, 0.68f}, {0.02f, 0.9f}}; ink(c, sdPoly(r2, 3, q) * s, roof, 0.004f);
    V3 wc = mix(hx(0x14152c), hx(0xffc65a), clampf(win * flick(t), 0, 1));
    V2 ws[3] = {{-0.19f, 0.25f}, {0.19f, 0.25f}, {0.0f, 0.6f}};
    for (auto& w : ws) {
        float d = rbox(q, w, {0.052f, 0.065f}, 0.003f); ink(c, (d - 0.007f) * s, WOODD, 0.003f); fill(c, d * s, wc);
        fill(c, std::max(d, std::min(std::fabs(q.x - w.x), std::fabs(q.y - w.y)) - 0.004f) * s, WOODD);
        if (win > 0) glow(c, p, o + w * s, 0.16f * s, LAMP, 0.35f * win);
    }
    float dd = rbox(q, {0, 0.115f}, {0.065f, 0.115f}, 0.004f); ink(c, (dd - 0.01f) * s, WOODD, 0.003f);
    fill(c, dd * s, hx(0x05060f));
    if (door > 0) glow(c, p, o + V2{0, 0.1f} * s, 0.2f * s, GHOST, 0.3f * door);
    float w = 0.13f * (1 - 0.86f * door);   // the leaf swings on its left hinge
    float dl = std::max(dd, q.x - (-0.065f + w)); ink(c, dl * s, WOOD, 0.002f);
    for (int k = 1; k < 3; k++) fill(c, std::max(dl, std::fabs(q.x + 0.065f - w * k / 3) - 0.0015f) * s, WOODD);
    fill(c, (len(V2{(q.x + 0.065f - w * 0.85f) / std::max(0.2f, 1 - door), q.y - 0.11f}) - 0.008f) * s, GOLD);
    ink(c, rbox(q, {0, -0.004f}, {0.1f, 0.012f}, 0.003f) * s, STONE, 0.003f);
}
static void web(V3& c, V2 p, V2 o, V2 dir, float r) {  // cobweb in a corner
    V2 q{(p.x - o.x) * dir.x, (p.y - o.y) * dir.y}; float d = len(q); if (q.x < 0 || q.y < 0 || d > r) return;
    float a = std::atan2(q.y, q.x) / ((float)PI / 2) * 4, k = std::fabs(a - std::round(a)) * d * 0.39f, sag = 1 - 0.09f * std::sin((a - std::floor(a)) * (float)PI);
    fill(c, k - 0.001f, WHT, 0.4f); float rr = std::fmod(d / sag, r / 4.5f); fill(c, std::fabs(rr - r / 9) - 0.001f, WHT, 0.35f);
}
static void room(V3& c, V2 p, V3 wall, V3 floorc) {  // wall with stripes, skirting, plank floor
    c = vgrad(p, wall * 0.7f, wall, 0.9f, -0.3f);
    fill(c, std::fabs(std::fmod(p.x + 2.f, 0.12f) - 0.06f) - 0.018f, wall * 1.15f, 0.5f);
    ink(c, p.y + 0.385f, wall * 0.6f, 0.003f); ink(c, p.y + 0.42f, floorc, 0.003f);
    if (p.y < -0.42f) { float z = 1 / (0.14f + (-0.42f - p.y)); fill(c, std::fabs(std::fmod(p.x * z + 40.f, 1.f) - 0.5f) / z - 0.0016f, floorc * 0.6f); }
}
static void bubble(V3& c, V2 p, V2 o, V2 tip, int id, float a, V3 bg = BONE, V3 fg = INK) {
    if (a <= 0.01f) return;
    V2 h{tw(id) * 0.5f + 0.035f, 0.05f}, d = tip - o, n{-d.y, d.x}; n = n * (0.02f / len(d));
    V2 tri[3] = {o + d * 0.2f + n, o + d * 0.2f - n, o + d * (0.2f + 0.8f * a)};
    ink(c, std::min(rbox(p, o, h * a, 0.045f * a), sdPoly(tri, 3, p)), bg, 0.0035f); text(c, p, id, o, a, fg);
}
// round clock / pocket watch: hands in turns (0..1); cracked glass if crack
static void dial(V3& c, V2 p, V2 o, float r, float hr, float mn, V3 rim, V3 fc, bool crack = false) {
    V2 q = (p - o) * (1 / r); if (len(q) > 1.25f) return;
    ink(c, (len(q) - 1) * r, rim, 0.004f); ink(c, (len(q) - 0.84f) * r, fc, 0.003f);
    for (int k = 0; k < 12; k++) { V2 e = rot(V2{0, 0.7f}, -k * 0.5236f); fill(c, (sdSeg(q, e, e * 0.88f) - (k % 3 ? 0.014f : 0.03f)) * r, INK); }
    fill(c, (sdSeg(q, {0, 0}, rot(V2{0, 0.42f}, -hr * 6.2832f)) - 0.04f) * r, INK); fill(c, (sdSeg(q, {0, 0}, rot(V2{0, 0.62f}, -mn * 6.2832f)) - 0.026f) * r, INK);
    fill(c, (len(q) - 0.065f) * r, BLOODR);
    if (crack) fill(c, (std::min({sdSeg(q, {0.75f, 0.35f}, {0.3f, 0.2f}), sdSeg(q, {0.3f, 0.2f}, {0.12f, -0.25f}), sdSeg(q, {0.3f, 0.2f}, {0.25f, 0.6f})}) - 0.01f) * r, hx(0x5a6070), 0.8f);
}

// ---------------------------------------------------------------- UI: same place and font as the other reels, midnight colours
struct Cam { V2 a, b; float za, zb; };
static V3 UIA = BLOODR, UIT = hx(0xff6a5a);  // accent and title colour (suspense.hpp makes them teal)
template <int NC>
static void drawH(V3& c, V2 P, double t, int title, const CapE (&caps)[NC], const Cam&) {
    float s = 0.85f + 0.15f * SP(0.1, 0.7, t); V2 h{(tw(title) * 0.5f + 0.045f) * s, 0.04f * s};
    ink(c, rbox(P, {0, 0.79f}, h, 0.012f), hx(0x14152c), 0.003f); fill(c, std::fabs(rbox(P, {0, 0.79f}, h, 0.012f) + 0.007f) - 0.0012f, UIA); text(c, P, title, {0, 0.79f}, s, UIT);
    int ci = 0; for (int i = 0; i < NC; i++) if (t >= caps[i].t) ci = i;
    float k = 0.88f + 0.12f * (ci ? SP(caps[ci].t, 0.6, t) : 1.f); int id = caps[ci].id; V2 o{0, -0.56f}, b{(tw(id) * 0.5f + 0.04f) * k, 0.048f * k};
    fill(c, rbox(P, o + V2{0.006f, -0.009f}, b, 0.014f) - 0.004f, V3{0, 0, 0}, 0.5f);
    ink(c, rbox(P, o, b, 0.014f), hx(0x17182f), 0.0035f); fill(c, std::fabs(rbox(P, o, b, 0.014f) + 0.004f) - 0.0012f, hx(0x7a80b8));
    for (int j = -1; j <= 1; j += 2) ink(c, rbox(P, o + V2{j * (b.x - 0.035f), b.y}, {0.024f, 0.0065f}, 0.004f), UIA, 0.002f);
    text(c, P, id, o, k, BONE);
}
struct St { double t; int sc; float lt, u, push, black; };
template <int N> static St prepH(int f, const double (&SC)[N], double END) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, N); s.lt = (float)(s.t - SC[s.sc]);
    double e = s.sc + 1 < N ? SC[s.sc + 1] : END; s.u = (float)((s.t - SC[s.sc]) / (e - SC[s.sc]));
    s.push = s.sc ? 1 - E(SC[s.sc], SC[s.sc] + 0.5, s.t) : 0;
    s.black = s.sc ? 1 - S(SC[s.sc], SC[s.sc] + 0.3, s.t) : 0;  // short dip from dark on every cut
    return s;
}
template <class Draw, int NC>
static V3 pixelH(const St& s, float x, float y, Draw draw, int title, const CapE (&caps)[NC], float z = 1, V2 o = {0, 0}, float shake = 0) {
    V2 P{x, y}; z *= 1 + 0.05f * s.u;
    V2 j{shake * 0.012f * (float)std::sin(s.t * 71), shake * 0.012f * (float)std::sin(s.t * 57)};
    V3 c{0, 0, 0}; draw(c, (P - V2{0, -0.05f}) * (1 / z) + V2{0, -0.05f} + o * (1 - 1 / z) + j, s);
    c = c * (1 - 0.75f * s.black);
    c = c * (1 - 0.6f * sstep(0.45f, 1.2f, len(V2{P.x / 0.8f, P.y})));
    drawH(c, P, s.t, title, caps, Cam{});
    return c;
}
