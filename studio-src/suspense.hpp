// Suspense-story toolkit on top of horror.hpp: daylight, rain, phone chat, suitcase, shoes, dog, tall clock, key, letter; teal captions.
#pragma once
#include "horror.hpp"
static const V3 TEAL = hx(0x2fa8a0), MINT = hx(0x8ff0e0), BRASS = hx(0xd9a441), WARMW = hx(0x7a5a4c);
static const int uiTeal = (UIA = TEAL, UIT = hx(0x7fe8d8), 0);
static const Look KABIR{hx(0x2fa8a0), hx(0x3d4a6a)}, KABIR2{hx(0x2fa8a0), hx(0x3d4a6a), HAIR, SHORT, true};
static const Look DADAJI{hx(0xe6dcc0), hx(0xf0ead8), SILV, BALD, true, false, false, true, true};
static void daySky(V3& c, V2 p, double t, bool grey) {
    c = grey ? vgrad(p, hx(0x5d6c84), hx(0xa9b6c6), 0.9f, -0.3f) : vgrad(p, hx(0x5fb4ee), hx(0xdff1fb), 0.9f, -0.3f);
    if (!grey) sun(c, p, {0.34f, 0.56f}, 0.075f, t);
    for (int k = 0; k < 4; k++) fill(c, sdCloud(p, {-0.8f + (float)std::fmod(t * 0.03 + 0.45 * k + 0.2, 1.8), 0.4f + 0.1f * k}, 0.075f + 0.015f * (k & 1)), grey ? hx(0x4d5a70) : WHT, 0.9f);
}
static void rain(V3& c, V2 p, double t, float a) {
    V2 q{p.x + p.y * 0.12f, p.y + (float)t * 2.6f}; int ix = (int)std::floor(q.x / 0.05f); float oy = h2(ix, 7) * 0.4f; int iy = (int)std::floor((q.y + oy) / 0.24f);
    V2 l{q.x - (ix + 0.5f) * 0.05f, q.y + oy - (iy + 0.5f) * 0.24f}; if (h2(ix, iy) > 0.35f) fill(c, sdSeg(l, {0, -0.035f}, {0, 0.035f}) - 0.0016f, hx(0xd5e6f7), a);
}
static void rings(V3& c, V2 p, V2 o, double t, V3 col, float r0, bool both = true) {  // sound arcs, right side and (both) left
    for (int k = 0; k < 3; k++) { float r = r0 + 0.035f * k; V2 q{both ? std::fabs(p.x - o.x) : p.x - o.x, p.y - o.y}; float a = std::fabs(std::atan2(q.y, q.x)); fill(c, std::max(std::fabs(len(q) - r) - 0.004f, (a - 0.5f) * r), col, 0.4f + 0.6f * (float)(std::sin(t * 14 - k) > 0)); }
}
static void phoneBody(V3& c, V2 p, V2 o, V2 h, V3 scr = hx(0x14203a)) {
    ink(c, rbox(p, o, h, 0.05f), hx(0x15161f), 0.005f); float d = rbox(p, o, h - V2{0.018f, 0.018f}, 0.036f); V3 k = vgrad(p - o, scr * 1.6f, scr, h.y, -h.y); fill(c, d, k);
    fill(c, rbox(p, o + V2{0, h.y - 0.036f}, {0.05f, 0.009f}, 0.009f), hx(0x15161f));
}
static void msg(V3& c, V2 p, int id, V2 o, float a, bool mine) {
    if (a <= 0.01f) return; V2 h{(tw(id) * 0.5f + 0.03f) * a, 0.042f * a}; float sx = mine ? 1.f : -1.f; V2 tri[3] = {o + V2{sx * (h.x - 0.05f), -h.y + 0.01f}, o + V2{sx * (h.x - 0.012f), -h.y + 0.012f}, o + V2{sx * (h.x + 0.008f), -h.y - 0.02f}};
    ink(c, std::min(rbox(p, o, h, 0.03f * a), sdPoly(tri, 3, p)), mine ? hx(0x3aa868) : BONE, 0.003f); text(c, p, id, o, a, mine ? WHT : INK);
}
static void miniPhone(V3& c, V2 p, V2 o, float s, float ang, float g) { V2 q = rot(p - o, ang) * (1 / s); if (g > 0) glow(c, p, o, 0.22f * s, hx(0x8fd0ff), g); ink(c, rbox(q, {0, 0}, {0.022f, 0.038f}, 0.006f) * s, hx(0x15161f), 0.003f); fill(c, rbox(q, {0, 0}, {0.017f, 0.031f}, 0.003f) * s, mix(hx(0x2a3a55), hx(0xbfe8ff), clampf(g, 0, 1))); }
// red suitcase standing on o; lid 0 shut
static void suitcase(V3& c, V2 p, V2 o, float s, float ang = 0) {
    V2 q = rot(p - o, ang) * (1 / s); if (std::fabs(q.x) > 0.25f || q.y < -0.03f || q.y > 0.36f) return;
    fill(c, (std::fabs(rbox(q, {0, 0.235f}, {0.05f, 0.03f}, 0.015f)) - 0.008f) * s, hx(0x2a1a18));
    ink(c, rbox(q, {0, 0.115f}, {0.165f, 0.115f}, 0.022f) * s, hx(0xc23238), 0.004f); fill(c, std::max(rbox(q, {0, 0.115f}, {0.165f, 0.115f}, 0.022f), -(q.y - 0.06f) - 0.05f) * s, hx(0xa82830), 0.0f);
    for (int k = -1; k <= 1; k += 2) { ink(c, rbox(q, {k * 0.09f, 0.115f}, {0.013f, 0.115f}, 0.002f) * s, hx(0x5e3424), 0.003f); ink(c, rbox(q, {k * 0.09f, 0.165f}, {0.02f, 0.014f}, 0.003f) * s, BRASS, 0.003f); }
    fill(c, std::max(std::fabs(q.y - 0.165f) - 0.0022f, std::fabs(q.x) - 0.16f) * s, INK);
    for (int k = -1; k <= 1; k += 2) for (int j = 0; j < 2; j++) fill(c, (len(V2{q.x - k * 0.148f, q.y - 0.02f - 0.19f * j}) - 0.012f) * s, BRASS);
}
static void hat(V3& c, V2 p, V2 o, float s, V3 col) { V2 q = (p - o) * (1 / s); ink(c, rbox(q, {0, 0.045f}, {0.066f, 0.045f}, 0.025f) * s, col, 0.003f); fill(c, rbox(q, {0, 0.014f}, {0.066f, 0.011f}, 0.002f) * s, INK); ink(c, rbox(q, {0, 0}, {0.118f, 0.011f}, 0.01f) * s, col, 0.003f); }
static void shoe(V3& c, V2 p, V2 o, float s, V3 col, float ang = 0) {  // side view, toe to the right, sole on o
    V2 q = rot(p - o, ang) * (1 / s); if (len(q) > 0.22f) return;
    float u = std::min(rbox(q, {-0.045f, 0.055f}, {0.042f, 0.05f}, 0.018f), rbox(q, {0.02f, 0.032f}, {0.085f, 0.028f}, 0.027f));
    ink(c, u * s, col, 0.0035f); fill(c, (len(V2{q.x + 0.045f, (q.y - 0.1f) * 2.4f}) - 0.032f) * s, col * 0.45f); ink(c, rbox(q, {0.008f, 0.004f}, {0.1f, 0.0085f}, 0.006f) * s, hx(0x2a2026), 0.003f);
    for (int k = 0; k < 3; k++) fill(c, sdSeg(q, {-0.004f + 0.016f * k, 0.072f - 0.01f * k}, {0.01f + 0.016f * k, 0.056f - 0.008f * k}) * s - 0.0025f * s, WHT);
}
static void chappal(V3& c, V2 p, V2 o, float s, V3 col) { V2 q = (p - o) * (1 / s); ink(c, rbox(q, {0, 0.008f}, {0.1f, 0.012f}, 0.01f) * s, hx(0x8a5a3a), 0.003f); ink(c, std::max(std::fabs(len(V2{q.x - 0.03f, q.y - 0.012f}) - 0.045f) - 0.009f, 0.016f - q.y) * s, col, 0.003f); }
static void paw(V3& c, V2 p, V2 o, float s, float ang, V3 col, float a) { V2 q = rot(p - o, ang) * (1 / s); if (len(q) > 0.06f) return; float d = len(V2{q.x, q.y * 1.2f}) - 0.019f; for (int k = 0; k < 4; k++) d = std::min(d, len(q - V2{-0.025f + 0.0167f * k, 0.024f + ((k == 1 || k == 2) ? 0.012f : 0.f)}) - 0.0085f); fill(c, d * s, col, a); }
static const V3 DOGC = hx(0xc98a4e), DOGL = hx(0xf0dcb8);
static void dogHead(V3& c, V2 p, V2 o, float s, double t, V3 col, bool sleep, V2 look = {0, 0}) {
    V2 q = (p - o) * (1 / s); if (len(q) > 0.2f) return;
    for (int k = -1; k <= 1; k += 2) { V2 e = rot(q - V2{k * 0.075f, 0.02f}, k * 0.35f); ink(c, (len(V2{e.x * 1.8f, e.y}) - 0.052f) * s, col * 0.65f, 0.003f); }
    ink(c, (len(V2{q.x, q.y * 1.08f}) - 0.078f) * s, col, 0.003f); fill(c, (len(V2{q.x * 0.9f, q.y + 0.03f}) - 0.036f) * s, DOGL); fill(c, (len(V2{q.x, (q.y + 0.014f) * 1.4f}) - 0.014f) * s, INK);
    for (int k = -1; k <= 1; k += 2) { V2 e = q - V2{k * 0.033f, 0.017f}; if (sleep) fill(c, (e.y < 0 ? std::fabs(len(e) - 0.012f) - 0.003f : 1.f) * s, INK); else { float b = std::max(0.1f, 1 - blinkAt(t, o.x * 4)); fill(c, (len(V2{e.x, e.y / b}) - 0.015f) * s, INK); fill(c, (len(e - V2{-0.005f, 0.005f} - look * 0.004f) - 0.005f) * s, WHT, b); } }
    fill(c, (std::fabs(q.x) < 0.02f && q.y < -0.034f ? std::fabs(len(V2{std::fabs(q.x) - 0.01f, q.y + 0.034f}) - 0.01f) - 0.0025f : 1.f) * s, INK);
}
static void dogSit(V3& c, V2 p, V2 o, float s, double t, float wag) {  // front view, sits on o
    V2 q = (p - o) * (1 / s); if (std::fabs(q.x) > 0.3f || q.y < -0.03f || q.y > 0.4f) return;
    V2 te{0.17f + 0.03f * wag * (float)std::sin(t * 13), 0.15f}; ink(c, (sdSeg(q, {0.07f, 0.03f}, te) - 0.016f) * s, DOGC, 0.003f);
    ink(c, trap(q, 0.01f, 0.095f, 0.2f, 0.045f) * s, DOGC, 0.0035f); fill(c, (len(V2{q.x * 1.5f, q.y - 0.12f}) - 0.06f) * s, DOGL);
    for (int k = -1; k <= 1; k += 2) { ink(c, (sdSeg(q, {k * 0.035f, 0.11f}, {k * 0.038f, 0.02f}) - 0.017f) * s, DOGC, 0.003f); ink(c, rbox(q, {k * 0.042f, 0.01f}, {0.026f, 0.013f}, 0.012f) * s, DOGL, 0.003f); }
    dogHead(c, p, o + V2{0, 0.255f} * s, s, t, DOGC, false);
}
// tall wooden wall clock hanging with its top at o; open = the glass door swung open; sw = pendulum swing
static void tallClock(V3& c, V2 p, V2 o, float s, float hr, float mn, float sw, float open, bool key = false) {
    V2 q = (p - o) * (1 / s); if (std::fabs(q.x) > 0.36f || q.y > 0.12f || q.y < -0.62f) return;
    V2 r[3] = {{-0.16f, 0}, {0.16f, 0}, {0, 0.09f}}; ink(c, sdPoly(r, 3, q) * s, WOOD, 0.004f); ink(c, rbox(q, {0, -0.28f}, {0.145f, 0.29f}, 0.01f) * s, WOOD, 0.004f); ink(c, rbox(q, {0, -0.43f}, {0.1f, 0.115f}, 0.006f) * s, hx(0x2a1a16), 0.003f);
    V2 b = rot(V2{0, -0.17f}, sw * 0.35f) + V2{0, -0.32f}; fill(c, (sdSeg(q, {0, -0.32f}, b) - 0.004f) * s, BRASS); ink(c, (len(q - b) - 0.03f) * s, BRASS, 0.003f);
    if (key) glow(c, p, o + V2{0.05f, -0.49f} * s, 0.12f * s, LAMP, 0.9f);
    dial(c, p, o + V2{0, -0.145f} * s, 0.12f * s, hr, mn, BRASS, BONE);
    if (open > 0) { V2 d[4] = {{-0.145f, 0.0f}, {-0.145f - 0.17f * open, 0.03f * open}, {-0.145f - 0.17f * open, -0.57f - 0.03f * open}, {-0.145f, -0.57f}}; float k = sdPoly(d, 4, q); ink(c, k * s, WOOD * 0.8f, 0.004f); fill(c, (k + 0.022f) * s, hx(0x9ab8c8), 0.55f); }
}
static void keyShape(V3& c, V2 p, V2 o, float s, float ang) {
    V2 q = rot(p - o, ang) * (1 / s); if (len(q) > 0.3f) return; float d = std::max(len(q - V2{-0.13f, 0}) - 0.07f, 0.035f - len(q - V2{-0.13f, 0}));
    d = std::min({d, rbox(q, {0.06f, 0}, {0.13f, 0.014f}, 0.004f), rbox(q, {0.165f, -0.035f}, {0.014f, 0.035f}, 0.003f), rbox(q, {0.12f, -0.028f}, {0.012f, 0.028f}, 0.003f)}); ink(c, d * s, BRASS, 0.004f); fill(c, (std::fabs(len(q - V2{-0.13f, 0}) - 0.055f) - 0.004f) * s, hx(0xffe39a));
}
static float letter(V3& c, V2 p, V2 o, V2 h, float ang) { V2 q = rot(p - o, ang); float d = rbox(q, {0, 0}, h, 0.008f); fill(c, rbox(q, {0.01f, -0.014f}, h, 0.008f) - 0.004f, V3{0, 0, 0}, 0.35f); ink(c, d, mix(PAPER, hx(0xd6bd8a), sstep(0.45f, 0.75f, fbm(q * 6.f, 3))), 0.004f); return d; }
static void heart(V3& c, V2 p, V2 o, float s, V3 col, float a) { if (a <= 0) return; V2 q = (p - o) * (1 / s); if (len(q) > 1) return; q.x = std::fabs(q.x); V2 v[4] = {{0, -0.62f}, {0.5f, 0.03f}, {0.2f, 0.4f}, {0, 0.3f}}; fill(c, std::min(len(q - V2{0.26f, 0.2f}) - 0.3f, sdPoly(v, 4, q)) * s, col, a); }
static void bus2(V3& c, V2 p, V2 o, double t, float v, int id) {  // side view, faces right
    V2 q = p - o; q.y -= 0.004f * (float)std::sin(t * 17) * v; ink(c, rbox(q, {0, 0.17f}, {0.36f, 0.17f}, 0.035f), hx(0x3f7fb8), 0.004f); fill(c, std::max(rbox(q, {0, 0.17f}, {0.36f, 0.17f}, 0.035f), std::fabs(q.y - 0.115f) - 0.016f), YEL);
    for (int k = 0; k < 5; k++) ink(c, rbox(q, {-0.28f + 0.115f * k, 0.225f}, {0.045f, 0.055f}, 0.008f), hx(0xbfe0ee), 0.003f);
    ink(c, rbox(q, {0.3f, 0.19f}, {0.035f, 0.095f}, 0.008f), hx(0xbfe0ee), 0.003f); if (id >= 0) text(c, p, id, o + V2{0, 0.115f}, 0.9f, INK);
    for (int k = -1; k <= 1; k += 2) { V2 w{k * 0.22f, 0.0f}; ink(c, len(q - w) - 0.06f, hx(0x1c1e2a), 0.004f); ink(c, len(q - w) - 0.028f, hx(0x9aa0ae), 0.002f); }
}
static void hut(V3& c, V2 p, V2 o, float s, float win, V3 wall = hx(0x8a6a58)) {
    V2 q = (p - o) * (1 / s); if (std::fabs(q.x) > 0.36f || q.y < -0.02f || q.y > 0.5f) return; ink(c, rbox(q, {0, 0.13f}, {0.22f, 0.13f}, 0.004f) * s, wall, 0.004f); V2 r[4] = {{-0.3f, 0.23f}, {0.3f, 0.23f}, {0.12f, 0.42f}, {-0.12f, 0.42f}}; ink(c, sdPoly(r, 4, q) * s, hx(0x9a7a48), 0.004f);
    for (int k = 0; k < 9; k++) fill(c, std::max(sdPoly(r, 4, q), std::fabs(q.x - (0.12f + (0.42f - q.y) * 0.9f) * (k - 4) / 4.5f) - 0.002f) * s, INK, 0.4f);
    ink(c, rbox(q, {-0.03f, 0.095f}, {0.055f, 0.095f}, 0.004f) * s, WOODD, 0.003f); V2 w{0.13f, 0.14f}; ink(c, rbox(q, w, {0.034f, 0.034f}, 0.003f) * s, mix(hx(0x1a1c30), hx(0xffcf70), win), 0.003f); if (win > 0) glow(c, p, o + w * s, 0.15f * s, LAMP, 0.4f * win);
}
