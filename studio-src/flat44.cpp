// s44 "Cheentiyaan line mein kyun chalti hain?" - flat explainer. Character: Chintu (an ant).
#include "flat.hpp"
#include "timeline44.hpp"
#include "reel44.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 ANT = hx(0x3a2a2a), ANTL = hx(0x6a4a44), SOIL = hx(0xd9b98a), SOILD = hx(0xb8935e), SCENT = hx(0xc58cf0), SUGAR = hx(0xfdf7ee),
                GRASS = hx(0x7cc46a), SKYT = hx(0x9fd8ff);
static float ell(V2 v, V2 cc, V2 r) { V2 d{(v.x - cc.x) / r.x, (v.y - cc.y) / r.y}; return (len(d) - 1) * std::min(r.x, r.y); }
static Face af(double t, bool happy = false) {
    Face f; f.sep = 0.035f; f.er = 0.02f; f.ey = 0.012f; f.my = -0.025f; f.mw = 0.018f; f.happy = happy;
    f.blink = std::fmod(t, 2.9) < 0.12 ? (float)std::sin(PI * std::fmod(t, 2.9) / 0.12) : 0.f;
    return f;
}
// side-view ant facing +x (dir -1 faces left); big = cartoon close-up with a face; ph = walk phase
static void ant(V3& c, V2 p, V2 o, float s, float dir, double ph, const Face* f = nullptr, float sniff = 0) {
    V2 q = (p - o) * (1.f / s); q.x *= dir;
    if (std::fabs(q.x) > 0.36f || q.y > 0.3f || q.y < -0.2f) return;
    for (int k = 0; k < 3; k++) {  // legs
        float sw = 0.03f * (float)std::sin(ph * 10 + k * 2.1);
        V2 hip{-0.05f + 0.05f * k, -0.01f};
        fill(c, std::min(sdSeg(q, hip, hip + V2{0.03f + sw, -0.07f}), sdSeg(q, hip + V2{0.03f + sw, -0.07f}, hip + V2{0.05f + sw, -0.14f})) * s - 0.006f * s, ANT);
    }
    float a = 0.25f + sniff * 0.3f * (float)std::sin(ph * 14);
    V2 hb{0.17f, 0.05f};
    for (int k = 0; k < 2; k++) {  // antennae
        V2 m = hb + rot(V2{0.05f, 0.08f}, a * (k ? 1 : -0.6f)), e = m + rot(V2{0.07f, 0.02f}, a * (k ? 1.2f : -0.5f));
        fill(c, std::min(sdSeg(q, hb, m), sdSeg(q, m, e)) * s - 0.005f * s, ANT);
    }
    float body = std::min({ell(q, {-0.15f, 0.02f}, {0.1f, 0.075f}), ell(q, {0.0f, 0.0f}, {0.065f, 0.045f}), len(q - hb) - 0.07f});
    ink(c, body * s, ANT);
    fill(c, (len(q - V2{-0.18f, 0.06f}) - 0.025f) * s, ANTL, 0.8f);
    if (f) { V2 fq = q - hb - V2{0.012f, 0}; fq.x *= dir; face(c, fq, s, *f); }
}
static float trail(V2 p, double t, float& u) {  // the scent path from food (left) to the nest (right), returns distance; u = 0..1 along
    float x = clampf(p.x, -0.42f, 0.42f);
    float y = -0.2f + 0.06f * std::sin(x * 7.f);
    u = (x + 0.42f) / 0.84f;
    return std::fabs(p.y - y) + std::max(0.f, std::fabs(p.x) - 0.42f);
}
static V2 trailAt(float u) { float x = -0.42f + 0.84f * u; return {x, -0.2f + 0.06f * std::sin(x * 7.f)}; }
static void scene(V3& c, V2 p, double t) {
    c = vgrad(p, SKYT, hx(0xe8f6ff));
    hills(c, p, 0.02f, GRASS);
    ink(c, p.y - (-0.05f + 0.01f * std::sin(p.x * 13)), SOIL);
    for (int i = 0; i < 26; i++) fill(c, len(p - V2{(float)rnd(i, 3) * 1.2f - 0.6f, -0.1f - 0.8f * (float)rnd(i, 5)}) - 0.006f, SOILD, 0.7f);
    // nest mound (right) and food (left)
    ink(c, ell(p, {0.42f, -0.2f}, {0.12f, 0.07f}), SOILD);
    fill(c, ell(p, {0.42f, -0.19f}, {0.03f, 0.018f}), ANT);
    ink(c, rbox(p, {-0.44f, -0.17f}, {0.05f, 0.05f}, 0.012f), SUGAR);
    for (int k = 0; k < 4; k++) fill(c, len(p - V2{-0.46f + 0.03f * k, -0.215f + 0.01f * (k % 2)}) - 0.007f, SUGAR);
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c;
    switch (s.sc) {
    case 0: {
        c = vgrad(p, SKYT, hx(0xe8f6ff));
        hills(c, p, -0.22f, GRASS);
        ink(c, p.y - (-0.3f + 0.01f * std::sin(p.x * 13)), SOIL);
        float in = SP(0.0, 0.8, t);
        Face f = af(t); f.open = t > PH[0][1] && t < PH[0][1] + 1.3; f.look = {0.4f, 0.5f};
        ant(c, p, {-0.04f, -0.12f + 0.01f * (float)std::sin(t * 3)}, 1.6f * (0.85f + 0.15f * in), 1, t * 0.2, &f, 0.3f);
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.33f, 0.3f}) - 0.07f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.33f, 0.305f}, qp * 0.9f, BLUE); }
        break; }
    case 1: {  // the first ant carries food home and drops a scent trail behind it
        scene(c, p, t);
        float u0 = E(V[1] + 0.5, SC[2] - 0.2, t), u;
        float d = trail(p, t, u);
        if (u < u0) fill(c, d - 0.012f, SCENT, 0.55f * (0.75f + 0.25f * (float)std::sin(u * 60 - t * 4)));
        V2 a = trailAt(u0);
        ant(c, p, a + V2{0, 0.045f}, 0.42f, 1, t, nullptr);
        ink(c, rbox(p, a + V2{0.085f, 0.075f}, {0.018f, 0.018f}, 0.005f), SUGAR, 0.0025f);
        tag(c, p, rl::T_FOOD, {-0.4f, 0.05f}, SP(V[1] + 0.3, 0.5, t), CREAM, INK);
        tag(c, p, rl::T_HOME, {0.4f, -0.02f}, SP(V[1] + 0.8, 0.5, t), CREAM, INK);
        tag(c, p, rl::T_SMELL, {0.0f, -0.42f}, SP(rl::SMELL, 0.5, t), SCENT, INK);
        break; }
    case 2: {  // pheromone: only ants can smell it
        c = vgrad(p, hx(0xf3e9ff), hx(0xe2d4f8));
        for (int k = 0; k < 9; k++) {
            float u = (float)std::fmod(t * 0.25 + k / 9.0, 1.0);
            V2 pt{-0.5f + u, -0.2f + 0.3f * u * (1 - u) * (float)std::sin(k * 1.7f) + 0.04f * (float)std::sin(t * 2 + k)};
            fill(c, len(p - pt) - 0.02f, SCENT, 0.7f);
            fill(c, len(p - pt) - 0.045f, SCENT, 0.2f);
        }
        fill(c, p.y + 0.3f, SOIL);
        Face f = af(t, true);
        ant(c, p, {-0.12f, -0.2f}, 1.0f, 1, t * 0.3, &f, 1);
        // a person's nose that smells nothing
        V2 n{0.3f, 0.25f};
        ink(c, len(p - n) - 0.07f, hx(0xf2c29a));
        fill(c, len(p - n - V2{-0.025f, -0.035f}) - 0.012f, hx(0xb06a50));
        fill(c, len(p - n - V2{0.025f, -0.035f}) - 0.012f, hx(0xb06a50));
        text(c, p, rl::QM, n + V2{0.1f, 0.08f}, SP(V[2] + 1.5, 0.5, t) * 0.5f, RED);
        tag(c, p, rl::T_PHERO, {-0.1f, 0.36f}, SP(V[2] + 0.4, 0.5, t), SCENT, INK);
        break; }
    case 3: {  // the others sniff with antennae and follow
        scene(c, p, t);
        float u;
        float d = trail(p, t, u);
        fill(c, d - 0.012f, SCENT, 0.55f);
        int n = 1 + (int)std::min(5.0, (t - V[3]) * 1.5);
        for (int k = 0; k < n; k++) {
            float uu = 1 - clampf((float)(t - V[3] - k * 0.6) * 0.22f, 0, 1);
            ant(c, p, trailAt(uu) + V2{0, 0.045f}, 0.38f, -1, t + k, nullptr, 1);
        }
        tag(c, p, rl::T_ANT, {0.0f, 0.15f}, SP(V[3] + 0.5, 0.5, t), CREAM, INK);
        break; }
    case 4: {  // more ants, stronger scent: a long line
        scene(c, p, t);
        float st = E(V[4], V[4] + 3.0, t), u;
        float d = trail(p, t, u);
        fill(c, d - 0.012f - 0.012f * st, SCENT, 0.45f + 0.4f * st);
        int n = 6 + (int)(st * 10);
        for (int k = 0; k < n; k++) {
            float uu = (float)std::fmod((t - V[4]) * 0.08 + k / 16.0, 1.0);
            ant(c, p, trailAt(uu) + V2{0, 0.045f}, 0.32f, k % 2 ? 1.f : -1.f, t + k, nullptr);
        }
        tag(c, p, rl::T_STRONG, {0.0f, 0.2f}, SP(V[4] + 1.5, 0.5, t), SCENT, INK);
        break; }
    case 5: {  // remember the scent road
        scene(c, p, t);
        sunburst(c, p, {0, 0.3f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.4f, 0.8f, hx(0xfff0a0));
        float u;
        fill(c, trail(p, t, u) - 0.02f, SCENT, 0.8f);
        for (int k = 0; k < 16; k++) {
            float uu = (float)std::fmod(t * 0.08 + k / 16.0, 1.0);
            ant(c, p, trailAt(uu) + V2{0, 0.045f}, 0.3f, 1, t + k, nullptr);
        }
        Face f = af(t, true);
        ant(c, p, {0.0f, 0.2f}, 0.9f, 1, t * 0.2, &f, 0.3f);
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out44/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
