// s23 "Chaand roz shakal kyun badalta hai?" - flat explainer. Character: Chanda (the Moon).
#include "flat.hpp"
#include "timeline23.hpp"
#include "reel23.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static Face mf(double t, bool happy = false) {
    Face f; f.sep = 0.05f; f.er = 0.022f; f.ey = 0.015f; f.my = -0.04f; f.mw = 0.026f; f.happy = happy;
    f.blink = std::fmod(t, 3.3) < 0.12 ? (float)std::sin(PI * std::fmod(t, 3.3) / 0.12) : 0.f;
    return f;
}
// moon as seen from Earth; th = 0 new, PI full, 2PI new again (waxing lit on the right, waning on the left)
static void chanda(V3& c, V2 p, V2 ctr, float r, float th, const Face* f) {
    th = std::fmod(th + 4 * (float)PI, 2 * (float)PI);
    float lit = -std::cos(th);
    V2 q = th <= (float)PI ? p : V2{2 * ctr.x - p.x, p.y};
    moonPhase(c, q, ctr, r, lit);
    if (f && len(p - ctr) < r) face(c, (p - ctr) * (0.1f / r), r / 0.1f, *f);
}
// top view: Earth in the middle, Sun light from the left, moon at angle phi; lit half faces the Sun
static void orbitView(V3& c, V2 p, V2 E0, float R, float phi, float mr, double t) {
    fill(c, std::fabs(len(p - E0) - R) - 0.002f, WHT, 0.4f);
    earth(c, p, E0, 0.06f, t);
    V2 m = E0 + V2{std::cos(phi), std::sin(phi)} * R;
    float d = len(p - m) - mr;
    ink(c, d, hx(0x3b3f57), 0.003f);
    fill(c, std::max(d, p.x - m.x), MOONC);
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c = vgrad(p, hx(0x0c0f28), hx(0x242a5a));
    stars(c, p, {0, 0}, 0.9f, 0, (float)t);
    switch (s.sc) {
    case 0: {
        hills(c, p, -0.33f, hx(0x1a2140)); ground(c, p, -0.42f, hx(0x141a33));
        float th = (float)PI + (float)std::sin(t * 1.3) * 1.4f * S(0.8, 1.6, t);
        Face f = mf(t); f.look = {0.4f, 0.6f}; f.open = t > PH[0][1] && t < PH[0][1] + 1.2;
        chanda(c, p, {0, 0.05f}, 0.17f * (0.9f + 0.1f * (float)spring(-0.2, 0.9, t)), th, &f);
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.28f, 0.28f}) - 0.075f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.28f, 0.285f}, qp, BLUE); }
        break; }
    case 1: {  // the Sun lights the Moon
        sun(c, p, {-0.42f, 0.1f}, 0.1f, t);
        tag(c, p, rl::T_SUN, {-0.42f, -0.09f}, 1, YEL, INK);
        for (int i = 0; i < 4; i++) {
            float g = E(V[1] + 0.3 + i * 0.15, V[1] + 1.0 + i * 0.15, t);
            V2 a{-0.28f, 0.2f - 0.07f * i}, b{0.05f, 0.2f - 0.07f * i};
            arrow(c, p, a, a + (b - a) * std::max(0.05f, g), 0.006f, YEL, g > 0 ? 0.9f : 0.f);
        }
        float lit = mixf(-1.f, 0.f, E(V[1] + 0.8, PH[1][1], t));
        V2 mc{0.22f, 0.08f};
        moonPhase(c, V2{2 * mc.x - p.x, p.y}, mc, 0.15f, lit);  // lit on the Sun side (left)
        Face f = mf(t, t > PH[1][1]); f.look = {-1, 0};
        if (len(p - mc) < 0.15f) face(c, (p - mc) * (0.1f / 0.15f), 1.5f, f);
        break; }
    case 2: {  // top view: half is always lit
        sun(c, p, {-0.5f, 0.05f}, 0.07f, t);
        for (int i = 0; i < 5; i++) fill(c, sdSeg(p, {-0.42f, -0.2f + 0.1f * i}, {-0.32f, -0.2f + 0.1f * i}) - 0.003f, YEL, 0.7f);
        float phi = (float)(t - V[2]) * 1.1f;
        orbitView(c, p, {0.05f, 0.03f}, 0.25f, phi, 0.045f, t);
        tag(c, p, rl::T_EARTH, {0.05f, -0.06f}, 1, CREAM, INK);
        V2 m = V2{0.05f, 0.03f} + V2{std::cos(phi), std::sin(phi)} * 0.25f;
        Face f = mf(t, true);
        face(c, (p - m) * (0.1f / 0.045f), 0.45f, f);
        break; }
    case 3: {  // what we see while it goes round
        float phi = (float)PI + (float)(t - SC[3]) * 1.25f;
        V2 E0{0.0f, 0.22f};
        sun(c, p, {-0.48f, 0.22f}, 0.05f, t);
        orbitView(c, p, E0, 0.16f, phi, 0.03f, t);
        fill(c, sdSeg(p, E0 + V2{0, -0.07f}, {0, -0.13f}) - 0.002f, WHT, 0.5f);
        tag(c, p, rl::T_SEE, {0.27f, -0.06f}, 1, CREAM, INK);
        Face f = mf(t);
        chanda(c, p, {0, -0.3f}, 0.13f, phi - (float)PI, &f);
        break; }
    case 4: {  // the 8 phases, new -> full -> new
        hills(c, p, -0.36f, hx(0x1a2140));
        for (int k = 0; k < 8; k++) {
            V2 m{-0.42f + 0.12f * k, 0.32f};
            float on = SP(V[4] + 0.2 + k * 0.28, 0.5, t);
            chanda(c, p, m, 0.045f * (0.7f + 0.3f * on), k * (float)PI / 4, nullptr);
            if (on < 0.5f) fill(c, len(p - m) - 0.05f, hx(0x0c0f28), 0.6f);
        }
        tag(c, p, rl::T_AMA, {-0.42f, 0.23f}, SP(V[4] + 0.2, 0.5, t), CREAM, INK);
        tag(c, p, rl::T_POOR, {0.06f, 0.23f}, SP(V[4] + 1.3, 0.5, t), YEL, INK);
        float th = (float)(t - V[4]) * 2 * (float)PI / 5.0f;
        Face f = mf(t);
        chanda(c, p, {0, -0.12f}, 0.14f, th, &f);
        break; }
    case 5: {
        sunburst(c, p, {0, 0.02f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.8f, 1.2f, hx(0xf3e7a0));
        hills(c, p, -0.33f, hx(0x1a2140)); ground(c, p, -0.42f, hx(0x141a33));
        Face f = mf(t, t < PH[5][2]); f.look = {0, -0.4f};
        chanda(c, p, {0, 0.02f + 0.02f * std::fabs((float)std::sin(t * 3))}, 0.18f, (float)PI, &f);
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out23/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
