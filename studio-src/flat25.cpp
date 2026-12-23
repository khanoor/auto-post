// s25 "Dil din mein kitni baar dhadakta hai?" - flat explainer. Character: Dhak-Dhak (a heart).
#include "flat.hpp"
#include "timeline25.hpp"
#include "reel25.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 HEART = hx(0xff5a6e), SKIN = hx(0xf2c29a), VEIN = hx(0x4f7fe0);
// classic heart shape (iq), centred, size ~r
static float sdHeart(V2 p, V2 ctr, float r) {
    V2 q = (p - ctr) * (1.f / r); q.y += 0.55f; q.x = std::fabs(q.x);
    float d;
    if (q.y + q.x > 1.f) d = std::sqrt((q.x - 0.25f) * (q.x - 0.25f) + (q.y - 0.75f) * (q.y - 0.75f)) - std::sqrt(2.f) / 4.f;
    else {
        float a = q.x - 0, b = q.y - 1; float d1 = a * a + b * b;
        float m = std::max(q.x + q.y, 0.f) * 0.5f; float c2 = q.x - m, c3 = q.y - m;
        d = std::sqrt(std::min(d1, c2 * c2 + c3 * c3)) * (q.x - q.y > 0 ? 1.f : -1.f);
    }
    return d * r;
}
// pulse 0..1 at bpm (lub + smaller dub)
static float beat(double t, double bpm) {
    double ph = std::fmod(t * bpm / 60.0, 1.0);
    return (float)(std::exp(-ph * 30) + 0.5 * std::exp(-std::max(0.0, ph - 0.25) * 30) * (ph > 0.25));
}
static Face hf(double t, bool happy = false) {
    Face f; f.sep = 0.032f; f.er = 0.016f; f.ey = 0.012f; f.my = -0.025f; f.mw = 0.018f; f.happy = happy;
    f.blink = std::fmod(t, 3.2) < 0.12 ? (float)std::sin(PI * std::fmod(t, 3.2) / 0.12) : 0.f;
    return f;
}
static void dil(V3& c, V2 p, V2 ctr, float r, float pulse, const Face& f) {
    float rr = r * (1 + 0.08f * pulse);
    float d = sdHeart(p, ctr, rr);
    if (d > 0.03f) return;
    ink(c, d, HEART);
    fill(c, len(p - (ctr + V2{-rr * 0.3f, rr * 0.3f})) - rr * 0.1f, WHT, 0.7f);
    face(c, (p - (ctr + V2{0, -rr * 0.02f})) * (0.1f / rr), rr / 0.1f, f);
}
// ECG trace scrolling left
static void ecg(V3& c, V2 p, float y0, float x0, float x1, double t, double bpm, V3 col) {
    if (p.x < x0 || p.x > x1) return;
    auto f = [&](float x) {
        double ph = std::fmod((x - x1) * 1.5 + t * bpm / 60.0 + 10, 1.0);
        float v = 0;
        if (ph > 0.40 && ph < 0.45) v = (float)((ph - 0.40) / 0.05) * 0.08f;
        else if (ph >= 0.45 && ph < 0.50) v = 0.08f - (float)((ph - 0.45) / 0.05) * 0.12f;
        else if (ph >= 0.50 && ph < 0.53) v = -0.04f + (float)((ph - 0.50) / 0.03) * 0.04f;
        return y0 + v;
    };
    float d = 1e9f;
    for (int k = -2; k <= 2; k++) { float xa = p.x + k * 0.003f, xb = xa + 0.003f; d = std::min(d, sdSeg(p, {xa, f(xa)}, {xb, f(xb)})); }
    fill(c, d - 0.004f, col);
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c = vgrad(p, hx(0xff9aa8), hx(0xffe1e6));
    switch (s.sc) {
    case 0: {
        for (int i = 0; i < 12; i++) {  // floating little hearts
            V2 o{((float)rnd(i, 71) - 0.5f) * 1.1f, (float)std::fmod(rnd(i, 72) * 1.4 + t * 0.05, 1.4) - 0.6f};
            fill(c, sdHeart(p, o, 0.03f), WHT, 0.35f);
        }
        float in = (float)spring(-0.2, 0.9, t);
        Face f = hf(t); f.open = t > PH[0][1] && t < PH[0][1] + 1.2; f.look = {0.4f, 0.6f};
        dil(c, p, {0, 0.03f}, 0.27f * (0.9f + 0.1f * in), beat(t, 70), f);
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.3f, 0.3f}) - 0.075f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.3f, 0.305f}, qp, RED); }
        break; }
    case 1: {  // as big as your fist
        Face f = hf(t, t > PH[1][1]); f.look = {1, 0};
        dil(c, p, {-0.2f, 0.05f}, 0.14f, beat(t, 70), f);
        V2 fc{0.25f, 0.05f};
        float fp = SP(V[1] + 0.3, 0.6, t);
        if (fp > 0) {
            V2 q = (p - fc) * (1.f / fp);
            ink(c, rbox(q, {0, -0.02f}, {0.1f, 0.1f}, 0.05f), SKIN);
            for (int k = 0; k < 4; k++) ink(c, rbox(q, {-0.075f + 0.05f * k, 0.07f}, {0.024f, 0.04f}, 0.02f), SKIN, 0.003f);
            ink(c, rbox(q, {-0.11f, -0.01f}, {0.03f, 0.06f}, 0.025f), SKIN, 0.003f);
            ink(c, rbox(q, {0, -0.17f}, {0.07f, 0.06f}, 0.02f), hx(0x3f8fd8));
            tag(c, p, rl::T_FIST, fc + V2{0, -0.3f}, fp, CREAM, INK);
        }
        fill(c, len(p - V2{0.03f, 0.05f}) - 0.03f * SP(PH[1][1], 0.4, t), WHT);
        break; }
    case 2: {  // pumping blood around the body
        V2 bc{0, -0.05f};
        // body outline
        ink(c, len(p - (bc + V2{0, 0.36f})) - 0.08f, hx(0xffd0b8), 0.004f);
        ink(c, rbox(p, bc + V2{0, 0.06f}, {0.15f, 0.2f}, 0.06f), hx(0xffd0b8), 0.004f);
        ink(c, rbox(p, bc + V2{-0.07f, -0.3f}, {0.045f, 0.18f}, 0.04f), hx(0xffd0b8), 0.004f);
        ink(c, rbox(p, bc + V2{0.07f, -0.3f}, {0.045f, 0.18f}, 0.04f), hx(0xffd0b8), 0.004f);
        ink(c, rbox(rot(p - (bc + V2{-0.2f, 0.06f}), -0.25f), {0, 0}, {0.04f, 0.17f}, 0.035f), hx(0xffd0b8), 0.004f);
        ink(c, rbox(rot(p - (bc + V2{0.2f, 0.06f}), 0.25f), {0, 0}, {0.04f, 0.17f}, 0.035f), hx(0xffd0b8), 0.004f);
        V2 h = bc + V2{-0.02f, 0.12f};
        V2 path[][2] = {{h, bc + V2{0, 0.36f}}, {h, bc + V2{-0.24f, -0.08f}}, {h, bc + V2{0.24f, -0.08f}}, {h, bc + V2{-0.07f, -0.45f}}, {h, bc + V2{0.07f, -0.45f}}};
        float g = E(V[2], V[2] + 0.8, t);
        for (int i = 0; i < 5; i++) {
            V2 a = path[i][0], b = path[i][1];
            fill(c, sdSeg(p, a, a + (b - a) * g) - 0.007f, i % 2 ? VEIN : RED, 0.9f);
            for (int k = 0; k < 3; k++) {  // blood cells flowing out
                float u = (float)std::fmod((t - V[2]) * 0.8 + k / 3.0 + i * 0.13, 1.0);
                if (g > u) fill(c, len(p - (a + (b - a) * u)) - 0.012f, hx(0xc0182e));
            }
        }
        Face f = hf(t, true);
        dil(c, p, h, 0.075f, beat(t, 70), f);
        break; }
    case 3: {  // counting: 70 a minute, 1 lakh a day
        ink(c, rbox(p, {0, 0.02f}, {0.4f, 0.1f}, 0.03f), hx(0x1f2a44), 0.004f);
        ecg(c, p, 0.02f, -0.38f, 0.38f, t, 70, hx(0x5dffa0));
        Face f = hf(t, t > PH[3][1]); f.open = t > PH[3][1] && t < PH[3][2];
        dil(c, p, {0, -0.25f}, 0.12f, beat(t, 70), f);
        // ticking counter: 70 per minute shown at 60x speed
        float n = std::min(70.f, (float)std::max(0.0, t - V[3]) * 30.f);
        float cp = SP(V[3] + 0.1, 0.5, t);
        if (cp > 0) {
            ink(c, len(p - V2{0.3f, 0.25f}) - 0.07f * cp, WHT, 0.004f);
            fill(c, sdSeg(p, {0.3f, 0.25f}, V2{0.3f, 0.25f} + rot(V2{0, 0.055f}, -n / 70.f * 2 * (float)PI)) - 0.005f, RED, cp);
            tag(c, p, rl::T_BPM, {0.3f, 0.14f}, cp, CREAM, INK);
        }
        if (t > PH[3][1]) {  // shower of mini hearts
            for (int i = 0; i < 25; i++) {
                float u = (float)std::fmod((t - PH[3][1]) * 0.6 + rnd(i, 81), 1.0);
                V2 o{((float)rnd(i, 82) - 0.5f) * 1.0f, 0.5f - u * 1.0f};
                fill(c, sdHeart(p, o, 0.022f), RED, 0.6f * (1 - u));
            }
        }
        break; }
    case 4: {  // fast while running, slow while sleeping
        bool run = t < PH[4][1];
        float bpm = run ? 130 : 58;
        ink(c, rbox(p, {0, 0.18f}, {0.4f, 0.08f}, 0.03f), hx(0x1f2a44), 0.004f);
        ecg(c, p, 0.18f, -0.38f, 0.38f, t, bpm, run ? hx(0xffd24a) : hx(0x8ab8ff));
        if (!run) c = mix(c, hx(0x5a6aa8), 0.25f * S(PH[4][1], PH[4][1] + 0.5, t));
        Face f = hf(t, !run); f.open = run;
        V2 hc{0, -0.2f + (run ? 0.03f * std::fabs((float)std::sin(t * 9)) : 0.f)};
        dil(c, p, hc, 0.12f, beat(t, bpm), f);
        if (run) {
            for (int k = 0; k < 2; k++) {  // little legs
                float a = (float)std::sin(t * 12 + k * PI) * 0.5f;
                V2 hip = hc + V2{-0.03f + 0.06f * k, -0.12f};
                fill(c, sdSeg(p, hip, hip + rot(V2{0, -0.08f}, a)) - 0.01f, hx(0xc0182e));
            }
            for (int k = 0; k < 3; k++) fill(c, sdSeg(p, hc + V2{-0.17f - 0.04f * k, 0.03f * k - 0.03f}, hc + V2{-0.25f - 0.04f * k, 0.03f * k - 0.03f}) - 0.004f, WHT, 0.8f);
            tag(c, p, rl::T_RUN, hc + V2{0.22f, 0.08f}, 1, YEL, INK);
        } else {
            for (int k = 0; k < 3; k++) {
                float u = (float)std::fmod(t * 0.5 + k / 3.0, 1.0);
                text(c, p, rl::T_SLEEP, hc + V2{0.16f + 0.08f * u, 0.05f + 0.2f * u}, 0.6f + 0.6f * u, WHT, 1 - u);
            }
        }
        break; }
    case 5: {
        sunburst(c, p, {0, 0.0f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.7f, 1.2f, hx(0xfff0f3));
        Face f = hf(t, t < PH[5][3]);
        dil(c, p, {0, -0.02f + 0.02f * std::fabs((float)std::sin(t * 3))}, 0.27f, beat(t, 70), f);
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out25/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
