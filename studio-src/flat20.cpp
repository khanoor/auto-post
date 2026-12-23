// s20 "Baarish kaise hoti hai?" - flat explainer. Character: Boondu (a water drop).
#include "flat.hpp"
#include "timeline20.hpp"
#include "reel20.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 DROP = hx(0x4fb3ff);
static void boondu(V3& c, V2 p, V2 ctr, float r, double t, Face f, float alpha = 1, V3 col = DROP) {
    float d = sdDrop(p, ctr, r);
    if (d > 0.02f) return;
    ink(c, d, col, OW, alpha);
    fill(c, len(p - (ctr + V2{-r * 0.45f, r * 0.35f})) - r * 0.16f, WHT, 0.8f * alpha);
    f.blink = std::fmod(t + ctr.x, 3.1) < 0.12 ? (float)std::sin(PI * std::fmod(t + ctr.x, 3.1) / 0.12) : 0.f;
    if (alpha > 0.5f) face(c, (p - ctr) * (0.1f / r), r / 0.1f, f);
}
static Face bf(bool happy = false) { Face f; f.sep = 0.04f; f.er = 0.022f; f.ey = 0.01f; f.my = -0.035f; f.mw = 0.022f; f.happy = happy; return f; }
static void rain(V3& c, V2 p, double t, float amt, float x0, float x1, float ytop) {
    if (amt <= 0) return;
    for (int i = 0; i < 40; i++) {
        float x = x0 + (x1 - x0) * (float)rnd(i, 61);
        float y = ytop - std::fmod((float)rnd(i, 62) * 1.0f + (float)t * 1.4f, 1.0f);
        fill(c, sdSeg(p, {x, y}, {x - 0.01f, y - 0.05f}) - 0.004f, hx(0x9fd6ff), amt);
    }
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c;
    switch (s.sc) {
    case 0: {
        c = vgrad(p, hx(0x4a6a9a), hx(0xa9c6e6));
        ink(c, sdCloud(p, {-0.05f, 0.42f}, 0.09f), hx(0xd9e1ee), 0.004f);
        rain(c, p, t, 0.6f, -0.3f, 0.2f, 0.36f);
        ground(c, p, -0.4f, hx(0x3e9c52));
        float in = (float)spring(-0.2, 0.9, t);
        Face f = bf(); f.look = {0.5f, 0.8f}; f.open = t > PH[0][1] && t < PH[0][1] + 1.2;
        boondu(c, p, {0, -0.05f + 0.01f * (float)std::sin(t * 3)}, 0.12f * (0.9f + 0.1f * in), t, f);
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.26f, 0.2f}) - 0.08f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.26f, 0.205f}, qp, BLUE); }
        break; }
    case 1: {  // evaporation
        c = vgrad(p, hx(0x5d9be6), hx(0xcfe8ff));
        sun(c, p, {-0.34f, 0.34f}, 0.09f, t);
        { Face f; f.sep = 0.055f; f.er = 0.026f; f.ey = 0.02f; f.my = -0.05f; f.mw = 0.032f; f.happy = true; face(c, (p - V2{-0.34f, 0.34f}) * (0.2f / 0.09f), 0.45f, f); }
        for (int i = 0; i < 6; i++) {  // vapour wisps
            float x0 = -0.35f + 0.14f * i, ph = (float)std::fmod(t * 0.5 + rnd(i, 71), 1.0);
            float yy = -0.25f + 0.7f * ph;
            V2 q{x0 + 0.03f * std::sin(yy * 14 + i), yy};
            fill(c, sdSeg(p, q, q + V2{0.015f * std::sin(yy * 9.f), 0.09f}) - 0.012f, WHT, 0.55f * (1 - ph));
        }
        sea(c, p, -0.25f, t);
        float u = E(V[1] + 0.8, SC[2], t);
        Face f = bf(true); f.look = {0, 1};
        boondu(c, p, {0.05f, mixf(-0.33f, 0.25f, u) + 0.01f * (float)std::sin(t * 4)}, 0.08f, t, f, 1, mix(DROP, hx(0xdff1ff), u * 0.6f));
        break; }
    case 2: {  // condensation: drops gather into a cloud
        c = vgrad(p, hx(0x3f6fb8), hx(0xa9cdf0));
        for (int i = 0; i < 8; i++) {  // snowflake-ish cold sparkles
            V2 q{((float)rnd(i, 81) - 0.5f) * 1.0f, 0.1f + 0.4f * (float)rnd(i, 82)};
            float a = (float)t * 0.5f + i;
            for (int k = 0; k < 3; k++) { V2 d = rot(V2{0.018f, 0}, a + k * (float)PI / 3); fill(c, sdSeg(p, q - d, q + d) - 0.003f, WHT, 0.7f); }
        }
        float g = E(V[2] + 0.6, PH[2][1] + 0.6, t);
        ink(c, sdCloud(p, {0.0f, 0.18f}, 0.16f * (0.4f + 0.6f * g)), WHT, 0.004f, std::min(1.f, g * 2));
        for (int i = 0; i < 9; i++) {
            float a = (float)(rnd(i, 83) * 2 * PI);
            V2 start{std::cos(a) * 0.45f, -0.2f + std::sin(a) * 0.2f}, end{0.18f * ((float)rnd(i, 84) - 0.5f), 0.14f + 0.06f * ((float)rnd(i, 85) - 0.5f)};
            float u = E(V[2] + 0.1 * i, PH[2][1] + 0.1 * i, t);
            Face f = bf(); f.look = (end - start) * 3.f;
            boondu(c, p, start + (end - start) * u, 0.035f, t, f, 1 - S(PH[2][1] + 0.3, PH[2][1] + 0.8, t));
        }
        if (g > 0.6f) { Face f = bf(true); f.sep = 0.06f; face(c, (p - V2{0, 0.15f}) * (0.1f / 0.13f), 1.3f, f); }
        break; }
    case 3: {  // drops merge, cloud gets heavy
        c = vgrad(p, hx(0x2f3f63), hx(0x7d8fae));
        float g = E(SC[3], SC[4], t);
        V3 cc = mix(hx(0xe8edf5), hx(0x8b94a8), g);
        ink(c, sdCloud(p, {0.0f, 0.25f}, 0.18f), cc, 0.004f);
        for (int i = 0; i < 6; i++) {
            float a = i * (float)PI / 3 + (float)t * 0.4f;
            float rr = 0.13f * (1 - g);
            Face f = bf(); f.open = g > 0.6f;
            boondu(c, p, V2{0, 0.12f} + V2{std::cos(a) * rr, std::sin(a) * rr * 0.4f}, 0.03f + 0.05f * g, t, f, i == 0 || g < 0.85f ? 1.f : 0.f, mix(DROP, hx(0x2f86e0), g));
        }
        { Face f; f.sep = 0.06f; f.er = 0.022f; f.ey = 0.02f; f.my = -0.03f; f.mw = 0.025f; f.sad = true; face(c, (p - V2{0, 0.3f}) * (0.1f / 0.13f), 1.3f, f); }
        ground(c, p, -0.4f, hx(0x3e7f4a));
        break; }
    case 4: {  // rain!
        c = vgrad(p, hx(0x26324f), hx(0x5d6f8e));
        ink(c, sdCloud(p, {-0.15f, 0.36f}, 0.13f), hx(0x7d879b), 0.004f);
        ink(c, sdCloud(p, {0.2f, 0.3f}, 0.11f), hx(0x8b94a8), 0.004f);
        rain(c, p, t, S(V[4], PH[4][1], t), -0.5f, 0.5f, 0.3f);
        ground(c, p, -0.4f, hx(0x3e9c52));
        for (int k = 0; k < 3; k++) {  // puddle splashes on each "tap"
            double tk = PH[4][1 + k]; float g = (float)(t - tk);
            if (g > 0 && g < 0.6f) fill(c, std::fabs(len(V2{(p.x + 0.25f - 0.25f * k) / 2.5f, p.y + 0.4f}) - 0.02f - 0.05f * g) - 0.004f, WHT, 1 - g / 0.6f);
            tag(c, p, rl::TAP, {-0.25f + 0.25f * k, 0.08f + 0.05f * (k % 2)}, SP(tk, 0.4, t) * (1 - S(tk + 1.0, tk + 1.3, t)), CREAM, BLUE);
        }
        Face f = bf(); f.open = true; f.look = {0, -1};
        float u = E(V[4] + 0.2, SC[5], t);
        boondu(c, p, {0.0f, mixf(0.15f, -0.28f, u)}, 0.08f, t, f);
        break; }
    case 5: {  // the water cycle
        c = vgrad(p, hx(0x3f7fd6), hx(0xbfe0ff));
        sunburst(c, p, {0, 0.05f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.8f, 1.2f, hx(0xffe27a));
        sun(c, p, {-0.36f, 0.4f}, 0.07f, t);
        ink(c, sdCloud(p, {0.3f, 0.36f}, 0.08f), WHT, 0.004f);
        rain(c, p, t, 0.8f, 0.22f, 0.42f, 0.28f);
        // river from the mountain back to the sea
        const V2 mtn[3] = {{0.18f, -0.25f}, {0.56f, -0.25f}, {0.4f, 0.08f}};
        ink(c, sdPoly(mtn, 3, p), hx(0x7d6a8f));
        float rv = std::fabs(p.y + 0.27f + 0.03f * std::sin(p.x * 12)) - 0.014f;
        if (p.x > -0.1f && p.x < 0.35f) ink(c, rv, hx(0x5fb0ff), 0.003f);
        sea(c, p, -0.3f, t);
        float a0 = SP(SC[5] + 0.3, 0.6, t), a1 = SP(SC[5] + 0.85, 0.6, t), a2 = SP(SC[5] + 1.4, 0.6, t), a3 = SP(SC[5] + 1.95, 0.6, t);
        arrow(c, p, {-0.3f, -0.2f}, {-0.3f, -0.2f + 0.4f * a0}, 0.01f, WHT, a0 > 0.01f ? 1.f : 0.f);
        arrow(c, p, {-0.25f, 0.33f}, {-0.25f + 0.4f * a1, 0.36f}, 0.01f, WHT, a1 > 0.01f ? 1.f : 0.f);
        arrow(c, p, {0.32f, 0.22f}, {0.32f, 0.22f - 0.3f * a2}, 0.01f, WHT, a2 > 0.01f ? 1.f : 0.f);
        arrow(c, p, {0.2f, -0.25f}, {0.2f - 0.3f * a3, -0.27f}, 0.01f, WHT, a3 > 0.01f ? 1.f : 0.f);
        tag(c, p, rl::T_RIVER, {0.12f, -0.2f}, a3, CREAM, BLUE);
        Face f = bf(true);
        boondu(c, p, {-0.04f, 0.0f + 0.03f * std::fabs((float)std::sin(t * 4))}, 0.09f, t, f);
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out20/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
