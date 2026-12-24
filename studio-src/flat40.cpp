// s40 "26 January ko Gantantra Diwas kyun manaate hain?" - flat explainer. Character: Kitabu (the Constitution book).
// The national flag is only ever shown on its pole (no face on it).
#include "flat.hpp"
#include "timeline40.hpp"
#include "reel40.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 BOOK = hx(0x2f4f9a), BOOKD = hx(0x22396f), GOLD = hx(0xf2c94c), PAGE = hx(0xfbf4e2), GRASS = hx(0x6fbf6a), SKIN = hx(0xe9b48a);
static Face kf(double t, bool happy = false) {
    Face f; f.sep = 0.045f; f.er = 0.022f; f.ey = 0.0f; f.my = -0.045f; f.mw = 0.024f; f.happy = happy;
    f.blink = std::fmod(t, 3.1) < 0.12 ? (float)std::sin(PI * std::fmod(t, 3.1) / 0.12) : 0.f;
    return f;
}
// Kitabu: closed (open = 0) or opened (open = 1) book; s = scale
static void kitabu(V3& c, V2 p, V2 o, float s, double t, const Face& f, float open = 0, float glow = 0) {
    V2 q = (p - o) * (1.f / s);
    if (std::fabs(q.x) > 0.5f || std::fabs(q.y) > 0.4f) return;
    if (glow > 0) sunburst(c, p, o, (float)t * 0.4f, glow * 0.6f, 0.45f * s, YEL);
    if (open < 0.5f) {
        fill(c, rbox(q - V2{0.012f, -0.015f}, {0, 0}, {0.16f, 0.21f}, 0.02f) * s, V3{0, 0, 0}, 0.25f);
        ink(c, rbox(q, {0.012f, -0.004f}, {0.155f, 0.2f}, 0.015f) * s, PAGE);
        ink(c, rbox(q, {0, 0}, {0.16f, 0.21f}, 0.02f) * s, BOOK);
        fill(c, std::max({q.x + 0.13f, -q.x - 0.16f, std::fabs(q.y) - 0.205f}) * s, BOOKD);
        fill(c, (std::fabs(rbox(q, {0.012f, 0}, {0.125f, 0.175f}, 0.01f)) - 0.004f) * s, GOLD);
        text(c, p, rl::T_BOOK, o + V2{0.012f, 0.13f} * s, s * 0.9f, GOLD);
        face(c, (q - V2{0.012f, -0.02f}), s, f);
    } else {
        for (int k = -1; k <= 1; k += 2) {
            V2 pc{k * 0.15f, 0};
            ink(c, rbox(q, pc, {0.15f, 0.2f}, 0.01f) * s, PAGE, 0.003f);
            for (int l = 0; l < 7; l++) fill(c, std::max(std::fabs(q.y - (0.14f - 0.045f * l)) - 0.004f, std::fabs(q.x - pc.x) - 0.1f) * s, hx(0x9aa3b5), 0.8f);
        }
        fill(c, std::max(std::fabs(q.x) - 0.004f, std::fabs(q.y) - 0.2f) * s, hx(0x9aa3b5));
        face(c, (q - V2{0, -0.12f}) * 1.4f, s / 1.4f, f);
    }
}
static void bunting(V3& c, V2 p, float y0, double t) {
    if (p.y < y0 - 0.12f || p.y > y0 + 0.02f) return;
    float sag = y0 - 0.04f * (1 - 4 * (p.x / 1.2f) * (p.x / 1.2f));
    fill(c, std::fabs(p.y - sag) - 0.002f, INK);
    float cell = std::floor((p.x + 2) / 0.08f), cx = (cell + 0.5f) * 0.08f - 2;
    float sy = y0 - 0.04f * (1 - 4 * (cx / 1.2f) * (cx / 1.2f));
    V2 tri[3] = {{cx - 0.03f, sy}, {cx + 0.03f, sy}, {cx, sy - 0.06f - 0.005f * (float)std::sin(t * 3 + cell)}};
    int k = ((int)cell % 3 + 3) % 3;
    ink(c, sdPoly(tri, 3, p), k == 0 ? SAFF : k == 1 ? WHT : GRN, 0.0025f);
}
static void fireworks(V3& c, V2 p, double t, float a) {
    if (a <= 0) return;
    for (int k = 0; k < 4; k++) {
        float u = (float)std::fmod(t * 0.55 + k * 0.25, 1.0);
        V2 ctr{-0.36f + 0.24f * k, 0.25f + 0.08f * (float)std::sin(k * 2.1f)};
        if (len(p - ctr) > 0.16f) continue;
        V3 col = k % 3 == 0 ? SAFF : k % 3 == 1 ? WHT : GRN;
        for (int j = 0; j < 12; j++) {
            V2 d = rot(V2{0.13f * u, 0}, j * 0.5236f);
            fill(c, len(p - ctr - d) - 0.01f * (1 - u * 0.5f), col, a * (1 - u));
        }
    }
}
static void person(V3& c, V2 p, V2 b, float s, double t, V3 shirt, bool march = false) {
    V2 q = (p - b) * (1.f / s);
    if (std::fabs(q.x) > 0.08f || q.y < -0.01f || q.y > 0.3f) return;
    float sw = march ? 0.25f * (float)std::sin(t * 6) : 0.f;
    for (int k = -1; k <= 1; k += 2) fill(c, sdSeg(q, {k * 0.015f, 0.09f}, V2{k * 0.015f, 0.09f} + rot(V2{0, -0.09f}, k * sw)) * s - 0.006f * s, INK);
    ink(c, rbox(q, {0, 0.14f}, {0.035f, 0.055f}, 0.015f) * s, shirt, 0.003f);
    ink(c, (len(q - V2{0, 0.23f}) - 0.035f) * s, SKIN, 0.003f);
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c = vgrad(p, hx(0x7bc2f2), hx(0xe2f3ff));
    switch (s.sc) {
    case 0: {
        hills(c, p, -0.28f, GRASS);
        ground(c, p, -0.42f, hx(0x5fa456));
        bunting(c, p, 0.47f, t);
        flag(c, p, {-0.36f, -0.4f}, 1.f, t);
        float in = SP(0.0, 0.8, t);
        Face f = kf(t); f.open = t > PH[0][1] && t < PH[0][1] + 1.3; f.look = {0.4f, 0.5f};
        kitabu(c, p, {0.08f, 0.0f + 0.015f * (float)std::sin(t * 2)}, 1.35f * (0.85f + 0.15f * in), t, f);
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.36f, 0.3f}) - 0.07f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.36f, 0.305f}, qp * 0.9f, BLUE); }
        break; }
    case 1: {  // 15 August 1947: free, but no rule book of our own yet
        c = vgrad(p, hx(0xffb36a), hx(0xfff0d0), 0.8f, -0.2f);
        sun(c, p, {0.3f, 0.12f}, 0.09f, t);
        hills(c, p, -0.25f, GRASS);
        ground(c, p, -0.42f, hx(0x5fa456));
        flag(c, p, {-0.2f, -0.4f}, E(V[1] - 0.1, V[1] + 1.2, t), t);
        tag(c, p, rl::T_1947, {-0.1f, 0.2f}, SP(V[1] + 0.3, 0.5, t), CREAM, INK);
        float nb = SP(rl::NOBOOK, 0.6, t);
        if (nb > 0) {
            V2 bc{0.25f, -0.2f};
            float d = rbox(p, bc, V2{0.09f, 0.12f} * nb, 0.01f);
            fill(c, std::fabs(d) - 0.004f, INK, std::fabs(std::fmod((p.x + p.y) * 30 + 10.f, 1.f) - 0.5f) < 0.3f ? 0.8f : 0.f);
            text(c, p, rl::QM, bc, nb * 0.6f, INK);
        }
        break; }
    case 2: {  // the constitution: the biggest book of the country's rules
        hills(c, p, -0.28f, GRASS);
        ground(c, p, -0.42f, hx(0x5fa456));
        Face f = kf(t, true);
        float op = E(V[2] + 0.2, V[2] + 0.8, t);
        kitabu(c, p, {0, -0.05f}, 1.3f, t, f, op, 0.4f * op);
        for (int k = 0; k < 3; k++) {
            float a = SP(rl::RULES + 0.4 * k, 0.6, t);
            V2 ic{-0.3f + 0.3f * k, 0.3f + 0.02f * (float)std::sin(t * 2 + k)};
            if (a <= 0) continue;
            ink(c, len(p - ic) - 0.055f * a, WHT, 0.003f);
            text(c, p, rl::T_IC1 + k, ic, a * 0.75f, BOOK);
        }
        tag(c, p, rl::T_RULES, {0, -0.36f}, SP(rl::RULES, 0.5, t), CREAM, INK);
        break; }
    case 3: {  // a team worked about three years
        c = vgrad(p, hx(0xf3e3c6), hx(0xe0c9a0));
        fill(c, p.y + 0.25f, hx(0xb98a5a));
        ink(c, rbox(p, {0, -0.12f}, {0.42f, 0.03f}, 0.008f), hx(0xa0683c), 0.004f);
        for (int k = 0; k < 4; k++) person(c, p, {-0.33f + 0.22f * k, -0.09f}, 0.9f, t, k % 2 ? hx(0xf2f2f2) : hx(0x3f6fd8));
        ink(c, rbox(p, {0, -0.12f}, {0.42f, 0.03f}, 0.008f), hx(0xa0683c), 0.004f);
        for (int k = 0; k < 4; k++) { V2 pg{-0.33f + 0.22f * k, -0.08f}; ink(c, rbox(p, pg, {0.035f, 0.012f}, 0.003f), PAGE, 0.002f); }
        V2 cc{0.0f, 0.22f};
        ink(c, rbox(p, cc, {0.13f, 0.11f}, 0.01f), WHT, 0.004f);
        fill(c, std::max(rbox(p, cc, {0.13f, 0.11f}, 0.01f), -(p.y - cc.y - 0.06f)), RED);
        int yr = std::min(2, (int)((t - V[3] - 0.3) / 1.0));
        if (t > V[3]) text(c, p, rl::T_Y47 + std::max(0, yr), cc + V2{0, -0.025f}, 1.f, INK);
        tag(c, p, rl::T_3YRS, {0, 0.4f}, SP(rl::THREE, 0.5, t), CREAM, INK);
        break; }
    case 4: {  // 26 January 1950: the constitution comes into force
        c = vgrad(p, hx(0x1a2a6a), hx(0x3a5aa8));
        fireworks(c, p, t, E(V[4] + 0.6, V[4] + 1.2, t));
        hills(c, p, -0.3f, hx(0x3f8f4a));
        Face f = kf(t, true);
        kitabu(c, p, {-0.18f, -0.12f}, 0.9f, t, f, 0, E(rl::REPUB, rl::REPUB + 0.6, t));
        V2 cc{0.25f, -0.08f};
        float a = SP(V[4], 0.6, t);
        if (a > 0) {
            ink(c, rbox(p, cc, V2{0.14f, 0.12f} * a, 0.01f), WHT, 0.004f);
            fill(c, std::max(rbox(p, cc, V2{0.14f, 0.12f} * a, 0.01f), -(p.y - cc.y - 0.07f * a)), RED);
            text(c, p, rl::T_1950, cc + V2{0, -0.03f * a}, a, INK);
        }
        tag(c, p, rl::T_REP, {0, 0.25f}, SP(rl::REPUB, 0.5, t), SAFF, INK);
        break; }
    case 5: {  // the parade on Kartavya Path
        sunburst(c, p, {0, 0.1f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.5f, 1.2f, hx(0xfff0a0));
        for (int k = 0; k < 3; k++) {  // fly-past with tricolour smoke
            float jx = -0.7f + (float)std::fmod((t - SC[5]) * 0.35, 1.6);
            V2 jp{jx - 0.08f * k, 0.36f - 0.05f * k};
            V3 col = k == 0 ? SAFF : k == 1 ? WHT : GRN;
            if (p.x < jp.x) fill(c, std::fabs(p.y - jp.y) - 0.012f, col, 0.85f * sstep(jp.x - 0.8f, jp.x - 0.05f, p.x));
            V2 tri[3] = {jp + V2{0.05f, 0}, jp + V2{-0.03f, 0.02f}, jp + V2{-0.03f, -0.02f}};
            ink(c, sdPoly(tri, 3, p), hx(0x8a90a8), 0.002f);
        }
        // India Gate
        V2 g{0, -0.22f};
        float arch = std::max(rbox(p, g + V2{0, 0.15f}, {0.13f, 0.17f}, 0.0f), -std::min(rbox(p, g + V2{0, 0.06f}, {0.05f, 0.08f}, 0.0f), len(p - (g + V2{0, 0.14f})) - 0.05f));
        ink(c, arch, hx(0xd9a877), 0.003f);
        ink(c, rbox(p, g + V2{0, 0.34f}, {0.1f, 0.02f}, 0.004f), hx(0xd9a877), 0.003f);
        fill(c, p.y + 0.27f, hx(0x9aa0ae));
        fill(c, std::fabs(p.y + 0.27f) - 0.004f, INK);
        fill(c, p.y + 0.42f, GRASS);
        for (int k = 0; k < 6; k++) {
            float xm = -0.6f + (float)std::fmod((t - SC[5]) * 0.1 + k * 0.2, 1.2);
            person(c, p, {xm, -0.36f}, 0.75f, t + k * 0.3, k % 2 ? hx(0x4f6a3a) : hx(0xc0392b), true);
        }
        flag(c, p, {0.4f, -0.27f}, 0.8f, t);
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out40/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
