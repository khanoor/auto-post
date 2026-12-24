// s31 "Haathi paani kaise peeta hai?" - flat explainer. Character: Gajju (an elephant).
#include "flat.hpp"
#include "timeline31.hpp"
#include "reel31.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 ELE = hx(0x9aa3b8), ELED = hx(0x7d869c), EAR = hx(0xf0a8b0), WATER = hx(0x4fb3ff);
static Face gf(double t, bool happy = false) {
    Face f; f.sep = 0.0f; f.er = 0.016f; f.ey = 0.0f; f.my = -0.03f; f.mw = 0.0f; f.happy = happy; f.cheek = 1;
    f.blink = std::fmod(t, 3.4) < 0.12 ? (float)std::sin(PI * std::fmod(t, 3.4) / 0.12) : 0.f;
    return f;
}
static V2 mul(V2 a, V2 b) { return {a.x * b.x, a.y * b.y}; }
// trunk polyline from `a`: starting angle a0, total curl; returns tip; `fillw` 0..1 water level from the tip
struct Trunk { V2 pts[13]; };
static Trunk trunkPts(V2 a, float L, float a0, float curl) {
    Trunk T; T.pts[0] = a; float ang = a0;
    for (int i = 1; i <= 12; i++) { ang = a0 + curl * (i / 12.f); T.pts[i] = T.pts[i - 1] + V2{std::cos(ang), std::sin(ang)} * (L / 12.f); }
    return T;
}
static void trunk(V3& c, V2 p, const Trunk& T, float s, float water) {
    for (int pass = 0; pass < 2; pass++)
        for (int i = 0; i < 12; i++) {
            float w = (0.038f - 0.016f * i / 12.f) * s;
            float d = sdSeg(p, T.pts[i], T.pts[i + 1]) - w;
            if (pass == 0) ink(c, d, ELE, 0.004f);
            else {
                if ((12 - i) / 12.f <= water) fill(c, d + w * 0.45f, WATER, 0.85f);
                if (i % 2 == 0) fill(c, std::fabs(d + w * 0.5f) - 0.0015f, ELED, 0.35f);
            }
        }
}
// Gajju facing right; trunk params given; returns mouth point
static V2 gajju(V3& c, V2 p, V2 o, float s, double t, const Face& f, float a0, float curl, float water, float earFlap = 0) {
    V2 head = o + V2{0.2f * s, 0.12f * s};
    V2 mouth = head + V2{0.05f * s, -0.08f * s};
    if (len(p - o) < 0.8f * s) {
        ink(c, len(mul(p - (o + V2{-0.22f * s, 0.07f * s}), V2{1, 1})) - 0.012f * s, ELE, 0.003f);  // tail tip
        fill(c, sdSeg(p, o + V2{-0.2f * s, 0.06f * s}, o + V2{-0.25f * s, -0.04f * s}) - 0.006f * s, ELED);
        for (int k = 0; k < 4; k++) {
            float lx = -0.15f + 0.09f * k + (k >= 2 ? 0.05f : 0.f);
            V3 lc = k % 2 ? ELED : ELE;
            ink(c, rbox(p, o + V2{lx * s, -0.17f * s}, V2{0.04f, 0.09f} * s, 0.02f * s), lc, 0.004f);
            fill(c, sdBox(p - (o + V2{lx * s, -0.25f * s}), V2{0.035f, 0.008f} * s), WHT, 0.8f);
        }
        ink(c, len(mul(p - o, V2{0.75f, 1.f})) - 0.16f * s, ELE);
        V2 ec = head + V2{-0.12f * s, 0.01f * s};
        V2 q = rot(p - ec, 0.15f * earFlap);
        ink(c, len(mul(q, V2{1.f, 0.8f})) - 0.11f * s, ELE, 0.004f);
        fill(c, len(mul(q + V2{0.015f * s, 0}, V2{1.f, 0.8f})) - 0.078f * s, EAR, 0.9f);
        ink(c, len(p - head) - 0.12f * s, ELE);
    }
    Trunk T = trunkPts(head + V2{0.09f * s, -0.03f * s}, 0.34f * s, a0, curl);
    trunk(c, p, T, s, water);
    if (len(p - head) < 0.25f * s) {
        fill(c, sdSeg(p, mouth + V2{0.0f, 0.0f}, mouth + V2{0.06f * s, -0.04f * s}) - 0.012f * s, WHT);  // tusk
        face(c, (p - (head + V2{0.05f * s, 0.03f * s})) * (1.f / s), s, f);
    }
    return mouth;
}
static void pond(V3& c, V2 p, V2 o, float w, double t) {
    float d = len(mul(p - o, V2{1.f, 3.5f})) - w;
    ink(c, d, WATER, 0.004f);
    if (d < 0) fill(c, std::fabs(std::sin((p.x - o.x) * 40 + (float)t * 2) * 0.02f + (p.y - o.y)) - 0.003f, hx(0xa8dcff), 0.6f);
}
static void drop(V3& c, V2 p, V2 o, float r, float al = 1) { ink(c, sdDrop(p, o, r), WATER, 0.002f, al); }
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c = vgrad(p, hx(0x62b0f0), hx(0xffe9b8));
    hills(c, p, -0.2f, hx(0x9ad07a));
    ground(c, p, -0.3f, hx(0xd8b46a));
    switch (s.sc) {
    case 0: {
        pond(c, p, {0.3f, -0.38f}, 0.18f, t);
        float in = (float)spring(-0.2, 0.9, t);
        Face f = gf(t); f.open = t > PH[0][1] && t < PH[0][1] + 1.2;
        gajju(c, p, {-0.12f, -0.07f}, 1.3f * (0.9f + 0.1f * in), t, f, -0.6f, -0.6f + 0.2f * (float)std::sin(t * 2), 0, (float)std::sin(t * 3));
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.33f, 0.28f}) - 0.075f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.33f, 0.285f}, qp, BLUE); }
        break; }
    case 1: {  // the trunk is a pipe, not a straw to drink from
        Face f = gf(t, true);
        gajju(c, p, {-0.18f, -0.07f}, 1.2f, t, f, -0.2f, -0.3f, 0, (float)std::sin(t * 3));
        float pp = SP(V[1] + 0.6, 0.6, t);
        if (pp > 0) {  // a pipe drawn alongside
            V2 a{0.12f, 0.33f}, b{0.42f, 0.33f};
            ink(c, sdSeg(p, a, b) - 0.03f * pp, hx(0x8fa0b8), 0.004f);
            ink(c, rbox(p, a, V2{0.015f, 0.045f} * pp, 0.008f), hx(0x6b7a90), 0.003f);
            ink(c, rbox(p, b, V2{0.015f, 0.045f} * pp, 0.008f), hx(0x6b7a90), 0.003f);
            tag(c, p, rl::T_PIPE, {0.27f, 0.42f}, pp, CREAM, INK);
            float u = (float)std::fmod(t * 0.8, 1.0);
            drop(c, p, a + (b - a) * u, 0.012f);
        }
        break; }
    case 2: {  // suck up ~8 litres
        pond(c, p, {0.26f, -0.37f}, 0.2f, t);
        float sip = E(V[2] + 0.5, SC[3] - 0.5, t);
        Face f = gf(t); f.happy = sip > 0.5f;
        float a0 = -1.1f, cu = -0.2f * E(V[2], V[2] + 0.6, t);
        gajju(c, p, {-0.18f, -0.04f}, 1.2f, t, f, a0, cu, sip, 0);
        for (int k = 0; k < 8; k++) {  // 8 one-litre bottles filling in
            float b = SP(V[2] + 0.6 + 0.45 * k, 0.4, t);
            if (b <= 0) continue;
            V2 o{-0.38f + 0.075f * k, 0.3f};
            ink(c, rbox(p, o, V2{0.022f, 0.05f} * b, 0.01f), hx(0xe8f6ff), 0.003f);
            fill(c, rbox(p, o + V2{0, -0.01f}, V2{0.016f, 0.036f} * b, 0.006f), WATER);
            ink(c, rbox(p, o + V2{0, 0.058f * b}, V2{0.01f, 0.01f} * b, 0.003f), hx(0x3f8fd8), 0.002f);
        }
        tag(c, p, rl::T_8L, {0.07f, 0.4f}, SP(V[2] + 1.3, 0.5, t), YEL, INK);
        break; }
    case 3: {  // curl to the mouth and pour
        float cu = E(V[3], V[3] + 1.0, t);
        float pour = E(V[3] + 1.0, V[3] + 2.6, t);
        Face f = gf(t, pour > 0.6f); f.open = pour > 0 && pour < 0.6f;
        V2 m = gajju(c, p, {-0.1f, -0.04f}, 1.3f, t, f, -0.4f - 1.0f * cu, -0.6f - 2.9f * cu, 1 - pour, (float)std::sin(t * 4) * pour);
        if (pour > 0 && pour < 1) for (int i = 0; i < 6; i++) {
            float u = (float)std::fmod(t * 3 + i / 6.0, 1.0);
            drop(c, p, m + V2{0.08f - 0.07f * u, 0.04f - 0.03f * u + 0.02f * std::sin(i * 2.f)}, 0.01f, 1 - u);
        }
        tag(c, p, rl::T_GULP, m + V2{0.32f, 0.08f}, SP(V[3] + 1.2, 0.5, t), CREAM, BLUE);
        break; }
    case 4: {  // 100-200 litres a day = 10-20 buckets
        Face f = gf(t, true);
        gajju(c, p, {-0.25f, -0.06f}, 1.0f, t, f, -0.3f, -0.4f + 0.2f * (float)std::sin(t * 2), 0, (float)std::sin(t * 2));
        for (int k = 0; k < 20; k++) {
            float b = SP(V[4] + 0.4 + 0.12 * k, 0.35, t);
            if (b <= 0) continue;
            V2 o{0.09f + 0.085f * (k % 5), 0.3f - 0.095f * (k / 5)};
            V2 q = (p - o) * (1.f / b);
            float d = std::max(std::fabs(q.x) - (0.028f - (0.022f - q.y) * 0.15f), std::fabs(q.y) - 0.03f) * b;
            ink(c, d, k < 10 ? hx(0xd9473c) : hx(0xf39a2b), 0.003f);
            fill(c, std::max(d + 0.006f, q.y - 0.022f), WATER);
            fill(c, std::fabs(len(q - V2{0, 0.03f}) - 0.032f) * b - 0.002f, INK, q.y > 0.03f ? 1.f : 0.f);
        }
        break; }
    case 5: {  // shower
        c = vgrad(p, hx(0x62b0f0), hx(0xffe9b8));
        sunburst(c, p, {0, 0.05f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.6f, 1.2f, hx(0xfff0a0));
        hills(c, p, -0.2f, hx(0x9ad07a)); ground(c, p, -0.3f, hx(0xd8b46a));
        Face f = gf(t, true);
        float up = E(SC[5], SC[5] + 0.6, t);
        gajju(c, p, {-0.05f, -0.06f}, 1.25f, t, f, -0.3f + 1.9f * up, -0.3f + 0.9f * up, 0, (float)std::sin(t * 4));
        if (up > 0.9f) for (int i = 0; i < 18; i++) {  // fountain arcing back over the elephant
            float u = (float)std::fmod(t * 0.9 + i / 18.0, 1.0);
            V2 tip{0.33f, 0.28f};
            V2 o = tip + V2{-0.55f * u + 0.03f * std::sin(i * 3.f), 0.12f * u - 0.5f * u * u};
            drop(c, p, o, 0.012f, 1 - sstep(0.8f, 1.f, u));
        }
        tag(c, p, rl::T_SPLASH, {-0.33f, 0.3f}, SP(SC[5] + 0.6, 0.5, t), CREAM, BLUE);
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out31/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
