// s27 "Hawaai jahaaz kaise udta hai?" - flat explainer. Character: Udaan (a little plane).
#include "flat.hpp"
#include "timeline27.hpp"
#include "reel27.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 HULL = hx(0xf4f6fb), STRIPE = hx(0x2f7de1), WING = hx(0xc9d3e6);
static Face pf(double t, bool happy = false) {
    Face f; f.sep = 0.032f; f.er = 0.016f; f.ey = 0.01f; f.my = -0.03f; f.mw = 0.016f; f.happy = happy;
    f.blink = std::fmod(t, 3.0) < 0.12 ? (float)std::sin(PI * std::fmod(t, 3.0) / 0.12) : 0.f;
    return f;
}
// side view plane facing right, pitch in radians
static void udaan(V3& c, V2 p, V2 ctr, float s, float pitch, double t, Face f) {
    V2 q = rot(p - ctr, -pitch) * (1.f / s);
    if (len(q) > 0.5f) return;
    // far wing (behind)
    ink(c, rbox(rot(q - V2{-0.02f, 0.03f}, 0.3f), {0, 0}, {0.07f, 0.02f}, 0.02f) * s, WING * 0.85f, 0.003f);
    // tail fin
    float tf = std::max(std::max(-(q.y - 0.0f), q.x + 0.3f - (q.y) * 0.6f - 0.0f), -(q.x + 0.33f) + 0.0f);
    tf = std::max(sdSeg(q, {-0.3f, 0.02f}, {-0.36f, 0.14f}) - 0.035f, -q.y);
    ink(c, tf * s, STRIPE);
    // body
    float db = rbox(q, {0, 0}, {0.3f, 0.06f}, 0.06f);
    ink(c, db * s, HULL);
    if (db < 0) {
        fill(c, (std::fabs(q.y + 0.02f) - 0.008f) * s, STRIPE);
        for (int k = 0; k < 5; k++) fill(c, (len(q - V2{-0.2f + 0.065f * k, 0.022f}) - 0.012f) * s, hx(0x7fb7f0));
    }
    // near wing
    ink(c, rbox(rot(q - V2{0.0f, -0.035f}, -0.25f), {0, 0}, {0.1f, 0.022f}, 0.022f) * s, WING, 0.003f);
    // nose face
    face(c, (q - V2{0.22f, 0.0f}), s, f);
}
// cambered wing section: leading edge at x = -0.3, trailing at 0.3 (local units)
static float hTop(float x) { float u = (x + 0.3f) / 0.6f; if (u < 0 || u > 1) return 0; return 0.16f * std::sqrt(u) * (1 - u) * 1.6f; }
static float sdAirfoil(V2 q) {
    float u = (q.x + 0.3f) / 0.6f;
    if (u < -0.05f || u > 1.05f) return 1;
    float top = hTop(q.x);
    return std::max(std::max(q.y - top, -q.y - 0.006f), std::max(-0.3f - q.x, q.x - 0.3f)) * 0.7f;
}
static float streamY(float x, float o, float down) {
    float a = o > 0 ? hTop(x) * 1.15f / (1 + o * 5) : 0.f;
    float w = x > 0.3f ? -(x - 0.3f) * 0.35f * down / (1 + std::fabs(o) * 3) : 0.f;
    return o + a + w;
}
static void airflow(V3& c, V2 p, V2 ctr, float tilt, double t, float down, float al) {
    V2 q = rot(p - ctr, -tilt);
    for (int i = 0; i < 7; i++) {
        float o = -0.15f + 0.055f * i;
        if (std::fabs(o) < 0.03f) continue;
        float y = streamY(q.x, o + (o > 0 ? 0.03f : -0.01f), down);
        float d = std::fabs(q.y - y);
        float dash = std::fmod(q.x * 6 - (float)t * 2.5f + 10, 1.f);
        if (d < 0.01f && dash < 0.6f && q.x > -0.55f && q.x < 0.6f) fill(c, d - 0.005f, WHT, al);
    }
}
static void cloud(V3& c, V2 p, V2 o, float w, float al = 1) { ink(c, sdCloud(p, o, w), WHT, 0.003f, al); }
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c = vgrad(p, hx(0x3f86e0), hx(0xbfe2ff));
    switch (s.sc) {
    case 0: {
        for (int i = 0; i < 4; i++) cloud(c, p, {(float)std::fmod(0.7 + i * 0.45 - t * 0.12, 1.6) - 0.8f, -0.3f + 0.22f * i}, 0.05f + 0.01f * i);
        float in = (float)spring(-0.2, 0.9, t);
        Face f = pf(t); f.open = t > PH[0][1] && t < PH[0][1] + 1.2; f.look = {0.5f, 0.5f};
        udaan(c, p, {0, 0.02f + 0.02f * (float)std::sin(t * 2)}, 1.05f * (0.9f + 0.1f * in), 0.05f * (float)std::sin(t * 1.5), t, f);
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.3f, 0.28f}) - 0.075f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.3f, 0.285f}, qp, BLUE); }
        break; }
    case 1: {  // the wing's shape
        V2 wc{0, 0.02f};
        float g = SP(V[1] + 0.2, 0.7, t);
        V2 q = (p - wc) * (1.f / std::max(0.05f, g));
        ink(c, sdAirfoil(q) * g, hx(0xd6deec), 0.005f);
        float a1 = SP(PH[1][1], 0.5, t), a2 = SP(PH[1][1] + 0.5, 0.5, t);
        if (a1 > 0) { fill(c, std::fabs(len(p - V2{-0.08f, 0.04f}) - 0.12f) - 0.004f, YEL, a1 * (p.y > 0.08f ? 1.f : 0.f));
            tag(c, p, rl::T_UP, {-0.05f, 0.21f}, a1, YEL, INK); }
        if (a2 > 0) { fill(c, std::fabs(p.y - (wc.y - 0.02f)) - 0.004f, hx(0xff8a4a), a2 * (std::fabs(p.x) < 0.3f ? 1.f : 0.f));
            tag(c, p, rl::T_FLAT, {0, -0.1f}, a2, hx(0xffc19a), INK); }
        break; }
    case 2: {  // air over and under
        V2 wc{0, 0.02f};
        airflow(c, p, wc, -0.08f, t, 0.3f, E(V[2], V[2] + 0.6, t));
        ink(c, sdAirfoil(rot(p - wc, 0.08f)), hx(0xd6deec), 0.005f);
        for (int i = 0; i < 3; i++) fill(c, sdSeg(p, {-0.55f, -0.22f + 0.04f * i}, {-0.42f, -0.22f + 0.04f * i}) - 0.004f, WHT, 0.6f);
        Face f = pf(t, true);
        udaan(c, p, {0.3f, 0.32f}, 0.45f, 0, t, f);
        break; }
    case 3: {  // push air down -> air pushes up = LIFT
        V2 wc{0, 0.0f};
        float dn = E(V[3] + 0.3, V[3] + 1.5, t);
        airflow(c, p, wc, -0.12f, t, 1.0f + dn, 1);
        float up = SP(PH[3][1], 0.8, t);
        V2 wpos = wc + V2{0, 0.06f * up};
        ink(c, sdAirfoil(rot(p - wpos, 0.12f)), hx(0xd6deec), 0.005f);
        for (int i = 0; i < 3; i++) {
            float g = E(V[3] + 0.6 + 0.2 * i, V[3] + 1.2 + 0.2 * i, t);
            V2 a{0.34f + 0.07f * i, -0.06f - 0.02f * i};
            arrow(c, p, a, a + V2{0.02f, -0.2f} * std::max(0.05f, g), 0.011f, hx(0x2f7de1), g > 0 ? 1.f : 0.f);
        }
        tag(c, p, rl::T_DOWN, {0.42f, -0.29f}, SP(V[3] + 1.0, 0.5, t), CREAM, BLUE);
        if (up > 0) {
            arrow(c, p, wpos + V2{-0.02f, 0.08f}, wpos + V2{-0.02f, 0.08f + 0.2f * up}, 0.014f, YEL, 1);
            float lp = SP(PH[3][2] + 0.6, 0.6, t);
            if (lp > 0) { sunburst(c, p, wpos + V2{-0.02f, 0.36f}, (float)t, 0.4f * lp, 0.15f); tag(c, p, rl::T_LIFT, wpos + V2{-0.02f, 0.36f}, lp, YEL, INK); }
        }
        break; }
    case 4: {  // runway take-off
        float tt = (float)(t - SC[4]), lift = (float)E(PH[4][1], SC[5] - 0.2, t);
        float spd = std::min(250.f, tt / (float)(PH[4][1] - SC[4]) * 250.f);
        for (int i = 0; i < 3; i++) cloud(c, p, {(float)std::fmod(0.8 + i * 0.6 - tt * (0.05 + spd / 1500.f), 1.8) - 0.9f, 0.1f + 0.12f * i}, 0.05f);
        hills(c, p, -0.22f, hx(0x6fcf7a));
        fill(c, p.y + 0.3f, hx(0x5c6270));
        for (int k = 0; k < 8; k++) {
            float x0 = (float)std::fmod(k * 0.25 - tt * spd / 300.0 + 20, 2.0) - 1.0f;
            fill(c, sdBox(p - V2{x0, -0.37f}, {0.05f, 0.006f}), WHT);
        }
        fill(c, p.y + 0.45f, hx(0x3e9c52));
        Face f = pf(t, lift > 0.3f); f.open = lift <= 0.3f && tt > 0.5f;
        V2 pc{-0.05f, -0.24f + 0.42f * lift * lift};
        if (lift <= 0.01f) pc.y += 0.004f * (float)std::sin(t * 40);
        udaan(c, p, pc, 0.9f, 0.3f * std::min(1.f, lift * 3), t, f);
        // speedometer
        V2 g{0.3f, 0.3f};
        ink(c, len(p - g) - 0.09f, hx(0x1f2a44), 0.004f);
        float ang = 2.4f - spd / 250.f * 2.4f;
        fill(c, sdSeg(p, g, g + V2{std::cos(ang), std::sin(ang)} * 0.07f) - 0.006f, spd >= 250 ? hx(0x5dffa0) : RED);
        tag(c, p, rl::T_KMH, g + V2{0, -0.13f}, 1, CREAM, INK);
        break; }
    case 5: {
        sunburst(c, p, {0, 0.02f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.6f, 1.2f, hx(0xfff0a0));
        for (int i = 0; i < 5; i++) cloud(c, p, {(float)std::fmod(0.3 + i * 0.4 - t * 0.15, 1.8) - 0.9f, -0.35f + 0.15f * i}, 0.05f, 0.9f);
        Face f = pf(t, t < PH[5][1]); f.look = {0, -0.3f};
        udaan(c, p, {0, 0.02f + 0.03f * (float)std::sin(t * 2)}, 1.05f, 0.06f * (float)std::sin(t * 1.3), t, f);
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out27/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
