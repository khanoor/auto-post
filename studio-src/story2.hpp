// Story kit, part 2 (s50-s54): women (Mummy, Dadi, teacher), more kids, yawns, tears, onion, bats, bird, chameleon, curd bacteria, brain,
// plus the jungle animals of s48. Same conventions as story.hpp: people stand with their feet at `b`, hands are local targets.
#pragma once
#include "story.hpp"

// ---------------------------------------------------------------- people
static const Kid GOLU{hx(0xe2503f), hx(0xffe08a), hx(0x35507e), false}, MOHAN{hx(0x3fa66a), hx(0xe9f7c0), hx(0x5b4a7e), false}, PINKI{hx(0xf0709a), hx(0xfff0b0), hx(0xe6f0ff), true};
struct Wom { V3 saree, bord, bl, hair; bool spec; int style; };  // style 0 = side plait, 1 = bun
static const Wom MUMMY{hx(0xd8446c), hx(0xf6c445), hx(0x6a4fb0), HAIR, false, 0}, DADI{hx(0x8f74c8), hx(0xf6c445), hx(0xf2e6d2), SILV, true, 1}, TEACHER{hx(0x3f86cc), hx(0xffd23e), hx(0x24568c), HAIR, true, 1};
static void woman(V3& c, V2 p, V2 b, float s, double t, const Wom& W, V2 rh, V2 lh, Face f) {
    V2 q = (p - b) * (1.f / s);
    if (std::fabs(q.x) > 0.34f || q.y < -0.05f || q.y > 0.72f) return;
    shadow(c, q, {0, 0}, 0.14f);
    for (int k = -1; k <= 1; k += 2) ink(c, rbox(q, {k * 0.045f, 0.009f}, {0.032f, 0.013f}, 0.012f) * s, hx(0x5b3a28), 0.003f);
    V2 h{0.004f * (float)std::sin(t * 1.4), 0.47f + 0.003f * (float)std::sin(t * 1.8)};
    if (W.style == 0) { ink(c, (sdSeg(q, h + V2{-0.07f, -0.02f}, {-0.105f, 0.27f}) - 0.024f + 0.03f * clampf((0.4f - q.y), 0, 0.2f)) * s, W.hair, 0.003f); ink(c, (len(q - V2{-0.106f, 0.262f}) - 0.016f) * s, W.bord, 0.0025f); }
    arm(c, q, s, {-0.06f, 0.36f}, lh, 0.1f, -1.f, 0.019f, W.bl);
    float body = trap(q, 0.03f, 0.1f, 0.375f, 0.05f);
    ink(c, body * s, W.saree, 0.003f);
    fill(c, std::max(body, std::fabs(q.y - 0.045f) - 0.012f) * s, W.bord);
    for (int k = -1; k <= 1; k++) fill(c, std::max(body, std::max(std::fabs(q.x - k * 0.022f) - 0.0016f, std::fabs(q.y - 0.14f) - 0.075f)) * s, W.saree * 0.7f);
    float up = std::max(body, 0.29f - q.y);
    fill(c, std::max(up, -(q.x * 0.75f + (q.y - 0.3f) - 0.02f)) * s, W.bl);
    fill(c, std::max(up, std::fabs(q.x * 0.75f + (q.y - 0.3f) - 0.02f) - 0.007f) * s, W.bord);
    if (W.style == 1) ink(c, (len(q - h - V2{0.0f, 0.105f}) - 0.036f) * s, W.hair, 0.003f);
    ink(c, (len(q - h - V2{0, 0.01f}) - 0.094f) * s, W.hair, 0.003f);
    ink(c, (len(q - h - V2{0, -0.004f}) - 0.084f) * s, SKIN, 0.0025f);
    fill(c, std::max(len(q - h - V2{0, -0.002f}) - 0.088f, h.y + 0.058f - 0.55f * std::fabs(q.x - h.x) - q.y) * s, W.hair);
    fill(c, std::max(std::fabs(q.x - h.x) - 0.0015f, std::fabs(q.y - h.y - 0.08f) - 0.02f) * s, W.style && W.spec && W.hair.x > 0.5f ? hx(0x9a9aa8) : hx(0x6a4a42));
    f.sep = 0.034f; f.er = 0.0175f; f.ey = 0.0f; f.my = -0.042f; f.mw = 0.019f; f.blink = std::max(f.blink, blinkAt(t, 0.8));
    face(c, q - h, s, f);
    if (W.spec) specs(c, q, s, h, 0.034f, 0.026f);
    fill(c, (len(q - h - V2{0, 0.036f}) - 0.007f) * s, RED);
    for (int k = -1; k <= 1; k += 2) fill(c, (len(q - h - V2{k * 0.082f, -0.03f}) - 0.007f) * s, GOLD);
    arm(c, q, s, {0.06f, 0.36f}, rh, 0.1f, 1.f, 0.019f, W.bl);
}
static V2 kidMouth(V2 b, float s, double t) { return b + V2{0.006f * (float)std::sin(t * 2.2), 0.335f - 0.049f} * s; }
static V2 womMouth(V2 b, float s, double t) { return b + V2{0.004f * (float)std::sin(t * 1.4), 0.47f - 0.045f} * s; }
static void yawnM(V3& c, V2 p, V2 m, float s, float a) {  // big yawning mouth over a face
    if (a <= 0.02f) return; V2 r{0.012f + 0.014f * a, 0.006f + 0.029f * a}; V2 q = (p - m) * (1 / s); float d = ell(q, {0, -0.002f}, r);
    ink(c, d * s, hx(0x7a2630), 0.003f); fill(c, std::max(d + 0.002f, len(q - V2{0, -0.002f - r.y * 0.95f}) - r.x * 0.8f) * s, hx(0xe8707a));
}
static float yawnAt(double t, double t0, double L = 2.2) { return E(t0, t0 + L * 0.3, t) * (1 - E(t0 + L * 0.72, t0 + L, t)); }
static Face yawnFace(float a) { Face f; f.blink = clampf(a * 1.25f, 0, 1); f.look = {0, 0.3f}; return f; }
static void tears(V3& c, V2 p, V2 eye, float s, double t, float amt, float fall = 0.16f) {  // drops rolling down from an eye
    if (amt <= 0 || std::fabs(p.x - eye.x) > 0.05f * s) return;
    for (int k = 0; k < 3; k++) { float u = (float)std::fmod(t * 1.1 + k / 3.0, 1.0); ink(c, sdDrop(p, eye - V2{0, (0.02f + fall * u * u) * s}, 0.0115f * s), hx(0x7cc8ff), 0.0025f, amt * std::min(1.f, 4 * (1 - u))); }
}
static void blackline(V3& c, V2 p, V2 a, V2 b, float w, V3 col, float al = 1) { fill(c, sdSeg(p, a, b) - w, col, al); }
static void zzz(V3& c, V2 p, V2 o, double t, int id, V3 col) { for (int k = 0; k < 3; k++) { float u = (float)std::fmod(t * 0.35 + k / 3.0, 1.0); text(c, p, id, o + V2{0.09f * u + 0.015f * std::sin(u * 9), 0.17f * u}, 0.45f + 0.75f * u, col, std::sin(u * (float)PI)); } }

