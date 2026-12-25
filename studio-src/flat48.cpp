// s48 "Saanp jeebh kyun nikaalta hai?" - story reel. The whole jungle thinks Sarpu the snake is teasing them with his tongue. Only Chinki,
// a little mouse, asks him. He is smelling: the tongue brings scent to a special organ, the two tips tell the side. He smells smoke and saves all.
#include "story.hpp"
#include "timeline48.hpp"
#include "reel48.hpp"
using namespace tl;
static St prep(int f) { return prepStory(f, SC, END); }
static const V3 SNK = hx(0x57b84a), SNKD = hx(0x35863a), SNKB = hx(0xf3e7a4), TNG = hx(0xe8344e), MOUTH = hx(0x8a2438), MOUS = hx(0xa9a6b8), EARP = hx(0xf5a9b8), MONK = hx(0x8a5432), MONF = hx(0xf0c79a), FROGC = hx(0x7ccf4a), SCN = hx(0xc58cf0), ORGC = hx(0x8a4fe0);

static void tongue(V3& c, V2 q, float s, V2 a, V2 dir, float L, double t) {  // forked tongue from a along dir, L = length
    if (L < 0.01f) return;
    V2 n{-dir.y, dir.x}; float wv = 0.012f * (float)std::sin(t * 22); V2 m = a + dir * (L * 0.62f) + n * wv; V2 e1 = m + (dir * 0.8f + n * 0.55f) * (L * 0.42f), e2 = m + (dir * 0.8f - n * 0.55f) * (L * 0.42f);
    ink(c, (std::min({sdSeg(q, a, m) - 0.009f, sdSeg(q, m, e1) - 0.0062f, sdSeg(q, m, e2) - 0.0062f})) * s, TNG, 0.0028f);
}
static float flick(double t, float sp = 1.6f) { float x = (float)std::fmod(t * sp, 1.0); return sstep(0.f, 0.18f, x) * (1 - sstep(0.5f, 0.68f, x)); }
static void sarpu(V3& c, V2 p, V2 o, float s, double t, Face f, float tg, bool garland = false, float lean = 0) {  // coiled, facing us; feet line at o
    V2 q = (p - o) * (1.f / s);
    if (std::fabs(q.x) > 0.42f || q.y < -0.05f || q.y > 0.72f) return;
    shadow(c, q, {0, 0.01f}, 0.3f);
    ink(c, (sdSeg(q, {0.2f, 0.05f}, {0.34f, 0.03f}) - 0.026f + 0.12f * std::max(0.f, q.x - 0.24f)) * s, SNK, 0.0035f);
    for (int k = 0; k < 3; k++) {
        V2 cc{0.012f * (k % 2 ? 1 : -1), 0.075f + 0.088f * k}; V2 r{0.25f - 0.05f * k, 0.078f - 0.006f * k}; float d = ell(q, cc, r); ink(c, d * s, SNK, 0.004f);
        for (int j = -3; j <= 3; j++) { V2 m = cc + V2{j * r.x * 0.29f, 0.012f - 0.004f * j * j}; fill(c, std::max(d + 0.008f, std::fabs(q.x - m.x) * 0.8f + std::fabs(q.y - m.y) - 0.024f) * s, SNKD); }
    }
    float sw = 0.02f * (float)std::sin(t * 1.9) + lean; auto N = [&](float u) { return V2{sw * u * u + 0.03f * std::sin(u * 3.0f) * (1 - u), 0.28f + 0.24f * u}; };
    float d = 1e9f; for (int i = 0; i < 8; i++) d = std::min(d, sdSeg(q, N(i / 8.f), N((i + 1) / 8.f)) - 0.06f + 0.012f * (i / 8.f));
    ink(c, d * s, SNK, 0.004f);
    float u = clampf((q.y - 0.28f) / 0.24f, 0, 1); V2 nc = N(u); float bl = std::max(d + 0.006f, std::fabs(q.x - nc.x) - 0.031f);
    fill(c, bl * s, SNKB); if (std::fabs(std::fmod(q.y + 1.f, 0.028f) - 0.014f) < 0.0022f) fill(c, bl * s, hx(0xcdb868));
    if (garland) for (int i = 0; i < 9; i++) { float a = -2.75f + 0.29f * i * 0.95f; V2 m = V2{sw * 0.5f, 0.45f} + V2{std::cos(a) * 0.09f, std::sin(a) * 0.12f}; ink(c, (len(q - m) - 0.0215f) * s, i % 2 ? hx(0xff9a2a) : hx(0xffd23e), 0.0025f); }
    V2 h = N(1) + V2{0, 0.04f};
    ink(c, std::min(ell(q, h, {0.122f, 0.092f}), ell(q, h + V2{0, 0.03f}, {0.1f, 0.082f})) * s, SNK, 0.004f);
    for (int k = -1; k <= 1; k++) fill(c, (std::fabs(q.x - h.x - k * 0.034f) * 0.8f + std::fabs(q.y - h.y - 0.083f + 0.012f * k * k) - 0.015f) * s, SNKD);
    for (int k = -1; k <= 1; k += 2) fill(c, (len(q - h - V2{k * 0.012f, -0.014f}) - 0.0035f) * s, SNKD);
    f.sep = 0.054f; f.er = 0.027f; f.ey = 0.028f; f.my = -0.035f; f.mw = 0.026f; f.blink = blinkAt(t, 0.5);
    face(c, q - h, s, f);
    tongue(c, q, s, h + V2{0, -0.056f}, {0, -1}, 0.13f * tg, t);
}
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
static void nose(V3& c, V2 p, V2 o, float s) { if (s <= 0.01f) return; V2 q = (p - o) * (1 / s); ink(c, smin(sdSeg(q, {0, 0.05f}, {0.0f, 0.0f}) - 0.02f, std::min({len(q - V2{0, -0.02f}) - 0.032f, len(q - V2{-0.032f, -0.03f}) - 0.018f, len(q - V2{0.032f, -0.03f}) - 0.018f}), 0.015f) * s, SKIN, 0.003f); for (int k = -1; k <= 1; k += 2) fill(c, ell(q, {k * 0.02f, -0.043f}, {0.008f, 0.005f}) * s, INK); }
static void drawScene(V3& c, V2 p, const St& s) {
    double t = s.t;
    switch (s.sc) {
    case 0: {
        jungle(c, p, t); Face m; m.sad = true; m.look = {0.8f, 0.2f}; bandar(c, p, {-0.4f, -0.36f}, 0.9f, t, m, {0.11f, 0.24f + 0.02f * (float)std::sin(t * 8)}, {-0.09f, 0.12f});
        Face g; g.sad = true; g.look = {-0.9f, 0.4f}; mendhak(c, p, {0.4f, -0.36f}, 0.95f, t, g);
        float tg = t > rl::TONG - 0.2 ? flick(t - rl::TONG + 0.2, 1.3f) : 0.f; Face f; f.look = {(float)std::sin(t * 1.5) * 0.7f, 0.1f}; f.happy = t > rl::TONG && t < rl::REALLY; 
        sarpu(c, p, {0, -0.43f}, 1.22f, t, f, tg * 1.2f);
        Face k; k.look = {0.6f, 0.9f}; chinki(c, p, {-0.21f, -0.47f}, 0.7f, t, k, {0.05f, 0.05f}, {-0.05f, 0.05f});
        for (int i = 0; i < 2; i++) { V2 o{i ? 0.4f : -0.4f, i ? 0.02f : 0.15f}; float a = E(0.8, 1.1, t) * (0.8f + 0.2f * (float)std::sin(t * 9)); for (int j = 0; j < 4; j++) { V2 d = rot(V2{1, 0}, j * 1.571f + 0.785f); fill(c, std::fabs(len(p - o - d * 0.043f * a) - 0.024f * a) - 0.0055f * a + (dot(p - o, d) > 0.043f * a ? 1.f : 0.f), RED, a); } }
        text(c, p, rl::QM, {0.24f, 0.36f}, SP(rl::REALLY, 0.5, t) * 1.4f, RED);
        break; }
    case 1: {  // two complaints
        bool fr = t > rl::FROG - 0.15; float sl = E(rl::FROG - 0.3, rl::FROG + 0.05, t); V2 q = p + V2{1.15f * sl, 0};
        jungle(c, p, t); { V2 k = p; float r = std::fabs(std::fmod(std::atan2(k.y - 0.05f, k.x) / (float)PI * 9 + 18.f, 1.f) - 0.5f); fill(c, r < 0.25f ? -1.f : 1.f, fr ? hx(0xffe0a0) : hx(0xffb0a0), 0.45f * sstep(0.12f, 0.5f, len(p))); }
        if (q.x < 0.6f) { Face m; m.open = talk(t, rl::RUDE, rl::FROG - 0.2); m.sad = !m.open; m.look = {0.4f, 0}; bandar(c, q, {0, -0.47f}, 1.55f, t, m, {0.15f, 0.36f + 0.03f * (float)std::sin(t * 11)}, {-0.12f, 0.13f}); say(c, q, rl::T_RUDE, {0.04f, 0.4f}, {0.03f, 0.2f}, SP(rl::RUDE, 0.5, t) * 1.1f); }
        V2 q2 = q - V2{1.15f, 0}; if (q2.x > -0.6f) { Face g; g.open = talk(t, rl::EAT, V[1] + D[1]); g.sad = !g.open; g.look = {(float)std::sin(t * 9), 0.2f}; mendhak(c, q2, {0.008f * (float)std::sin(t * 40), -0.4f}, 2.3f, t, g); say(c, q2, rl::T_EAT, {0, 0.32f}, {0.02f, 0.12f}, SP(rl::EAT - 0.1, 0.5, t) * 1.05f); }
        break; }
    case 2: {  // Chinki dares to ask
        jungle(c, p, t); float in = E(V[2], V[2] + 1.6, t); Face f; f.look = {-0.8f, -0.8f}; sarpu(c, p, {0.21f, -0.44f}, 1.25f, t, f, flick(t, 0.9f), false, -0.03f);
        Face m; m.sad = true; m.look = {0.8f, 0}; bandar(c, p, {-0.5f, -0.3f}, 0.6f, t, m, {0.08f, 0.12f}, {-0.08f, 0.12f}); 
        Face k; k.look = {0.7f, 0.9f}; k.open = talk(t, rl::ASKS, V[2] + D[2]); float hop = 0.02f * std::fabs((float)std::sin(t * 9)) * (in < 1 ? 1 : 0);
        chinki(c, p, {-0.62f + 0.38f * in, -0.46f + hop}, 1.22f, t, k, V2{0.055f, 0.055f} * (1 - E(rl::ASKS - 0.3, rl::ASKS, t)) + V2{0.1f, 0.15f} * E(rl::ASKS - 0.3, rl::ASKS, t), {-0.055f, 0.055f});
        float b = SP(rl::ASKS, 0.5, t); bubble(c, p, {-0.24f, 0.17f}, {0.18f, 0.1f}, {-0.23f, -0.08f}, b); if (b > 0) { tongue(c, p - V2{-0.31f, 0.225f}, 1, {0, 0}, {0, -1}, 0.115f * b, 0); text(c, p, rl::QM, {-0.17f, 0.175f}, b, RED); }
        break; }
    case 3: {  // I am smelling!
        jungle(c, p, t); float a = E(rl::SMELL - 0.2, rl::SMELL + 0.3, t); sunburst(c, p, {0.0f, 0.15f}, (float)t * 0.3f, 0.6f * a, 0.9f, hx(0xfff6c0));
        for (int k = 0; k < 16; k++) { float u = (float)std::fmod(t * 0.35 + rnd(k, 2), 1.0); V2 e{0.05f, 0.03f}; V2 st{k % 2 ? 0.62f : -0.62f, -0.1f + 0.55f * (float)rnd(k, 3)}; V2 m = st + (e - st) * u + V2{0, 0.03f * std::sin(u * 12 + k)}; fill(c, len(p - m) - 0.0125f, k % 3 ? SCN : hx(0xffa04a), a * std::sin(u * (float)PI)); }
        Face f; f.open = talk(t, V[3] + 0.2, rl::SMELL - 0.1); f.happy = t > rl::SMELL + 0.4; f.look = {-0.6f, -0.5f}; sarpu(c, p, {0.05f, -0.46f}, 1.2f, t, f, t > rl::SMELL ? flick(t - rl::SMELL, 1.5f) * 1.25f : 0.f);
        Face k; k.look = {0.6f, 1}; k.open = t > rl::SMELL + 0.4; chinki(c, p, {-0.36f, -0.47f}, 0.95f, t, k, {0.06f, 0.05f}, {-0.06f, 0.05f});
        say(c, p, rl::T_NO, {-0.14f, 0.47f}, {0.02f, 0.35f}, SP(rl::NOTT, 0.5, t) * (1 - E(rl::SMELL - 0.2, rl::SMELL, t)));
        float b = SP(rl::SMELL, 0.5, t); say(c, p, rl::T_SMELL, {-0.08f, 0.47f}, {0.04f, 0.35f}, b * 1.1f, hx(0xfff0b0)); nose(c, p, {0.4f, 0.38f}, b * 1.25f);
        break; }
    case 4: {  // head in profile, cut open
        c = vgrad(p, hx(0xcdeec8), hx(0x7cc48a), 0.8f, -0.5f); V2 o{-0.14f, 0.06f}; float in = E(rl::INSIDE - 0.1, rl::INSIDE + 0.5, t);
        float neck = sdSeg(p, {-0.27f, -0.02f}, {-0.6f, -0.32f}) - 0.12f, up = ell(p, o + V2{0, 0.045f}, {0.34f, 0.2f}), lo = ell(p, o + V2{-0.03f, -0.075f}, {0.29f, 0.1f});
        ink(c, std::min({smin(up, neck, 0.06f), lo}), SNK, 0.0045f); fill(c, std::max(lo + 0.006f, p.y - (o.y - 0.1f)), SNKB);
        for (int k = 0; k < 6; k++) fill(c, std::fabs(p.x + 0.36f - 0.075f * k + 0.3f) * 0.8f + std::fabs(p.y - 0.2f + 0.06f * (k - 3.4f) * (k - 3.4f) * 0.22f) - 0.028f + (k < 2 ? 1.f : 0.f), SNKD);
        float mo = std::max(ell(p, o + V2{0.09f, -0.05f}, {0.265f, 0.072f}), -(p.x + 0.36f)); ink(c, mo, MOUTH, 0.0035f); fill(c, std::max(mo + 0.004f, -(p.y - (o.y - 0.01f) + 0.12f * sq((p.x - o.x - 0.05f) * 2.5f)) + 0.012f), hx(0xc4566a));
        V2 og{0.0f, o.y + 0.07f}; float gl = E(rl::KNOW - 0.4, rl::KNOW, t) * (0.7f + 0.3f * (float)std::sin(t * 10)); glow(c, p, og, 0.2f, hx(0xffe45a), gl);
        ink(c, ell(p, og, {0.045f, 0.03f}), mix(hx(0x7ac070), ORGC, 0.3f + 0.7f * in), 0.0035f); for (int k = -1; k <= 1; k += 2) fill(c, sdSeg(p, og + V2{k * 0.018f, -0.02f}, og + V2{k * 0.02f, -0.055f}) - 0.006f, mix(hx(0x7ac070), ORGC, in));
        V2 ey{0.055f, o.y + 0.135f}; Face e_; ink(c, len(p - ey) - 0.052f, hx(0xffe45a), 0.0035f); float bk = blinkAt(t); fill(c, ell(p, ey + V2{0.006f, -0.002f}, {0.013f, 0.036f * std::max(0.1f, 1 - bk)}), INK); fill(c, len(p - ey - V2{-0.012f, 0.018f}) - 0.009f, WHT); fill(c, len(p - V2{0.175f, o.y + 0.04f}) - 0.007f, SNKD); (void)e_;
        double cyc = std::fmod(t - V[4], 1.7) / 1.7; float ext = t < rl::INSIDE ? sstep(0.05f, 0.35f, (float)cyc) * (1 - sstep(0.62f, 0.85f, (float)cyc)) : (1 - E(rl::INSIDE - 0.1, rl::INSIDE + 0.5, t));
        V2 rt{-0.17f, o.y - 0.055f}; float lift = in * E(rl::INSIDE + 0.5, rl::INSIDE + 0.9, t); V2 tip = V2{0.05f + 0.36f * ext, o.y - 0.05f + 0.03f * ext * (float)std::sin(t * 18)} * (1 - lift) + V2{0.0f, og.y - 0.06f} * lift, md = (rt + tip) * 0.5f + V2{0, -0.015f}; V2 fw = lift > 0.5f ? V2{0.25f, 1} : V2{1, 0};
        float td = std::min(sdSeg(p, rt, md), sdSeg(p, md, tip)) - 0.0125f; V2 pn{-fw.y, fw.x}; float fl = 0.055f * (1 - 0.55f * lift); td = std::min({td, sdSeg(p, tip, tip + (fw * 0.85f + pn * 0.5f) * fl) - 0.0085f, sdSeg(p, tip, tip + (fw * 0.85f - pn * 0.5f) * fl) - 0.0085f}); ink(c, td, TNG, 0.003f);
        for (int k = 0; k < 22; k++) { V2 m{0.24f + 0.32f * (float)rnd(k, 2) + 0.02f * (float)std::sin(t + k), -0.17f + 0.42f * (float)rnd(k, 3) + 0.02f * (float)std::cos(t * 1.3 + k * 2)}; ink(c, len(p - m) - 0.0125f, k % 3 ? SCN : hx(0xffa04a), 0.002f, 1 - 0.5f * in); }
        for (int k = 0; k < 4; k++) { V2 m = tip + V2{0.02f - 0.013f * k, 0.014f * (k % 2 ? 1 : -1)}; if (cyc > 0.35 || t > rl::INSIDE) ink(c, len(p - m) - 0.011f, k % 2 ? SCN : hx(0xffa04a), 0.002f, 1 - E(rl::KNOW + 0.2, rl::KNOW + 0.6, t)); }
        tag(c, p, rl::T_PART, {0.38f, -0.24f}, SP(rl::CATCH + 0.4, 0.5, t) * 1.05f, SCN, INK);
        float a = SP(rl::INSIDE + 0.6, 0.5, t); if (a > 0) fill(c, sdSeg(p, {-0.3f, 0.36f}, og + V2{-0.03f, 0.03f}) - 0.0035f, INK); tag(c, p, rl::T_ORGAN, {-0.32f, 0.37f}, a * 1.1f, ORGC, WHT);
        float kn = SP(rl::KNOW, 0.6, t); if (kn > 0) { V2 bo{0.27f, 0.37f}; think(c, p, bo, 0.095f, {0.08f, 0.27f}, kn); for (int k = 0; k < 6; k++) { V2 q = rot(p - bo - V2{0, -0.012f}, k * 1.0472f); ink(c, ell(q, {0, 0.036f}, {0.018f, 0.027f}) , hx(0xf0609a), 0.0025f, kn); } ink(c, len(p - bo - V2{0, -0.012f}) - 0.018f, YEL, 0.0025f, kn); }
        break; }
    case 5: {  // from above: two tips, two sides
        c = vgrad(p, hx(0x9ad47a), hx(0x6ab85a), 0.8f, -0.5f); for (int k = 0; k < 30; k++) { V2 m{(float)rnd(k, 2) * 1.2f - 0.6f, (float)rnd(k, 3) * 1.6f - 0.9f}; fill(c, std::min(sdSeg(p, m, m + V2{0.012f, 0.025f}), sdSeg(p, m, m + V2{-0.012f, 0.025f})) - 0.003f, hx(0x55a048)); }
        float go = E(rl::WAY, V[5] + D[5], t), an = -0.42f * go; V2 pv{0, -0.3f}; V2 q = rot(p - pv, -an) + pv;
        fill(c, std::max(std::fabs(p.x - 0.0f) - 0.003f, std::fabs(p.y - 0.17f) - 0.19f) + (std::fmod(p.y * 16 + 20.f, 1.f) < 0.5f ? 0.f : 1.f), WHT, 0.7f * (1 - go));
        for (int k = 0; k < 28; k++) { bool R = k > 3; V2 m = R ? V2{0.1f + 0.4f * (float)rnd(k, 4), -0.02f + 0.38f * (float)rnd(k, 5)} : V2{-0.42f + 0.1f * k, 0.06f + 0.22f * (float)rnd(k, 5)}; m = m + V2{0.012f * (float)std::sin(t * 2 + k), 0.012f * (float)std::cos(t * 1.7 + k)}; float a = E(SC[5] + 0.05 * k, SC[5] + 0.3 + 0.05 * k, t); if (a > 0.02f) ink(c, len(p - m) - 0.0145f * a, SCN, 0.0025f); }
        auto BP = [&](float u) { return pv + V2{0.05f * std::sin(u * 7 + (float)t * 2) * u, 0.06f - 0.76f * u}; }; float bd = 1e9f; for (int i = 0; i < 14; i++) bd = std::min(bd, sdSeg(p, BP(i / 14.f), BP((i + 1) / 14.f)) - 0.085f); ink(c, bd, SNK, 0.0045f);
        for (int i = 1; i < 7; i++) { V2 b = BP(i / 7.f); fill(c, std::max(bd + 0.008f, std::fabs(p.x - b.x) + std::fabs(p.y - b.y) - 0.045f), SNKD); }
        float L = 0.15f + 0.06f * flick(t, 1.4f), hd = smin(ell(q, {0, -0.2f}, {0.135f, 0.13f}), ell(q, {0, -0.1f}, {0.08f, 0.1f}), 0.05f);
        V2 a{0, -0.02f}, m{0, -0.02f + L * 0.7f}; float wv = 0.01f * (float)std::sin(t * 20); V2 e1 = m + V2{-0.085f + wv, 0.11f}, e2 = m + V2{0.085f + wv, 0.11f};
        ink(c, std::min({sdSeg(q, a, m) - 0.0145f, sdSeg(q, m, e1) - 0.01f, sdSeg(q, m, e2) - 0.01f}), TNG, 0.0035f); float rg = E(rl::SIDE, rl::SIDE + 0.3, t) * (0.6f + 0.4f * (float)std::sin(t * 12)); glow(c, q, e2, 0.1f, hx(0xfff27a), rg);
        ink(c, hd, SNK, 0.0045f); fill(c, std::fabs(q.x) * 0.9f + std::fabs(q.y + 0.25f) - 0.05f, SNKD); for (int k = -1; k <= 1; k += 2) { ink(c, len(q - V2{k * 0.088f, -0.15f}) - 0.034f, WHT, 0.0035f); fill(c, len(q - V2{k * 0.088f + 0.012f * go, -0.138f}) - 0.018f, INK); fill(c, len(q - V2{k * 0.022f, -0.03f}) - 0.006f, SNKD); }
        tag(c, p, rl::T_LESS, {-0.34f, 0.4f}, SP(rl::SIDE - 0.4, 0.5, t) * 1.05f, CREAM, INK); tag(c, p, rl::T_MORE, {0.32f, 0.44f}, SP(rl::SIDE, 0.5, t) * 1.1f, SCN, INK);
        if (go > 0) arrow(c, p, {0.2f, -0.2f}, V2{0.2f, -0.2f} + V2{0.26f, 0.12f} * go, 0.015f, YEL); tag(c, p, rl::T_WAY, {0.4f, -0.22f}, SP(rl::WAY + 0.2, 0.5, t) * 1.15f, GRN, WHT);
        break; }
    case 6: {  // smoke! run!
        float dg = E(rl::SHOUT - 0.3, rl::SHOUT + 0.5, t) * (1 - 0.75f * E(rl::SAFE - 0.3, rl::SAFE, t)), run = (float)std::max(0.0, t - rl::SMOKE - 0.7), safe = E(rl::SAFE - 0.25, rl::SAFE - 0.05, t);
        jungle(c, p, t, dg); if (safe < 0.5f) {
            glow(c, p, {0.62f, -0.1f}, 0.75f, hx(0xff6a1a), 0.8f * dg);
            for (int k = 0; k < 3; k++) if (dg > 0.2f) flame(c, p, {0.4f + 0.09f * k, -0.25f}, (0.15f + 0.05f * k) * dg, t, k * 2.f);
            for (int k = 0; k < 16; k++) { float u = (float)std::fmod(t * 0.33 + k / 16.0, 1.0); float a = E(V[6] + 0.3, rl::SHOUT, t); V2 m{0.6f - 0.62f * u, 0.0f + 0.35f * u + 0.09f * (float)std::sin(k * 2.4f)}; ink(c, sdCloud(p, m, 0.035f + 0.05f * u), mix(hx(0x5a5660), hx(0x9a96a0), u), 0.0025f, a * (1 - u) * 0.9f); }
            float x = -0.55f * run * run * 0.55f; float hp = run > 0 ? 1.f : 0.f; Face f; f.open = t > rl::SHOUT; f.look = {0.9f, 0.1f};
            Face m; m.open = t > rl::SHOUT + 0.4; m.look = {0.8f, 0.2f};
            bandar(c, p, {-0.4f + x, -0.36f + 0.05f * hp * std::fabs((float)std::sin(t * 11))}, 0.85f, t, m, t > rl::SHOUT ? V2{0.12f, 0.38f} : V2{0.09f, 0.12f}, t > rl::SHOUT ? V2{-0.12f, 0.38f} : V2{-0.09f, 0.12f});
            mendhak(c, p, {0.29f + x * 1.5f, -0.42f + 0.13f * hp * std::fabs((float)std::sin(t * 7))}, 0.8f, t, m);
            sarpu(c, p, {-0.05f + x * 0.8f, -0.45f}, 1.12f, t, f, t < rl::SHOUT ? 1.25f * flick(t - V[6], 1.3f) : 0.f, false, t > rl::SHOUT ? 0.0f : 0.03f);
            chinki(c, p, {-0.25f + x * 1.3f, -0.475f + 0.05f * hp * std::fabs((float)std::sin(t * 13))}, 0.72f, t, m, {0.06f, 0.05f}, {-0.06f, 0.05f}, hp > 0 ? -1.f : 1.f);
            say(c, p, rl::T_RUN, {-0.12f + 0.6f * x, 0.42f}, {-0.05f + 0.8f * x, 0.29f}, SP(rl::SHOUT, 0.4, t) * (1 + 0.04f * (float)std::sin(t * 28)), RED, WHT);
        } else {
            sea(c, p, -0.3f, t); ink(c, ell(p, {0, -0.36f}, {0.5f, 0.09f}), hx(0x7ac45a), 0.004f); Face h; h.happy = true;
            bandar(c, p, {-0.36f, -0.37f}, 0.85f, t, h, {0.13f, 0.38f}, {-0.13f, 0.38f}); mendhak(c, p, {0.36f, -0.38f}, 0.85f, t, h); sarpu(c, p, {0.02f, -0.42f}, 1.12f, t, h, 0); chinki(c, p, {-0.19f, -0.43f}, 0.72f, t, h, {0.09f, 0.16f}, {-0.09f, 0.16f});
            say(c, p, rl::T_SAFE, {-0.02f, 0.43f}, {0.02f, 0.31f}, SP(rl::SAFE, 0.4, t) * 1.1f);
        }
        break; }
    case 7: {  // hero
        jungle(c, p, t); sunburst(c, p, {0, 0.1f}, (float)t * 0.3f, 0.65f, 1.2f, hx(0xfff6b0)); Face h; h.happy = true;
        for (int k = 0; k < 26; k++) { float u = (float)std::fmod(t * 0.28 + rnd(k, 1), 1.0); V2 m{-0.55f + 1.1f * (float)rnd(k, 2) + 0.03f * (float)std::sin(t * 3 + k), 0.75f - 1.15f * u}; V2 q = rot(p - m, (float)t * 3 + k); static const V3 CF[4] = {hx(0xf0609a), hx(0xffc62e), hx(0x4aa8ee), hx(0xff8a3c)}; fill(c, sdBox(q, V2{0.011f, 0.0065f}), CF[k % 4]); }
        float j = 0.05f * std::fabs((float)std::sin(t * 5)), j2 = 0.05f * std::fabs((float)std::sin(t * 5 + 1.2));
        ink(c, rbox(p, {0, -0.42f}, {0.3f, 0.05f}, 0.012f), WOOD, 0.004f); fill(c, std::max(rbox(p, {0, -0.42f}, {0.3f, 0.05f}, 0.012f), std::fabs(p.y + 0.42f) - 0.002f), WOODD);
        bandar(c, p, {-0.42f, -0.44f + j}, 0.95f, t, h, {0.13f, 0.38f}, {-0.13f, 0.38f}); 
        Face f = h; f.happy = std::fmod(t, 2.4) < 1.6; sarpu(c, p, {0.02f, -0.37f}, 1.2f, t, f, f.happy ? 0.f : flick(t, 1.3f) * 1.2f, true); mendhak(c, p, {0.42f, -0.44f + j2}, 1.0f, t, h); chinki(c, p, {-0.22f, -0.37f + j2 * 0.6f}, 0.75f, t, h, {0.09f, 0.16f}, {-0.09f, 0.16f});
        say(c, p, rl::T_HERO, {0.31f, 0.3f}, {0.13f, 0.17f}, SP(V[7] + 0.8, 0.5, t) * (1 - E(rl::FEAR + 0.0, rl::FEAR + 0.2, t)) * 1.1f, YEL);
        break; }
    }
}
static V3 pixel(const St& s, float x, float y) {
    V2 P{x, y}; float z = 1 + 0.07f * s.push; V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c; drawScene(c, p, s); finishLook(c, P, s.t);
    drawUI(c, P, s.t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out48/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
