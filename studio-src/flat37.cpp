// s37 "Samundar ka paani khaara kyun hai?" - flat explainer. Character: Lehru (a little wave).
#include "flat.hpp"
#include "timeline37.hpp"
#include "reel37.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 GRASS2 = hx(0x8fcf6a), WAVE = hx(0x2f9be0), WAVEL = hx(0x7cc8f5), ROCK = hx(0x8d8f9c), ROCKD = hx(0x6c6e7a), MNT = hx(0x9a8f86),
                SANDC = hx(0xf0d9a0), PAN = hx(0xf6d6e0), PAN2 = hx(0xd6eef8);
static Face wf(double t, bool happy = false) {
    Face f; f.sep = 0.042f; f.er = 0.021f; f.ey = 0.012f; f.my = -0.035f; f.mw = 0.022f; f.happy = happy;
    f.blink = std::fmod(t, 3.3) < 0.12 ? (float)std::sin(PI * std::fmod(t, 3.3) / 0.12) : 0.f;
    return f;
}
static float ell(V2 v, V2 cc, V2 r) { V2 d{(v.x - cc.x) / r.x, (v.y - cc.y) / r.y}; return (len(d) - 1) * std::min(r.x, r.y); }
// Lehru: a blue wave with a curling crest
static void lehru(V3& c, V2 p, V2 o, float s, double t, const Face& f) {
    V2 q = (p - o) * (1.f / s);
    if (len(q) > 0.4f) return;
    float sw = 0.01f * (float)std::sin(t * 2.5);
    float d = std::min(ell(q, {0, -0.03f}, {0.17f, 0.15f}), len(q - V2{0.05f + sw, 0.11f}) - 0.1f);
    d = std::max(d, -(len(q - V2{0.17f + sw, 0.06f}) - 0.055f));
    ink(c, d * s, WAVE);
    if (d < 0) fill(c, std::max(d + 0.035f, q.y - 0.06f) * s, WAVEL, 0.5f);
    for (int k = 0; k < 5; k++) { V2 fc = V2{0.05f + sw, 0.11f} + rot(V2{0, 0.1f}, 0.9f - 0.45f * k); ink(c, (len(q - fc) - 0.028f) * s, WHT, 0.003f); }
    face(c, (q - V2{-0.03f, -0.04f}) * (0.1f / 0.12f), s * 0.12f / 0.1f, f);
}
static void salt(V3& c, V2 p, V2 ctr, float r, float a = 1) {
    if (a <= 0 || std::fabs(p.x - ctr.x) > r * 2 || std::fabs(p.y - ctr.y) > r * 2) return;
    V3 c0 = c; ink(c, rbox(p, ctr, {r, r}, r * 0.25f), WHT, 0.0025f); c = mix(c0, c, a);
}
static void rain(V3& c, V2 p, double t, float top, float bot, float a) {
    if (a <= 0 || p.y > top || p.y < bot) return;
    float cx = std::floor(p.x / 0.035f), fx = p.x / 0.035f - cx;
    float u = (float)std::fmod(p.y * 2.5 + t * 3.5 + rnd((uint32_t)(cx + 100), 3) * 7, 1.0);
    if (u < 0.12f) fill(c, (std::fabs(fx - 0.5f) * 0.035f - 0.0025f), hx(0xcfe8ff), a * 0.9f);
}
static V2 riverAt(float u) {
    static const V2 R[6] = {{-0.32f, 0.3f}, {-0.2f, 0.16f}, {0.05f, 0.1f}, {0.12f, -0.04f}, {-0.02f, -0.15f}, {0.06f, -0.3f}};
    float x = clampf(u, 0, 0.999f) * 5; int i = (int)x; float f = x - i;
    return R[i] + (R[i + 1] - R[i]) * f;
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c = vgrad(p, hx(0x6fb8f0), hx(0xe0f2ff));
    switch (s.sc) {
    case 0: {
        sun(c, p, {-0.32f, 0.4f}, 0.06f, t);
        fill(c, sdCloud(p, {0.3f, 0.42f}, 0.045f), WHT);
        float in = SP(0.0, 0.8, t);
        Face f = wf(t); f.open = t > PH[0][1] && t < PH[0][1] + 1.3; f.look = {0.4f, 0.5f};
        lehru(c, p, {-0.02f, 0.02f + 0.015f * (float)std::sin(t * 2)}, 1.6f * (0.85f + 0.15f * in), t, f);
        sea(c, p, -0.17f, t);
        ground(c, p, -0.42f, SANDC);
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.32f, 0.3f}) - 0.075f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.32f, 0.305f}, qp, BLUE); }
        break; }
    case 1: {  // rain washes a little salt off the rocks
        c = vgrad(p, hx(0x5d6f88), hx(0xb9c6d6));
        fill(c, sdCloud(p, {-0.15f, 0.38f}, 0.09f), hx(0x8a95a8));
        fill(c, sdCloud(p, {0.2f, 0.4f}, 0.08f), hx(0x9aa4b6));
        rain(c, p, t, 0.32f, -0.4f, 1);
        hills(c, p, -0.3f, LAND);
        V2 r1[6] = {{-0.36f, -0.36f}, {-0.3f, -0.12f}, {-0.12f, -0.03f}, {0.08f, -0.08f}, {0.16f, -0.25f}, {0.12f, -0.38f}};
        V2 r2[5] = {{0.05f, -0.38f}, {0.12f, -0.2f}, {0.3f, -0.15f}, {0.42f, -0.28f}, {0.38f, -0.4f}};
        float rk = std::min(sdPoly(r1, 6, p), sdPoly(r2, 5, p)) - 0.012f;
        ink(c, rk, ROCK);
        if (rk < 0) fill(c, std::fabs(std::fmod(p.x * 3 + p.y * 7 + 10.f, 1.f) - 0.5f) - 0.03f, ROCKD, 0.5f);
        float a = E(PH[1][1] - 0.3, PH[1][1] + 0.5, t);
        for (int k = 0; k < 10; k++) {  // salt grains carried off with the run-off
            float u = (float)std::fmod(t * 0.35 + k * 0.1, 1.0);
            V2 sp{-0.28f + 0.05f * k, -0.06f - 0.34f * u};
            salt(c, p, sp + V2{0.03f * u * (k % 2 ? 1.f : -1.f), 0}, 0.011f, a * (1 - sstep(0.8f, 1.f, u)));
        }
        ground(c, p, -0.42f, hx(0x6f7a5a));
        tag(c, p, rl::T_SALT, {0.33f, -0.05f}, SP(PH[1][1], 0.5, t), CREAM, INK);
        break; }
    case 2: {  // rivers carry the salt to the sea
        fill(c, p.y - 0.28f, LAND);
        V2 m[3] = {{-0.62f, 0.27f}, {-0.3f, 0.48f}, {0.05f, 0.27f}};
        ink(c, sdPoly(m, 3, p), MNT);
        V2 sn[3] = {{-0.39f, 0.425f}, {-0.3f, 0.48f}, {-0.21f, 0.425f}};
        fill(c, sdPoly(sn, 3, p), WHT);
        fill(c, p.y - 0.28f, LAND);
        float dr = 1e9f;
        for (int i = 0; i < 40; i++) dr = std::min(dr, sdSeg(p, riverAt(i / 40.f), riverAt((i + 1) / 40.f)));
        float wdt = 0.018f + 0.02f * sstep(0.3f, -0.3f, p.y);
        ink(c, dr - wdt, hx(0x4aa8e8));
        sea(c, p, -0.28f, t);
        ground(c, p, -0.44f, SANDC);
        for (int k = 0; k < 9; k++) {
            float u = (float)std::fmod(t * 0.18 + k / 9.0, 1.0);
            salt(c, p, riverAt(u) + V2{0.008f * (float)std::sin(k * 3.f), 0}, 0.011f, 1 - sstep(0.9f, 1.f, u));
        }
        tag(c, p, rl::T_RIVER, {0.32f, 0.12f}, SP(V[2] + 0.4, 0.5, t), CREAM, INK);
        tag(c, p, rl::T_SEA, {-0.3f, -0.36f}, SP(PH[2][1], 0.5, t), CREAM, INK);
        break; }
    case 3: {  // the sun lifts the water as vapour; the salt stays behind
        Face sf; sf.happy = true;
        sun(c, p, {0.32f, 0.38f}, 0.08f, t, &sf);
        float cl = E(V[3] + 1.0, PH[3][1] + 1.0, t);
        if (cl > 0) fill(c, sdCloud(p, {-0.25f, 0.4f}, 0.07f * cl), WHT);
        for (int k = 0; k < 6; k++) {
            float x0 = -0.42f + 0.16f * k;
            float u = (float)std::fmod((p.y + 0.0f) * 1.6f - t * 0.6 + k * 0.3 + 100.0, 1.0);
            if (p.y > -0.02f && p.y < 0.32f)
                fill(c, std::fabs(p.x - x0 - 0.02f * std::sin(p.y * 30 - (float)t * 3)) - 0.006f, WHT, 0.65f * sstep(0.f, 0.5f, u) * (1 - sstep(0.15f, 0.32f, p.y)) * E(V[3] + 0.3, V[3] + 1, t));
        }
        sea(c, p, -0.02f, t);
        float a = E(V[3], PH[3][1] + 0.5, t);
        for (int k = 0; k < 18; k++) {
            V2 sp{-0.45f + 0.053f * k, -0.12f - 0.22f * (float)rnd(k, 5) + 0.01f * (float)std::sin(t * 2 + k)};
            salt(c, p, sp, 0.011f, a > k / 18.f ? 1.f : 0.f);
        }
        ground(c, p, -0.44f, SANDC);
        tag(c, p, rl::T_VAPOR, {-0.05f, 0.25f}, SP(V[3] + 0.8, 0.5, t), CREAM, INK);
        tag(c, p, rl::T_SALT, {0.28f, -0.38f}, SP(PH[3][1], 0.5, t), CREAM, INK);
        break; }
    case 4: {  // millions of years later: salty!
        sea(c, p, -0.2f, t);
        ground(c, p, -0.44f, SANDC);
        V2 jc{0.22f, -0.07f};
        float gl = rbox(p, jc, {0.15f, 0.24f}, 0.03f);
        float lv = jc.y + 0.12f;
        if (gl < 0 && p.y < lv) c = mix(c, hx(0x3d9be0), 0.75f);
        float pile = E(V[4] + 0.3, V[5] - 0.3, t);
        if (gl < 0) fill(c, p.y - (jc.y - 0.24f + 0.03f + 0.12f * pile * (1 - 3 * (p.x - jc.x) * (p.x - jc.x) / 0.0225f * 0.3f)), WHT);
        for (int k = 0; k < 14; k++) {
            float u = (float)std::fmod(t * 0.3 + rnd(k, 11), 1.0);
            V2 sp{jc.x - 0.11f + 0.22f * (float)rnd(k, 9), lv - 0.3f * u};
            if (k < 4 + (int)(10 * pile)) salt(c, p, sp, 0.009f);
        }
        ink(c, std::fabs(gl) - 0.006f, hx(0xdff4ff), 0.003f);
        fill(c, std::max(std::fabs(p.x - (jc.x - 0.1f)) - 0.01f, std::fabs(p.y - jc.y - 0.05f) - 0.1f), WHT, 0.4f);
        Face f = wf(t); f.open = true; f.sad = false; f.look = {0.5f, 0};
        lehru(c, p, {-0.24f, 0.0f + 0.015f * (float)std::sin(t * 2)}, 1.0f, t, f);
        tag(c, p, rl::T_YEARS, {-0.24f, -0.27f}, SP(V[4] + 0.3, 0.5, t), CREAM, INK);
        break; }
    case 5: {  // salt pans of Gujarat
        sunburst(c, p, {0, 0.25f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.55f, 1.2f, hx(0xfff0a0));
        sea(c, p, 0.12f, t);
        fill(c, p.y - (0.06f + 0.01f * std::sin(p.x * 9)), SANDC);
        for (int r = 0; r < 2; r++) for (int k = 0; k < 3; k++) {
            V2 pc{-0.36f + 0.36f * k, -0.02f - 0.17f * r};
            float d = rbox(p, pc, {0.16f, 0.065f}, 0.01f);
            ink(c, d, (k + r) % 2 ? PAN : PAN2, 0.003f);
            if (d < 0) fill(c, std::fabs(std::fmod(p.x * 8 + 10.f, 1.f) - 0.5f) - 0.02f, WHT, 0.25f);
        }
        for (int k = 0; k < 4; k++) {
            V2 h{-0.4f + 0.27f * k, -0.38f};
            float sh = SP(SC[5] + 0.3 + 0.2 * k, 0.6, t);
            if (sh > 0.02f) ink(c, std::max(ell(p, h, {0.1f, 0.09f * sh}), h.y - p.y), WHT, 0.003f);
        }
        ground(c, p, -0.45f, hx(0xdcbf7c));
        Face f = wf(t, t < rl::QT);
        lehru(c, p, {0.3f, 0.2f + 0.01f * (float)std::sin(t * 2)}, 0.6f, t, f);
        tag(c, p, rl::T_GUJ, {-0.25f, 0.2f}, SP(SC[5] + 0.6, 0.5, t), CREAM, INK);
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out37/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