// ---------------------------------------------------------------- onion
static const V3 ONI = hx(0xb5487f), ONID = hx(0x8c2f60), ONIL = hx(0xf3dcea), GASC = hx(0xbfe04e);
static float sdOnion(V2 q) { return smin(ell(q, {0, 0}, {0.13f, 0.112f}), sdSeg(q, {0, 0.07f}, {0.004f, 0.145f}) - 0.016f, 0.075f); }
static void pyaazu(V3& c, V2 p, V2 o, float s, double t, const Face* fp, float cold = 0) {
    V2 q = (p - o) * (1.f / s); if (len(q) > 0.32f) return;
    for (int k = -1; k <= 1; k++) ink(c, (sdSeg(q, {0.004f, 0.14f}, {k * 0.045f + 0.008f * (float)std::sin(t * 2 + k), 0.235f - 0.02f * k * k}) - 0.0085f) * s, hx(0x6ab04a), 0.003f);
    for (int k = -3; k <= 3; k++) fill(c, (sdSeg(q, {k * 0.009f, -0.108f}, {k * 0.016f, -0.135f}) - 0.0022f) * s, hx(0x8a6a4a));
    float d = sdOnion(q); ink(c, d * s, mix(ONI, hx(0x8f7fd0), cold * 0.6f), 0.0045f);
    float w = 0.13f * std::sqrt(std::max(0.02f, 1 - sq(q.y / 0.118f)));
    for (int k = -2; k <= 2; k++) fill(c, std::max(d + 0.006f, std::fabs(q.x - k * 0.36f * w) - 0.0022f) * s, mix(ONID, hx(0x6a5fb0), cold * 0.6f), 0.75f);
    fill(c, std::max(d + 0.012f, ell(rot(q - V2{-0.07f, 0.045f}, -0.6f), {0, 0}, {0.028f, 0.011f})) * s, WHT, 0.55f);
    if (fp) { Face f = *fp; f.sep = 0.045f; f.er = 0.026f; f.my = -0.046f; f.mw = 0.025f; f.blink = std::max(f.blink, blinkAt(t, 1.9)); face(c, q - V2{0, 0.004f}, s, f); }
}
static void halfOnion(V3& c, V2 p, V2 o, float s, float a = 0) {  // cut face with rings
    V2 q = rot(p - o, a) * (1.f / s); if (len(q) > 0.24f) return; float d = sdOnion(q); ink(c, d * s, ONI, 0.0045f); fill(c, (d + 0.011f) * s, ONIL);
    for (int k = 1; k <= 4; k++) fill(c, (std::fabs(d + 0.011f + 0.021f * k) - 0.0024f) * s, hx(0xc77aa6));
}
static void gas(V3& c, V2 p, V2 o, float r, float al, double t, int seed) {
    if (al <= 0.01f || len(p - o) > r * 2) return; for (int k = 0; k < 3; k++) { V2 m = o + V2{std::cos(k * 2.1f + (float)t + seed), std::sin(k * 2.1f + (float)t + seed)} * (r * 0.42f); fill(c, len(p - m) - r * 0.68f, GASC, 0.42f * al); }
}
static void bigEye(V3& c, V2 p, V2 o, float s, double t, float red, V2 look, float shut, V3 iris = hx(0x7a4a24)) {  // one big human eye
    V2 q = (p - o) * (1.f / s); if (std::fabs(q.x) > 0.3f || std::fabs(q.y) > 0.24f) return;
    float op = std::max(0.06f, 1 - std::max(shut, blinkAt(t, 0.4))); float R = 0.24f; float yy = q.y / op; float d = (std::max(len(V2{q.x, yy + 0.145f}) - R, len(V2{q.x, yy - 0.145f}) - R)) * std::max(0.4f, op);
    for (int k = -3; k <= 3; k++) { float x = k * 0.05f, y = (0.095f - 3.0f * x * x) * op; fill(c, (sdSeg(q, {x, y}, {x * 1.35f, y + 0.055f}) - 0.0045f) * s, INK); }
    ink(c, d * s, mix(WHT, hx(0xffb0a8), red * 0.75f), 0.006f);
    if (red > 0) for (int k = 0; k < 6; k++) { float a = k < 3 ? 2.75f + 0.38f * k : -0.38f + 0.38f * (k - 3); V2 e{std::cos(a) * 0.18f, std::sin(a) * 0.085f}; fill(c, std::max(d + 0.004f, std::min(sdSeg(q, e, e * 0.72f + V2{0, 0.008f}), sdSeg(q, e * 0.72f + V2{0, 0.008f}, e * 0.55f)) - 0.0024f) * s, RED, red); }
    V2 i = look * 0.04f; fill(c, std::max(d + 0.003f, len(q - i) - 0.068f) * s, INK); fill(c, std::max(d + 0.003f, len(q - i) - 0.062f) * s, iris); fill(c, std::max(d + 0.003f, len(q - i) - 0.032f) * s, INK); fill(c, std::max(d + 0.003f, len(q - i - V2{-0.022f, 0.024f}) - 0.015f) * s, WHT);
}

