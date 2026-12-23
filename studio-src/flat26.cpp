// s26 "Machhar kuch logon ko zyaada kyun kaat-te hain?" - flat explainer. Character: Minnie (a mosquito).
#include "flat.hpp"
#include "timeline26.hpp"
#include "reel26.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static V2 mul(V2 a, V2 b) { return {a.x * b.x, a.y * b.y}; }
static const V3 BODY = hx(0x5b5f7a), SKIN = hx(0xf2c29a), HAIR = hx(0x3b2a20);
static Face mq(double t, bool happy = false) {
    Face f; f.sep = 0.03f; f.er = 0.016f; f.ey = 0.005f; f.my = -0.022f; f.mw = 0.012f; f.happy = happy;
    f.blink = std::fmod(t, 2.7) < 0.12 ? (float)std::sin(PI * std::fmod(t, 2.7) / 0.12) : 0.f;
    return f;
}
// mosquito facing left (dir = -1) or right (dir = 1); female has a pink bow, male fluffy antennae
static void machhar(V3& c, V2 p, V2 ctr, float s, double t, Face f, float dir = -1, bool male = false) {
    V2 q = (p - ctr) * (1.f / s); q.x *= -dir;  // local: facing left
    if (len(q) > 0.4f) return;
    float flap = (float)std::sin(t * 60) * 0.5f + 0.5f;
    for (int k = 0; k < 2; k++) {  // wings
        V2 w = rot(q - V2{0.06f, 0.06f}, -0.5f - 0.5f * flap - 0.3f * k);
        float d = (len(mul(w, V2{1.f, 2.4f}) - V2{0, 0.12f}) - 0.12f) * 0.45f;
        fill(c, d * s, hx(0xdff2ff), 0.55f);
        fill(c, (std::fabs(d) - 0.002f) * s, INK, 0.5f);
    }
    for (int k = 0; k < 3; k++) {  // legs
        V2 a{-0.03f + 0.04f * k, -0.03f}, m = a + V2{-0.05f + 0.03f * k, -0.08f}, b = m + V2{-0.03f + 0.04f * k, -0.07f};
        fill(c, std::min(sdSeg(q, a, m), sdSeg(q, m, b)) * s - 0.003f, INK);
    }
    // abdomen with stripes
    V2 ab = rot(q - V2{0.13f, -0.01f}, 0.25f);
    float da = (len(mul(ab, V2{1.f, 2.2f})) - 0.1f) * 0.6f;
    ink(c, da * s, BODY, 0.003f);
    if (da < 0) for (int k = 0; k < 3; k++) fill(c, (std::fabs(ab.x - 0.035f * (k - 1)) - 0.008f) * s, WHT, 0.8f);
    // head + proboscis
    fill(c, sdSeg(q, {-0.07f, 0.0f}, {-0.2f, -0.03f}) * s - 0.004f, INK);
    float dh = len(q) - 0.075f;
    ink(c, dh * s, BODY);
    for (int k = 0; k < 2; k++) {
        V2 a{-0.02f + 0.04f * k, 0.065f}, b = a + V2{-0.04f, 0.07f};
        fill(c, sdSeg(q, a, b) * s - (male ? 0.006f : 0.003f), INK);
        if (male) for (int j = 0; j < 4; j++) fill(c, sdSeg(q, a + (b - a) * (0.25f * j), a + (b - a) * (0.25f * j) + V2{-0.02f, 0.0f}) * s - 0.002f, INK);
    }
    if (!male) {  // pink bow
        V2 bw = q - V2{0.03f, 0.075f};
        float db = std::min(len(mul(bw - V2{-0.022f, 0}, V2{1.f, 1.6f})) - 0.022f, len(mul(bw - V2{0.022f, 0}, V2{1.f, 1.6f})) - 0.022f);
        ink(c, db * s, hx(0xff7ab8), 0.003f);
        fill(c, (len(bw) - 0.01f) * s, hx(0xd4468a));
    }
    if (dh < 0.01f) { V2 fq = q; fq.x *= -1; face(c, fq * (0.1f / 0.075f) * (1 / 1.f), s * 0.75f, f); }
}
static void kid(V3& c, V2 p, V2 o, float s, V3 shirt, Face f, float sweat = 0, double t = 0) {
    V2 q = (p - o) * (1.f / s);
    if (len(q) > 0.5f) return;
    ink(c, rbox(q, {0, -0.17f}, {0.08f, 0.1f}, 0.035f) * s, shirt);
    ink(c, (len(q) - 0.085f) * s, SKIN);
    fill(c, std::max(len(q - V2{0, 0.03f}) - 0.085f, -(q.y - 0.045f)) * s, HAIR);
    face(c, q, s, f);
    if (sweat > 0) for (int k = 0; k < 3; k++) {
        float u = (float)std::fmod(t * 0.7 + k / 3.0, 1.0);
        V2 d{-0.1f + 0.1f * k, 0.06f - 0.1f * u};
        ink(c, sdDrop(q, d, 0.014f) * s, hx(0x8fd3ff), 0.002f, sweat * (1 - u));
    }
}
static Face kf(bool happy, bool open = false) {
    Face f; f.sep = 0.032f; f.er = 0.012f; f.ey = -0.005f; f.my = -0.035f; f.mw = 0.014f; f.happy = happy; f.open = open; f.cheek = 1;
    return f;
}
static void heatWaves(V3& c, V2 p, V2 o, float s, double t, float al) {
    for (int k = -1; k <= 1; k++) {
        float x0 = o.x + 0.06f * k * s;
        if (std::fabs(p.x - x0) > 0.03f || p.y < o.y || p.y > o.y + 0.2f * s) continue;
        float w = x0 + 0.012f * std::sin((p.y - (float)t * 0.2f) * 60.f);
        fill(c, std::fabs(p.x - w) - 0.004f, hx(0xff8a4a), al * (1 - (p.y - o.y) / (0.2f * s)));
    }
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c = vgrad(p, hx(0x1b2246), hx(0x3a4677));
    switch (s.sc) {
    case 0: {
        stars(c, p, {0, 0}, 0.4f, 0, (float)t);
        // window with moon
        ink(c, rbox(p, {0.3f, 0.32f}, {0.12f, 0.12f}, 0.01f), hx(0x0e1430), 0.006f);
        moonPhase(c, p, {0.3f, 0.32f}, 0.05f, 0.6f);
        fill(c, std::min(std::fabs(p.x - 0.3f), std::fabs(p.y - 0.32f)) - 0.006f, INK, sdBox(p - V2{0.3f, 0.32f}, {0.12f, 0.12f}) < 0 ? 1.f : 0.f);
        float in = (float)spring(-0.2, 0.9, t);
        V2 m{0.15f * (float)std::sin(t * 1.3), 0.05f + 0.06f * (float)std::sin(t * 2.1)};
        Face f = mq(t); f.open = t > PH[0][1] && t < PH[0][1] + 1.2;
        machhar(c, p, m, 1.4f * (0.9f + 0.1f * in), t, f, std::cos(t * 1.3) > 0 ? 1.f : -1.f);
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{-0.28f, 0.28f}) - 0.075f * qp, WHT, 0.003f); text(c, p, rl::QM, {-0.28f, 0.285f}, qp, RED); }
        break; }
    case 1: {  // only the female bites
        c = vgrad(p, hx(0x3f7a5a), hx(0xbfe6c8));
        ground(c, p, -0.38f, hx(0x3e9c52));
        float mp = SP(V[1] + 0.2, 0.6, t), np = SP(PH[1][1] + 0.4, 0.6, t);
        if (mp > 0) { Face f = mq(t); f.happy = true; machhar(c, p, {-0.22f, -0.02f + 0.02f * (float)std::sin(t * 3)}, 1.3f * mp, t, f, 1, false); tag(c, p, rl::T_F, {-0.22f, -0.22f}, mp, hx(0xffb3d6), INK); }
        if (np > 0) {
            Face f = mq(t); f.happy = true; machhar(c, p, {0.24f, -0.02f + 0.02f * (float)std::sin(t * 3 + 1)}, 1.3f * np, t, f, -1, true);
            tag(c, p, rl::T_M, {0.24f, -0.22f}, np, CREAM, INK);
            V2 fl{0.24f, -0.33f};  // flower he sips
            for (int k = 0; k < 5; k++) ink(c, len(p - (fl + rot(V2{0, 0.03f}, k * 1.2566f))) - 0.02f, hx(0xffd24a), 0.002f);
            fill(c, len(p - fl) - 0.015f, hx(0xff7a3a));
        }
        break; }
    case 2: {  // sniffing CO2 from far
        Face kfc = kf(true); kfc.blink = 1;
        V2 ko{-0.3f, -0.15f};
        ink(c, rbox(p, ko + V2{0.12f, -0.1f}, {0.25f, 0.04f}, 0.02f), hx(0x7b88c9));
        kid(c, p, ko, 1.2f, hx(0x3f8fd8), kfc);
        for (int i = 0; i < 10; i++) {
            float u = (float)std::fmod((t - V[2]) * 0.25 + i / 10.0, 1.0);
            if (t < V[2]) break;
            V2 o = ko + V2{0.1f + 0.6f * u, 0.05f + 0.25f * u + 0.03f * std::sin(u * 12 + i)};
            ink(c, len(p - o) - 0.03f, hx(0xc9cdd8), 0.003f, 1 - sstep(0.8f, 1.f, u));
            text(c, p, rl::T_CO2, o, 0.65f, INK, 1 - sstep(0.8f, 1.f, u));
        }
        Face f = mq(t); f.happy = true;
        float u = E(V[2] + 0.5, SC[3] - 0.3, t);
        V2 m{0.38f - 0.3f * u, 0.32f - 0.15f * u + 0.02f * (float)std::sin(t * 4)};
        machhar(c, p, m, 1.0f, t, f, -1);
        tag(c, p, rl::T_SNIFF, m + V2{0, 0.12f}, SP(V[2] + 0.6, 0.5, t), CREAM, INK);
        break; }
    case 3: {  // heat and sweat call them
        V2 h{-0.22f, -0.12f}, cl{0.24f, -0.12f};
        heatWaves(c, p, h + V2{0, 0.12f}, 1.0f, t, SP(V[3] + 0.3, 0.6, t));
        kid(c, p, h, 1.1f, hx(0xe5484d), kf(false, true), SP(V[3] + 0.5, 0.6, t), t);
        kid(c, p, cl, 1.1f, hx(0x6cc4ff), kf(true));
        tag(c, p, rl::T_HOT, h + V2{0, -0.33f}, 1, hx(0xff9a6a), INK);
        tag(c, p, rl::T_COOL, cl + V2{0, -0.33f}, 1, hx(0xbfe6ff), INK);
        for (int i = 0; i < 3; i++) {
            float a = (float)t * 2 + i * 2.1f;
            V2 m = h + V2{std::cos(a) * 0.17f, 0.28f + std::sin(a) * 0.06f};
            machhar(c, p, m, 0.6f, t + i, mq(t + i, true), std::sin(a) > 0 ? 1.f : -1.f);
        }
        break; }
    case 4: {  // the hot sweaty kid becomes the target
        V2 h{0.0f, -0.12f};
        heatWaves(c, p, h + V2{0, 0.12f}, 1.3f, t, 0.9f);
        Face k = kf(false, true); k.look = {std::sin((float)t * 6), 0.3f};
        kid(c, p, h, 1.4f, hx(0xe5484d), k, 1, t);
        for (int i = 0; i < 6; i++) {
            float a = (float)t * (1.5f + 0.2f * i) + i * 1.05f;
            float r = 0.27f + 0.04f * (i % 3);
            V2 m = h + V2{std::cos(a) * r, 0.12f + std::sin(a) * r * 0.75f};
            machhar(c, p, m, 0.6f, t + i, mq(t + i, true), std::sin(a) > 0 ? 1.f : -1.f);
        }
        break; }
    case 5: {  // under a mosquito net
        sunburst(c, p, {0, 0.0f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.5f, 1.2f, hx(0x8ea6ff));
        V2 ko{0.0f, -0.2f};
        ink(c, rbox(p, ko + V2{0, -0.1f}, {0.25f, 0.04f}, 0.02f), hx(0x7b88c9));
        Face kk = kf(true); kk.blink = 1;
        kid(c, p, ko, 1.2f, hx(0x3f8fd8), kk);
        float net = sdBox(p - (ko + V2{0, -0.04f}), {0.3f, 0.3f});
        float np = SP(SC[5] + 0.2, 0.7, t);
        if (np > 0 && net < 0) {
            float g = std::min(std::fabs(std::fmod(p.x * 40 + 100, 1.f) - 0.5f), std::fabs(std::fmod(p.y * 40 + 100, 1.f) - 0.5f));
            c = mix(c, WHT, 0.18f * np + 0.25f * np * (1 - sstep(0.f, 0.08f, g)));
        }
        if (np > 0) fill(c, std::fabs(net) - 0.004f, WHT, np);
        float bx = (float)std::fmod((t - SC[5]) * 0.9, 1.0);
        V2 m{0.42f - 0.1f * std::sin(bx * (float)PI), 0.25f + 0.05f * std::sin((float)t * 3)};
        Face f = mq(t); f.happy = false; f.open = true;
        machhar(c, p, m, 0.9f, t, f, -1);
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out26/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
