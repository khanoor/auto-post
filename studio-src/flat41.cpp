// s41 "Hum chheenkte kyun hain?" - flat explainer. Character: Naaku (a nose).
#include "flat.hpp"
#include "timeline41.hpp"
#include "reel41.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 NOSE = hx(0xf4b49c), NOSED = hx(0xc9786a), BRAIN = hx(0xf4a6c0), LUNG = hx(0xf08a9a), SKIN = hx(0xf2c29a),
                DUST = hx(0xa08a6a), POLL = hx(0xf2c94c), ROOM = hx(0xfdf1dc);
static float ell(V2 v, V2 cc, V2 r) { V2 d{(v.x - cc.x) / r.x, (v.y - cc.y) / r.y}; return (len(d) - 1) * std::min(r.x, r.y); }
static Face nf(double t, bool happy = false) {
    Face f; f.sep = 0.05f; f.er = 0.024f; f.ey = 0.05f; f.my = 0.0f; f.mw = 0.022f; f.happy = happy;
    f.blink = std::fmod(t, 3.0) < 0.12 ? (float)std::sin(PI * std::fmod(t, 3.0) / 0.12) : 0.f;
    return f;
}
// Naaku: a round nose with two nostrils; itch 0..1 wrinkles it, sq squashes before a sneeze
static void naaku(V3& c, V2 p, V2 o, float s, double t, const Face& f, float sq = 0) {
    V2 q = (p - o) * (1.f / s);
    q.y *= 1 + 0.25f * sq; q.x *= 1 - 0.1f * sq;
    if (len(q) > 0.3f) return;
    float d = std::min({len(q - V2{0, 0.02f}) - 0.13f, len(q - V2{-0.1f, -0.08f}) - 0.075f, len(q - V2{0.1f, -0.08f}) - 0.075f});
    ink(c, d * s, NOSE);
    fill(c, (len(q - V2{-0.05f, 0.09f}) - 0.03f) * s, WHT, 0.5f);
    for (int k = -1; k <= 1; k += 2) ink(c, ell(q, {k * 0.06f, -0.11f}, {0.03f, 0.02f}) * s, NOSED, 0.003f);
    face(c, q, s, f);
}
static void brain(V3& c, V2 p, V2 o, float r, double t, float glow) {
    if (len(p - o) > r * 1.6f) return;
    if (glow > 0) fill(c, ell(p, o, {r * 1.4f, r * 1.1f}), YEL, 0.35f * glow);
    float d = std::min(ell(p, o + V2{-r * 0.35f, 0}, {r * 0.7f, r * 0.8f}), ell(p, o + V2{r * 0.35f, 0}, {r * 0.7f, r * 0.8f}));
    ink(c, d, BRAIN);
    if (d < 0) fill(c, std::fabs(std::sin((p.x - o.x) * 60 / r * 0.1f + (p.y - o.y) * 40 / r * 0.1f) * r * 0.2f) - r * 0.05f, hx(0xd9789a), 0.7f);
    fill(c, std::max(std::fabs(p.x - o.x) - 0.003f, std::fabs(p.y - o.y) - r * 0.75f), hx(0xb85a7a));
}
static void lungs(V3& c, V2 p, V2 o, float r, float fillAmt) {
    float g = 1 + 0.25f * fillAmt;
    for (int k = -1; k <= 1; k += 2) {
        float d = ell(p, o + V2{k * r * 0.55f * g, -r * 0.1f}, {r * 0.48f * g, r * 0.85f * g});
        ink(c, d, mix(LUNG, hx(0xff6b8a), fillAmt));
    }
    fill(c, sdSeg(p, o + V2{0, r * 1.1f}, o + V2{0, r * 0.2f}) - 0.012f, hx(0xe0e6f0));
    for (int k = -1; k <= 1; k += 2) fill(c, sdSeg(p, o + V2{0, r * 0.25f}, o + V2{k * r * 0.45f, -r * 0.15f}) - 0.008f, hx(0xe0e6f0));
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    float shake = s.sc == 4 ? (float)(std::max(0.0, 1 - (t - rl::ACHOO) / 0.8) * (t > rl::ACHOO ? 1 : 0)) : 0.f;
    if (shake > 0) p = p + V2{0.02f * shake * (float)std::sin(t * 70), 0.014f * shake * (float)std::sin(t * 53)};
    V3 c = vgrad(p, ROOM, hx(0xf0d9b5));
    fill(c, p.y + 0.38f, hx(0xd9b98a));
    fill(c, std::fabs(p.y + 0.38f) - 0.003f, INK, 0.6f);
    switch (s.sc) {
    case 0: {
        float in = SP(0.0, 0.8, t);
        Face f = nf(t); f.open = t > PH[0][1] && t < PH[0][1] + 1.3; f.look = {0.4f, 0.5f};
        naaku(c, p, {0.0f, 0.0f + 0.015f * (float)std::sin(t * 2)}, 1.6f * (0.85f + 0.15f * in), t, f);
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.33f, 0.3f}) - 0.07f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.33f, 0.305f}, qp * 0.9f, BLUE); }
        break; }
    case 1: {  // dust, pollen or pepper gets into the nose
        V2 o{0.1f, 0.0f};
        Face f = nf(t); f.look = {-0.6f, -0.2f};
        naaku(c, p, o, 1.2f, t, f);
        // pepper shaker
        V2 sh{-0.33f, 0.2f};
        V2 sq = rot(p - sh, -0.7f + 0.1f * (float)std::sin(t * 8));
        ink(c, rbox(sq, {0, 0}, {0.045f, 0.07f}, 0.02f), hx(0xe9eef5), 0.003f);
        ink(c, rbox(sq, {0, 0.075f}, {0.04f, 0.015f}, 0.006f), hx(0x8a90a8), 0.003f);
        // flower
        V2 fl{-0.36f, -0.22f};
        fill(c, sdSeg(p, fl, {fl.x, -0.38f}) - 0.006f, GRN);
        for (int k = 0; k < 5; k++) ink(c, len(p - fl - rot(V2{0, 0.04f}, k * 1.2566f)) - 0.028f, hx(0xe74c3c), 0.003f);
        ink(c, len(p - fl) - 0.022f, POLL, 0.003f);
        for (int k = 0; k < 16; k++) {  // particles drifting into the nostrils
            float u = (float)std::fmod(t * 0.35 + k / 16.0, 1.0);
            V2 a = k % 3 == 0 ? sh + V2{0.06f, 0.06f} : k % 3 == 1 ? fl : V2{-0.5f, 0.0f + 0.1f * (float)std::sin(k * 1.7f)};
            V2 b = o + V2{(k % 2 ? 0.07f : -0.07f) * 1.2f, -0.13f * 1.2f};
            V2 pt = a + (b - a) * u + V2{0, 0.05f * (float)std::sin(u * 9 + k)};
            fill(c, len(p - pt) - (k % 3 == 1 ? 0.009f : 0.007f), k % 3 == 0 ? INK : k % 3 == 1 ? POLL : DUST, 1 - sstep(0.85f, 1.f, u));
        }
        tag(c, p, rl::T_DUST, {-0.36f, 0.04f}, SP(V[1] + 0.2, 0.5, t), CREAM, INK);
        tag(c, p, rl::T_POLL, {-0.2f, -0.33f}, SP(V[1] + 0.7, 0.5, t), CREAM, INK);
        tag(c, p, rl::T_PEP, {-0.2f, 0.33f}, SP(V[1] + 1.3, 0.5, t), CREAM, INK);
        break; }
    case 2: {  // tiny hairs and nerves tell the brain
        c = vgrad(p, hx(0xffd9cc), hx(0xf2b0a0));
        V2 bo{0.0f, 0.3f};
        float d = 1e9f;
        V2 path[4] = {{-0.2f, -0.25f}, {-0.1f, -0.02f}, {0.05f, 0.1f}, {0.0f, 0.22f}};
        for (int i = 0; i < 3; i++) d = std::min(d, sdSeg(p, path[i], path[i + 1]));
        fill(c, d - 0.008f, YEL);
        fill(c, std::fabs(d - 0.008f) - 0.002f, INK, 0.6f);
        for (int k = 0; k < 3; k++) {  // pulses running up the nerve
            float u = (float)std::fmod((t - V[2]) * 0.7 + k / 3.0, 1.0) * 3;
            int i = std::min(2, (int)u); float fr = u - i;
            fill(c, len(p - (path[i] + (path[i + 1] - path[i]) * fr)) - 0.022f, hx(0xfff7c0), E(V[2] + 0.5, V[2] + 1, t));
        }
        brain(c, p, bo, 0.11f, t, E(V[3] - 0.8, V[3] - 0.3, t));
        fill(c, p.y - (-0.28f + 0.02f * std::sin(p.x * 30)), hx(0xe48a7a));
        for (int k = 0; k < 18; k++) {  // waving nose hairs
            float x0 = -0.5f + 0.058f * k, sw = 0.03f * (float)std::sin(t * 6 + k);
            fill(c, sdSeg(p, {x0, -0.28f}, {x0 + sw, -0.18f}) - 0.004f, hx(0x7a3a3a));
        }
        for (int k = 0; k < 5; k++) fill(c, len(p - V2{-0.4f + 0.2f * k, -0.2f + 0.02f * (float)std::sin(t * 3 + k)}) - 0.01f, DUST);
        tag(c, p, rl::T_HAIR, {0.3f, -0.36f}, SP(V[2] + 0.4, 0.5, t), CREAM, INK);
        tag(c, p, rl::T_BRAIN, {0.25f, 0.42f}, SP(V[2] + 1.5, 0.5, t), CREAM, INK);
        break; }
    case 3: {  // the brain says "out!", the lungs fill with air
        brain(c, p, {0, 0.3f}, 0.1f, t, 1);
        float inh = E(rl::LUNGS, rl::LUNGS + 1.2, t);
        lungs(c, p, {0, -0.12f}, 0.2f, inh);
        for (int k = 0; k < 6; k++) {
            float u = (float)std::fmod(t * 0.8 + k / 6.0, 1.0);
            fill(c, len(p - V2{-0.42f + 0.84f * (k % 2), 0.15f} - (V2{0, -0.12f} - V2{-0.42f + 0.84f * (k % 2), 0.15f}) * u * 0.7f) - 0.012f, hx(0xbfe6ff), inh > 0 ? 0.8f * (1 - u) : 0.f);
        }
        tag(c, p, rl::T_OUT, {0.0f, 0.45f}, SP(V[3] + 0.3, 0.5, t), RED, WHT);
        break; }
    case 4: {  // ACHOO!
        float pre = E(V[4], rl::ACHOO, t), post = E(rl::ACHOO, rl::ACHOO + 0.2, t);
        V2 o{-0.18f, 0.05f};
        Face f = nf(t); f.blink = pre > 0.3f && post < 0.5f ? 1.f : 0.f; f.open = post > 0;
        if (post > 0) {
            for (int k = 0; k < 22; k++) {
                float u = (float)std::fmod((t - rl::ACHOO) * 1.3 + rnd(k, 3), 1.0);
                float ang = -0.45f + 0.6f * (float)rnd(k, 5);
                V2 pt = o + V2{0.0f, -0.12f} + rot(V2{0.75f * u, 0}, ang);
                fill(c, len(p - pt) - 0.01f, k % 4 == 0 ? DUST : hx(0xbfe6ff), (1 - u) * 0.9f);
                fill(c, sdSeg(p, pt, pt - rot(V2{0.08f * u, 0}, ang)) - 0.003f, hx(0x9fd6ff), (1 - u) * 0.6f);
            }
        }
        naaku(c, p, o, 1.15f, t, f, pre * (1 - post));
        text(c, p, rl::T_ACHOO, {0.2f, 0.28f}, SP(rl::ACHOO, 0.4, t) * (1 + 0.05f * shake), RED);
        break; }
    case 5: {  // cover with a hanky or your elbow
        sunburst(c, p, {0, 0.05f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.5f, 1.2f, hx(0xfff0a0));
        V2 h{-0.05f, 0.05f};
        fill(c, ell(p, h + V2{0, -0.2f}, {0.13f, 0.12f}), hx(0x2f80ed));
        ink(c, len(p - h) - 0.11f, SKIN);
        fill(c, std::max(len(p - h) - 0.114f, (h.y + 0.03f) - p.y + 0.02f * std::sin(p.x * 60)), INK);
        Face f; f.sep = 0.04f; f.er = 0.016f; f.ey = -0.005f; f.my = -0.05f; f.mw = 0.02f; f.happy = true; f.blink = 0;
        face(c, p - h, 1.f, f);
        float up = E(V[5] + 0.3, V[5] + 1.0, t);  // elbow comes up over the mouth
        V2 sh{0.08f, -0.12f}, el = V2{0.2f, -0.2f} * (1 - up) + V2{0.12f, -0.03f} * up, hand = V2{0.18f, -0.3f} * (1 - up) + V2{-0.12f, -0.01f} * up;
        fill(c, std::min(sdSeg(p, sh, el), sdSeg(p, el, hand)) - 0.035f, hx(0x2f80ed));
        fill(c, std::fabs(std::min(sdSeg(p, sh, el), sdSeg(p, el, hand)) - 0.035f) - 0.003f, INK);
        ink(c, len(p - hand) - 0.03f, SKIN, 0.003f);
        tag(c, p, rl::T_ELBOW, {0.3f, 0.25f}, SP(V[5] + 0.8, 0.5, t), CREAM, INK);
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out41/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