// ---------------------------------------------------------------- bats and a bird
struct BatS { V3 fur, belly, wing; bool lady; };
static const BatS CHAMKU{hx(0x8a6aa8), hx(0xd9c4ea), hx(0x5c4378), false}, BATMUM{hx(0x9a5f78), hx(0xf0cbd6), hx(0x6e3f54), true};
// o = where the feet hold or stand; ang 0 = standing, PI = hanging upside down; wing 0 = folded, 1 = spread; grip 0..1 closes the claws
static void bat(V3& c, V2 p, V2 o, float s, double t, const BatS& B, float ang, float wing, Face f, float grip = 1, float legs = 1) {
    V2 q = rot(p - o, -ang) * (1.f / s); if (len(q - V2{0, 0.2f}) > 0.5f) return;
    V2 bc{0, 0.15f + 0.03f * legs}, h = bc + V2{0, 0.125f};
    for (int k = -1; k <= 1; k += 2) {  // wings behind the body: arm, finger tips, scalloped edge
        float fl = wing * 0.16f * (float)std::sin(t * 9); V2 sh = bc + V2{k * 0.05f, 0.05f};
        V2 tip = sh + V2{k * (0.06f + 0.33f * wing), 0.02f + 0.12f * wing + fl}, m1 = sh + V2{k * (0.07f + 0.24f * wing), -0.11f - 0.01f * wing + fl * 0.5f}, m2 = bc + V2{k * (0.055f + 0.09f * wing), -0.1f};
        V2 w[5] = {sh, sh + V2{k * (0.05f + 0.1f * wing), 0.04f + 0.09f * wing + fl * 0.4f}, tip, m1, m2}; float d = sdPoly(w, 5, q) - 0.01f;
        if (wing > 0.3f) d = std::max(d, -std::min(len(q - (tip + m1) * 0.5f - V2{k * 0.03f, -0.02f}) - 0.055f * wing, len(q - (m1 + m2) * 0.5f - V2{0, -0.03f}) - 0.05f * wing));
        ink(c, d * s, B.wing, 0.0035f); fill(c, std::max(d + 0.004f, std::min(sdSeg(q, w[1], m1), sdSeg(q, w[1], m2)) - 0.0035f) * s, B.wing * 0.72f);
    }
    for (int k = -1; k <= 1; k += 2) {  // thin legs and claws
        V2 a{k * 0.03f, bc.y - 0.085f}, e{k * 0.028f, 0.012f}; fill(c, (sdSeg(q, a, e) - 0.0095f) * s, INK); fill(c, (sdSeg(q, a, e) - 0.0058f) * s, B.fur);
        for (int j = -1; j <= 1; j++) { V2 x = e + V2{j * (0.018f - 0.006f * grip), -0.014f - 0.012f * grip}; fill(c, (std::min(sdSeg(q, e, x), sdSeg(q, x, x + V2{-j * 0.012f * grip, -0.012f * grip})) - 0.0045f) * s, INK); }
    }
    ink(c, ell(q, bc, {0.073f, 0.094f}) * s, B.fur, 0.004f); fill(c, ell(q, bc + V2{0, -0.01f}, {0.046f, 0.066f}) * s, B.belly);
    for (int k = -1; k <= 1; k += 2) { V2 e[3] = {h + V2{k * 0.022f, 0.055f}, h + V2{k * 0.086f, 0.035f}, h + V2{k * 0.082f, 0.145f}}; ink(c, (sdPoly(e, 3, q) - 0.008f) * s, B.fur, 0.0035f); V2 g[3] = {h + V2{k * 0.038f, 0.06f}, h + V2{k * 0.076f, 0.05f}, h + V2{k * 0.076f, 0.118f}}; fill(c, sdPoly(g, 3, q) * s, hx(0xf5a9b8)); }
    ink(c, (len(q - h) - 0.084f) * s, B.fur, 0.004f); fill(c, ell(q, h + V2{0, -0.022f}, {0.06f, 0.05f}) * s, B.belly);
    f.sep = 0.034f; f.er = 0.0235f; f.ey = 0.008f; f.my = -0.034f; f.mw = 0.018f; f.blink = std::max(f.blink, blinkAt(t, B.lady ? 1.1 : 2.3)); face(c, q - h, s, f);
    fill(c, ell(q, h + V2{0, -0.014f}, {0.0085f, 0.006f}) * s, INK);
    if (!f.open && !f.sad) for (int k = -1; k <= 1; k += 2) { V2 v[3] = {h + V2{k * 0.0165f, -0.045f}, h + V2{k * 0.0065f, -0.05f}, h + V2{k * 0.011f, -0.062f}}; fill(c, sdPoly(v, 3, q) * s, WHT); }
    if (B.lady) { V2 bo = h + V2{0, 0.082f}; for (int k = -1; k <= 1; k += 2) { V2 v[3] = {bo, bo + V2{k * 0.045f, 0.026f}, bo + V2{k * 0.045f, -0.02f}}; ink(c, sdPoly(v, 3, q) * s, RED, 0.0025f); } ink(c, (len(q - bo) - 0.011f) * s, RED, 0.0025f); }
}
static void chidiya(V3& c, V2 p, V2 o, float s, double t, Face f, float flap = 0) {  // round little bird, feet at o
    V2 q = (p - o) * (1.f / s); if (len(q - V2{0, 0.12f}) > 0.26f) return; const V3 B = hx(0xffb43a), D = hx(0xe2822a);
    for (int k = -1; k <= 1; k += 2) fill(c, (sdSeg(q, {k * 0.03f, 0.05f}, {k * 0.032f, 0.004f}) - 0.005f) * s, INK);
    for (int k = -1; k <= 1; k++) ink(c, (sdSeg(q, {-0.085f, 0.09f}, {-0.165f, 0.075f + 0.03f * k}) - 0.011f) * s, D, 0.003f);
    ink(c, (len(q - V2{0, 0.125f}) - 0.1f) * s, B, 0.004f); fill(c, ell(q, {0.01f, 0.095f}, {0.07f, 0.06f}) * s, hx(0xfff1cf));
    for (int k = -1; k <= 1; k += 2) { V2 w = rot(q - V2{k * 0.088f, 0.13f}, -k * (0.35f + 1.1f * flap * (0.6f + 0.4f * (float)std::sin(t * 16)))); ink(c, ell(w, {0, -0.03f}, {0.026f, 0.056f}) * s, D, 0.003f); }
    for (int k = -1; k <= 1; k++) ink(c, (sdSeg(q, {0, 0.22f}, {k * 0.02f, 0.25f - 0.006f * k * k}) - 0.006f) * s, D, 0.0025f);
    f.sep = 0.04f; f.er = 0.022f; f.my = -0.06f; f.mw = 0.001f; f.blink = std::max(f.blink, blinkAt(t, 0.2)); bool op = f.open; f.open = false; face(c, q - V2{0, 0.15f}, s, f);
    fill(c, (len(q - V2{0, 0.09f}) - 0.012f) * s, hx(0xfff1cf));
    V2 u[3] = {{-0.022f, 0.128f}, {0.022f, 0.128f}, {0, 0.106f + (op ? 0.008f : 0)}}; if (op) { V2 l[3] = {{-0.017f, 0.114f}, {0.017f, 0.114f}, {0, 0.088f}}; ink(c, sdPoly(l, 3, q) * s, hx(0xd9473c), 0.0025f); } ink(c, sdPoly(u, 3, q) * s, hx(0xff7a1c), 0.0025f);
}
static void branch(V3& c, V2 p, V2 a, V2 b, float w) {
    float d = sdSeg(p, a, b) - w; ink(c, d, WOOD, 0.004f); V2 u = b - a; float L = len(u); u = u * (1 / L); float x = dot(p - a, u), y = dot(p - a, V2{-u.y, u.x});
    fill(c, std::max(d + 0.004f, std::fabs(y - 0.3f * w * std::sin(x * 14)) - 0.0022f), WOODD); fill(c, std::max(d + 0.004f, std::fabs(y + 0.5f * w + 0.2f * w * std::sin(x * 19 + 2)) - 0.0018f), WOODD);
}
static void leafS(V3& c, V2 p, V2 o, float a, float L, V3 col) { V2 q = rot(p - o, -a); if (q.x < -0.02f || q.x > L + 0.02f) return; float d = std::max(len(V2{q.x - L * 0.5f, q.y + L * 0.38f}), len(V2{q.x - L * 0.5f, q.y - L * 0.38f})) - L * 0.63f; ink(c, d, col, 0.003f); fill(c, std::max(d + 0.003f, std::fabs(q.y) - 0.0018f), col * 0.72f); }

// ---------------------------------------------------------------- chameleon: faces right (dir 1) on a branch, feet line at o
static void rangu(V3& c, V2 p, V2 o, float s, double t, V3 col, const Face& f, float dir = 1, float stripes = 1, float al = 1) {
    V2 q = (p - o) * (1.f / s); q.x *= dir; if (len(q - V2{-0.02f, 0.12f}) > 0.42f) return; const V3 D = col * 0.72f, L = mix(col, WHT, 0.45f); V3 bg = c;
    { float td = 1e9f; V2 pr{-0.15f, 0.1f}; for (int i = 1; i <= 26; i++) { float u = i / 26.f, a = 2.5f + u * 9.2f, r = 0.088f * (1 - 0.8f * u); V2 m = V2{-0.265f, 0.035f} + V2{-std::cos(a) * r, std::sin(a) * r}; if (i == 1) m = {-0.2f, 0.1f}; td = std::min(td, sdSeg(q, pr, m) - 0.024f + 0.016f * u); pr = m; } ink(c, td * s, col, 0.0038f); }
    for (int k = 0; k < 2; k++) for (int j = 0; j < 2; j++) { float x = -0.09f + 0.17f * k + (j ? 0.03f : 0); V2 a{x, 0.07f}, m{x + 0.03f - 0.06f * k, 0.035f}, e{x + 0.005f, 0.005f}; float d = std::min(sdSeg(q, a, m), sdSeg(q, m, e)) - 0.014f; ink(c, d * s, j ? D : col, 0.003f); for (int z = -1; z <= 1; z += 2) ink(c, (sdSeg(q, e, e + V2{z * 0.016f, -0.016f}) - 0.0095f) * s, j ? D : col, 0.003f); }
    for (int i = 0; i < 9; i++) { float a = 2.75f - 0.28f * i; V2 m = V2{-0.03f, 0.125f} + V2{std::cos(a) * 0.15f, std::sin(a) * 0.088f}; ink(c, (len(q - m) - 0.014f) * s, D, 0.0028f); }
    float bd = ell(q, {-0.03f, 0.12f}, {0.152f, 0.085f}); ink(c, bd * s, col, 0.004f); fill(c, std::max(bd + 0.006f, 0.085f - q.y + 0.25f * sq(q.x + 0.03f) * 0) < 0 ? 1.f : ell(q, {-0.02f, 0.072f}, {0.105f, 0.03f}) * s, L);
    for (int i = 0; i < 4; i++) fill(c, std::max(bd + 0.008f, std::fabs(q.x + 0.125f - 0.058f * i + 0.25f * (q.y - 0.12f)) - 0.0095f) * s, D, 0.8f * stripes);
    V2 h{0.17f, 0.165f}; V2 cr[4] = {h + V2{-0.08f, 0.0f}, h + V2{-0.1f, 0.125f}, h + V2{0.02f, 0.075f}, h + V2{0.03f, -0.02f}}; ink(c, (sdPoly(cr, 4, q) - 0.012f) * s, D, 0.0038f);
    float hd = smin(len(q - h) - 0.076f, len(q - h - V2{0.07f, -0.022f}) - 0.04f, 0.04f); ink(c, hd * s, col, 0.004f);
    V2 e = h + V2{0.012f, 0.022f}; ink(c, (len(q - e) - 0.047f) * s, L, 0.0035f); ink(c, (len(q - e) - 0.032f) * s, mix(col, WHT, 0.2f), 0.0025f);
    V2 lk{f.look.x * dir, f.look.y}; if (f.happy) fill(c, ((q.y > e.y - 0.008f) ? std::fabs(len(q - e + V2{0, 0.008f}) - 0.019f) - 0.0055f : 1.f) * s, INK); else { float bl = std::max(0.1f, 1 - std::max(f.blink, blinkAt(t, 1.4))); V2 k = q - e; k.y /= bl; ink(c, (len(k) - 0.022f) * s, WHT, 0.0025f); fill(c, (len(k - lk * 0.009f) - 0.0125f) * s, INK); fill(c, (len(k - lk * 0.009f - V2{-0.004f, 0.005f}) - 0.004f) * s, WHT); }
    V2 m = h + V2{0.055f, -0.038f}; if (f.open) ink(c, ell(q, m + V2{0.008f, 0.0f}, {0.022f, 0.017f}) * s, hx(0x7a2630), 0.003f); else if (f.sad) fill(c, ((q.y > m.y - 0.02f) ? std::fabs(len(q - m + V2{0, 0.024f}) - 0.032f) - 0.0042f : 1.f) * s, INK); else fill(c, ((q.y < m.y + 0.004f && q.x < m.x + 0.05f) ? std::fabs(len(q - m - V2{0, 0.02f}) - 0.034f) - 0.0042f : 1.f) * s, INK);
    fill(c, (len(q - h - V2{0.0f, -0.042f}) - 0.014f) * s, PINK, 0.75f); fill(c, (len(q - h - V2{0.1f, -0.006f}) - 0.0035f) * s, INK);
    if (al < 1) c = mix(bg, c, al);
}

// ---------------------------------------------------------------- curd bacteria, brain, germ
static void jeevanu(V3& c, V2 p, V2 o, float s, double t, V3 col, float a, Face f, float split = 0) {  // rod with a face; split 0..1 pinches it in two
    V2 q = rot(p - o, -a) * (1.f / s); if (len(q) > 0.2f) return; float g = 0.055f * split; float w = 0.055f - 0.012f * split;
    for (int k = -3; k <= 3; k++) for (int j = -1; j <= 1; j += 2) fill(c, (sdSeg(q, {k * 0.026f, j * 0.05f}, {k * 0.029f + 0.006f * (float)std::sin(t * 8 + k), j * 0.07f}) - 0.003f) * s, col * 0.7f);
    float d = smin(sdSeg(q, {-0.05f - g, 0}, {-0.012f - g, 0}) - w, sdSeg(q, {0.012f + g, 0}, {0.05f + g, 0}) - w, 0.03f * (1 - split) + 0.001f); ink(c, d * s, col, 0.0035f);
    fill(c, std::max(d + 0.01f, ell(q, {-0.045f - g, 0.027f}, {0.026f, 0.008f})) * s, WHT, 0.6f);
    f.sep = 0.03f; f.er = 0.018f; f.my = -0.024f; f.mw = 0.014f; f.blink = blinkAt(t, o.x * 7 + 3);
    if (split < 0.35f) face(c, q - V2{0, 0.006f}, s, f); else for (int k = -1; k <= 1; k += 2) { Face h = f; h.sep = 0.017f; h.er = 0.0125f; h.my = -0.017f; h.mw = 0.009f; face(c, q - V2{k * (0.031f + g), 0.005f}, s, h); }
}
static void brain(V3& c, V2 p, V2 o, float s, double t, Face f) {
    V2 q = (p - o) * (1.f / s); if (len(q) > 0.24f) return; float d = 1e9f; for (int k = 0; k < 9; k++) { float a = k * 0.698f; d = std::min(d, len(q - V2{std::cos(a) * 0.1f, std::sin(a) * 0.068f}) - 0.052f); } d = std::min(d, ell(q, {0, 0}, {0.11f, 0.08f}));
    ink(c, (sdSeg(q, {0.02f, -0.09f}, {0.03f, -0.155f}) - 0.019f) * s, hx(0xe58aa0), 0.0035f); ink(c, d * s, hx(0xf7a8b8), 0.0042f);
    fill(c, std::max(d + 0.01f, std::max(std::fabs(q.x - 0.007f * std::sin(q.y * 60)) - 0.0028f, 0.035f - q.y)) * s, hx(0xcf6a84));
    for (int k = -1; k <= 1; k += 2) for (int j = 0; j < 3; j++) { V2 a = V2{k * (0.05f + 0.035f * j), 0.07f - 0.035f * j}; fill(c, std::max(d + 0.01f, std::max(std::fabs(len(q - a) - 0.021f) - 0.0026f, -(q.y - a.y) * 1.f - 0.004f)) * s, hx(0xcf6a84)); }
    f.sep = 0.045f; f.er = 0.023f; f.my = -0.04f; f.mw = 0.024f; f.blink = std::max(f.blink, blinkAt(t, 1.0)); face(c, q - V2{0, -0.006f}, s, f);
}
static void germ(V3& c, V2 p, V2 o, float s, double t, Face f) {
    V2 q = (p - o) * (1.f / s); if (len(q) > 0.15f) return; float a = std::atan2(q.y, q.x) + (float)t * 0.4f; float k = std::fabs(std::fmod(a / (2 * (float)PI / 9) + 20.f, 1.f) - 0.5f);
    ink(c, std::max(k * len(q) * 0.7f - 0.0085f, len(q) - 0.105f) * s, hx(0x5fae3a), 0.0028f); ink(c, (len(q) - 0.075f) * s, hx(0x8bd24e), 0.0035f); f.sep = 0.028f; f.er = 0.018f; f.my = -0.028f; f.mw = 0.018f; face(c, q, s, f);
}
// ---------------------------------------------------------------- kitchen and bed-time rooms
static void kitchen2(V3& c, V2 p, double t, bool night) {
    (void)t; c = night ? vgrad(p, hx(0x5b5f93), hx(0x8f83ad), 0.8f, -0.4f) : vgrad(p, hx(0xfff0d0), hx(0xffd9a8), 0.8f, -0.4f);
    V3 ln = night ? hx(0x4d5186) : hx(0xf0c48e); float gx = std::fabs(std::fmod(p.x + 3.06f, 0.14f) - 0.07f), gy = std::fabs(std::fmod(p.y + 3.f, 0.14f) - 0.07f); if (p.y < 0.28f) fill(c, std::min(gx, gy) - 0.0016f, ln, 0.8f); fill(c, std::fabs(p.y - 0.285f) - 0.007f, ln);
    fill(c, p.y + 0.4f, night ? hx(0x4a3a5c) : hx(0xb97a4c)); fill(c, std::fabs(p.y + 0.4f) - 0.003f, INK);
}
static void window2(V3& c, V2 p, V2 o, V2 h, bool night, double t) {
    ink(c, rbox(p, o, h + V2{0.016f, 0.016f}, 0.012f), WHT, 0.0035f); float d = rbox(p, o, h, 0.006f); if (d < 0.01f) { V3 k = night ? vgrad(p - o, hx(0x1b2452), hx(0x3a4684), h.y, -h.y) : vgrad(p - o, hx(0x8ed2fa), hx(0xe2f6ff), h.y, -h.y); if (night) { fill(k, len(p - o - h * 0.4f) - 0.032f, hx(0xfff2c0)); stars(k, p, {0, 0}, 0.9f, 0, (float)t); } else { sun(k, p, o + h * 0.35f, 0.03f, t); hills(k, p, o.y - h.y * 0.6f, hx(0x8fd07a)); } ink(c, d, k, 0.003f); }
    fill(c, std::max(d, std::min(std::fabs(p.x - o.x), std::fabs(p.y - o.y)) - 0.005f), WHT);
}
static void shelf(V3& c, V2 p, V2 o, float w) { ink(c, rbox(p, o, {w, 0.011f}, 0.004f), WOOD, 0.003f); static const V3 J[4] = {hx(0xd9473c), hx(0xf6c445), hx(0x6ab04a), hx(0xe08a3a)}; for (int i = 0; i < 4; i++) { V2 j = o + V2{-w + w * (2 * i + 1) / 4.f, 0.052f}; ink(c, rbox(p, j, {0.032f, 0.04f}, 0.01f), hx(0xeaf5fb), 0.003f); fill(c, rbox(p, j - V2{0, 0.01f}, {0.026f, 0.024f}, 0.006f), J[i]); ink(c, rbox(p, j + V2{0, 0.045f}, {0.026f, 0.009f}, 0.004f), DGREY, 0.0025f); } }
static void matka(V3& c, V2 p, V2 o, float s, float lid, V3 in, float lvl = 0.9f) {  // clay pot; lid 0 = closed, >0 = lifted that far; o = base
    V2 q = (p - o) * (1.f / s); if (len(q - V2{0, 0.15f}) > 0.45f) return; const V3 CL = hx(0xc8693a), CD = hx(0x9c4a24); ink(c, ell(q, {0, 0.215f}, {0.1f, 0.03f}) * s, CD, 0.0035f); if (lid > 0.02f) fill(c, std::max(ell(q, {0, 0.215f}, {0.088f, 0.022f}), q.y - 0.222f - 0.01f * lvl) * s, in);
    float d = smin(ell(q, {0, 0.1f}, {0.155f, 0.105f}), rbox(q, {0, 0.185f}, {0.082f, 0.025f}, 0.01f), 0.03f); if (lid > 0.02f) d = std::max(d, -ell(q, {0, 0.217f}, {0.09f, 0.024f})); ink(c, d * s, CL, 0.0045f); fill(c, std::max(d + 0.008f, std::fabs(q.y - 0.125f - 0.012f * std::sin(q.x * 60)) - 0.004f) * s, hx(0xffe3b0)); fill(c, std::max(d + 0.008f, std::fabs(q.y - 0.08f) - 0.003f) * s, hx(0xffe3b0)); fill(c, std::max(d + 0.012f, ell(rot(q - V2{-0.095f, 0.12f}, -0.9f), {0, 0}, {0.03f, 0.01f})) * s, WHT, 0.35f);
    V2 l = q - V2{lid * 0.5f, lid}; ink(c, std::max(ell(l, {0, 0.215f}, {0.112f, 0.045f}), 0.205f - l.y) * s, hx(0xb0b6c6), 0.004f); ink(c, (len(l - V2{0, 0.268f}) - 0.014f) * s, hx(0x8b91a4), 0.003f);
}
// ---------------------------------------------------------------- jungle animals (from flat48.cpp)
static const V3 MOUS = hx(0xa9a6b8), EARP = hx(0xf5a9b8), MONK = hx(0x8a5432), MONF = hx(0xf0c79a), FROGC = hx(0x7ccf4a);
static void chinki(V3& c, V2 p, V2 o, float s, double t, Face f, V2 rh, V2 lh, float dir = 1) {  // little mouse
    V2 q = (p - o) * (1.f / s); q.x *= dir; if (len(q - V2{0, 0.14f}) > 0.3f) return;
    shadow(c, q, {0, 0}, 0.09f);
    for (int i = 0; i < 6; i++) { float a = i / 6.f, b = (i + 1) / 6.f; auto T = [&](float u) { return V2{-0.05f - 0.13f * u, 0.03f + 0.09f * std::sin(u * 3.f + (float)t * 2) * u}; }; fill(c, (sdSeg(q, T(a), T(b)) - 0.0065f) * s, EARP); }
    for (int k = -1; k <= 1; k += 2) ink(c, ell(q, {k * 0.032f, 0.009f}, {0.028f, 0.012f}) * s, EARP, 0.0025f);
    ink(c, ell(q, {0, 0.068f}, {0.058f, 0.064f}) * s, MOUS, 0.003f); fill(c, ell(q, {0, 0.06f}, {0.036f, 0.045f}) * s, hx(0xe9e6f2));
    V2 h{0, 0.17f};
    for (int k = -1; k <= 1; k += 2) { ink(c, (len(q - h - V2{k * 0.07f, 0.062f}) - 0.047f) * s, MOUS, 0.003f); fill(c, (len(q - h - V2{k * 0.07f, 0.06f}) - 0.031f) * s, EARP); }
    ink(c, (len(q - h) - 0.071f) * s, MOUS, 0.003f);
    f.sep = 0.029f; f.er = 0.018f; f.ey = 0.008f; f.my = -0.032f; f.mw = 0.013f; f.look.x *= dir; f.blink = blinkAt(t, 2.2);
    face(c, q - h, s, f); fill(c, ell(q, h + V2{0, -0.017f}, {0.0085f, 0.0065f}) * s, hx(0xe0567a));
    for (int k = -1; k <= 1; k += 2) for (int j = 0; j < 2; j++) fill(c, (sdSeg(q, h + V2{k * 0.03f, -0.022f - 0.007f * j}, h + V2{k * 0.082f, -0.014f - 0.018f * j}) - 0.0016f) * s, INK);
    ink(c, (sdSeg(q, {-0.032f, 0.108f}, {0.032f, 0.108f}) - 0.01f) * s, hx(0x3f8fd8), 0.0025f);
    for (int k = -1; k <= 1; k += 2) { V2 sh{k * 0.045f, 0.09f}, e = k > 0 ? rh : lh; ink(c, (sdSeg(q, sh, e) - 0.0095f) * s, MOUS, 0.0025f); }
}
static void bandar(V3& c, V2 p, V2 o, float s, double t, Face f, V2 rh, V2 lh) {  // monkey, feet at o
    V2 q = (p - o) * (1.f / s); if (std::fabs(q.x) > 0.34f || q.y < -0.05f || q.y > 0.56f) return;
    shadow(c, q, {0, 0}, 0.11f);
    { auto T = [&](float u) { float a = -1.2f + 5.0f * u; return V2{-0.14f - 0.07f * std::cos(a) * (1 - 0.4f * u) - 0.02f, 0.12f + 0.16f * u + 0.05f * std::sin(a)}; }; float td = 1e9f; for (int i = 0; i < 10; i++) td = std::min(td, sdSeg(q, T(i / 10.f), T((i + 1) / 10.f))); ink(c, (td - 0.011f) * s, MONK, 0.003f); }
    for (int k = -1; k <= 1; k += 2) { ink(c, (sdSeg(q, {k * 0.04f, 0.1f}, {k * 0.05f, 0.02f}) - 0.02f) * s, MONK, 0.003f); ink(c, ell(q, {k * 0.06f, 0.01f}, {0.033f, 0.015f}) * s, MONF, 0.003f); }
    ink(c, ell(q, {0, 0.17f}, {0.08f, 0.1f}) * s, MONK, 0.0035f); fill(c, ell(q, {0, 0.16f}, {0.05f, 0.07f}) * s, MONF);
    V2 h{0.004f * (float)std::sin(t * 2), 0.34f};
    for (int k = -1; k <= 1; k += 2) { ink(c, (len(q - h - V2{k * 0.105f, 0.0f}) - 0.036f) * s, MONK, 0.003f); fill(c, (len(q - h - V2{k * 0.105f, 0.0f}) - 0.021f) * s, MONF); }
    ink(c, (len(q - h) - 0.1f) * s, MONK, 0.0035f);
    fill(c, smin(std::min(len(q - h - V2{-0.034f, 0.018f}) - 0.047f, len(q - h - V2{0.034f, 0.018f}) - 0.047f), ell(q, h + V2{0, -0.04f}, {0.07f, 0.048f}), 0.015f) * s, MONF);
    f.sep = 0.034f; f.er = 0.021f; f.ey = 0.018f; f.my = -0.044f; f.mw = 0.022f; f.blink = blinkAt(t, 1.6); face(c, q - h, s, f);
    for (int k = -1; k <= 1; k += 2) { fill(c, (len(q - h - V2{k * 0.007f, -0.018f}) - 0.0035f) * s, INK); V2 sh{k * 0.065f, 0.225f}, e = k > 0 ? rh : lh, m = (sh + e) * 0.5f + V2{k * 0.025f, -0.02f}; ink(c, (std::min(sdSeg(q, sh, m), sdSeg(q, m, e)) - 0.0165f) * s, MONK, 0.003f); ink(c, (len(q - e) - 0.0185f) * s, MONF, 0.0025f); }
    for (int k = -1; k <= 1; k++) ink(c, (sdSeg(q, h + V2{0, 0.09f}, h + V2{k * 0.022f, 0.122f}) - 0.006f) * s, MONK, 0.002f);
}
static void mendhak(V3& c, V2 p, V2 o, float s, double t, Face f) {  // frog
    V2 q = (p - o) * (1.f / s); if (len(q - V2{0, 0.1f}) > 0.28f) return;
    shadow(c, q, {0, 0}, 0.14f);
    for (int k = -1; k <= 1; k += 2) { ink(c, ell(rot(q - V2{k * 0.09f, 0.045f}, k * 0.35f), {0, 0}, {0.052f, 0.04f}) * s, FROGC, 0.003f); ink(c, ell(q, {k * 0.105f, 0.008f}, {0.048f, 0.012f}) * s, FROGC, 0.003f); }
    ink(c, ell(q, {0, 0.07f}, {0.092f, 0.07f}) * s, FROGC, 0.0035f); fill(c, ell(q, {0, 0.055f}, {0.06f, 0.048f}) * s, hx(0xe9f5b8));
    V2 h{0, 0.145f}; for (int k = -1; k <= 1; k += 2) ink(c, (len(q - h - V2{k * 0.056f, 0.048f}) - 0.036f) * s, FROGC, 0.0035f);
    float hd = ell(q, h, {0.108f, 0.064f}); ink(c, hd * s, FROGC, 0.0035f); for (int k = -1; k <= 1; k += 2) fill(c, (len(q - h - V2{k * 0.056f, 0.045f}) - 0.033f) * s, FROGC);
    f.sep = 0.056f; f.er = 0.026f; f.ey = 0.05f; f.my = -0.018f; f.mw = 0.03f; f.cheek = 0; f.blink = blinkAt(t, 2.7); face(c, q - h, s, f);
    for (int k = -1; k <= 1; k += 2) { fill(c, (len(q - h - V2{k * 0.082f, -0.008f}) - 0.015f) * s, PINK, 0.8f); ink(c, (sdSeg(q, {k * 0.05f, 0.06f}, {k * 0.055f, 0.012f}) - 0.012f) * s, FROGC, 0.0025f); }
}
static void jungle(V3& c, V2 p, double t, float danger = 0) {
    c = mix(vgrad(p, hx(0x9fe0c0), hx(0xe9f7c0), 0.8f, -0.25f), vgrad(p, hx(0xb06a4a), hx(0xf2a86a), 0.8f, -0.25f), danger);
    for (int r = 0; r < 2; r++) {
        float w = 0.24f - 0.06f * (1 - r), x = p.x + 3 + 0.09f * r; int i = (int)(x / w); float gx = std::fmod(x, w) - w * 0.5f, off = 0.05f * h2(i, r) - 0.025f; V3 tc = mix(r ? hx(0x5a9a62) : hx(0x86c48a), hx(0x8a5a3c), danger * 0.5f);
        fill(c, std::max(std::fabs(gx - off) - 0.022f - 0.01f * r, -(p.y + 0.4f)), tc);
        V2 k{gx - off, p.y - 0.5f - 0.08f * h2(i, r + 4)}; fill(c, std::min({len(k) - 0.13f, len(k - V2{0.08f, -0.05f}) - 0.09f, len(k - V2{-0.08f, -0.04f}) - 0.09f}), tc);
    }
    for (int k = 0; k < 3; k++) { V2 a{-0.35f + 0.35f * k, 1.0f}; V2 q = rot(p - a, 0.35f); fill(c, std::fabs(q.x) - 0.04f, hx(0xfffbd0), 0.13f * (1 - danger)); }
    if (p.y > 0.55f) for (int k = -1; k <= 1; k += 2) for (int i = 0; i < 6; i++) { V2 q = rot(p - V2{k * 0.6f, 0.98f}, -k * (-0.1f - 0.27f * i) + 0.03f * (float)std::sin(t * 1.2 + i)); q.x *= -k; ink(c, ell(q, {0.22f, 0}, {0.2f, 0.035f}), i % 2 ? hx(0x2f8a4a) : hx(0x3fa85a), 0.003f); fill(c, sdSeg(q, {0.04f, 0}, {0.4f, 0}) - 0.002f, hx(0x246a3a)); }
    ink(c, p.y - (-0.24f + 0.012f * std::sin(p.x * 8 + 1)), mix(hx(0x7ac45a), hx(0xa88a4a), danger));
    float w = 0.05f, x = p.x + 3; int i = (int)(x / w); float gx = std::fmod(x, w) - w * 0.5f; if (p.y > -0.3f && p.y < -0.18f) for (int k = -1; k <= 1; k++) if (h2(i, 9) > 0.45f) fill(c, sdSeg(V2{gx, p.y}, {0, -0.25f}, {k * 0.013f, -0.215f}) - 0.0028f, mix(hx(0x4f9a42), hx(0x7a6a32), danger));
}
