// s34 "Paani se bijli kaise banti hai?" - flat explainer. Character: Bijlu (a light bulb).
#include "flat.hpp"
#include "timeline34.hpp"
#include "reel34.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 WATER = hx(0x3f9ae8), WATERL = hx(0x9fd6ff), CONC = hx(0xbfc4cf), CONCD = hx(0x9aa0ae), COPPER = hx(0xd9823a),
                ROCKC = hx(0x8a7a6a), GRASS = hx(0x6fbf6a);
static Face bf(double t, bool happy = false) {
    Face f; f.sep = 0.04f; f.er = 0.018f; f.ey = 0.01f; f.my = -0.03f; f.mw = 0.02f; f.happy = happy;
    f.blink = std::fmod(t, 3.0) < 0.12 ? (float)std::sin(PI * std::fmod(t, 3.0) / 0.12) : 0.f;
    return f;
}
// Bijlu: glass bulb with a screw base; glow 0..1
static void bijlu(V3& c, V2 p, V2 o, float s, double t, const Face& f, float glow) {
    V2 q = (p - o) * (1.f / s);
    if (glow > 0) { fill(c, (len(q - V2{0, 0.03f}) - 0.13f - 0.05f * glow) * s, hx(0xfff3a0), 0.35f * glow); sunburst(c, p, o + V2{0, 0.03f * s}, (float)t, 0.3f * glow, 0.25f * s, YEL); }
    if (len(q) > 0.3f) return;
    float db = std::min(len(q - V2{0, 0.03f}) - 0.1f, rbox(q, {0, -0.07f}, {0.05f, 0.04f}, 0.02f));
    ink(c, db * s, mix(hx(0xe8eef8), hx(0xfff07a), glow));
    for (int k = 0; k < 3; k++) ink(c, rbox(q, {0, -0.125f - 0.022f * k}, {0.045f - 0.004f * k, 0.01f}, 0.008f) * s, hx(0x9aa0ae), 0.003f);
    fill(c, (len(q - V2{0, -0.2f}) - 0.012f) * s, INK);
    fill(c, (len(q - V2{-0.045f, 0.075f}) - 0.018f) * s, WHT, 0.8f);
    face(c, q - V2{0, 0.02f}, s, f);
}
static void valley(V3& c, V2 p, float floorY) {
    float wall = 0.1f + 0.35f * sstep(0.15f, 0.6f, std::fabs(p.x));
    fill(c, p.y - (floorY + wall + 0.02f * std::sin(p.x * 13)), ROCKC);
    fill(c, p.y - (floorY + wall + 0.02f * std::sin(p.x * 13)) + 0.02f, hx(0x7a6a5a), 0.0f);
    fill(c, std::fabs(p.y - (floorY + wall + 0.02f * std::sin(p.x * 13))) - 0.012f, GRASS);
}
static void pylon(V3& c, V2 p, V2 b, float h) {
    V2 tp = b + V2{0, h};
    float d = std::min(sdSeg(p, b + V2{-0.04f, 0}, tp), sdSeg(p, b + V2{0.04f, 0}, tp));
    d = std::min(d, sdSeg(p, tp + V2{-0.06f, -0.03f}, tp + V2{0.06f, -0.03f}));
    d = std::min(d, sdSeg(p, b + V2{-0.03f, h * 0.3f}, b + V2{0.03f, h * 0.3f}));
    fill(c, d - 0.004f, DGREY);
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c = vgrad(p, hx(0x5aa6ee), hx(0xd6ecff));
    switch (s.sc) {
    case 0: {
        hills(c, p, -0.25f, GRASS);
        fill(c, std::fabs(p.y + 0.36f - 0.02f * std::sin(p.x * 8 + (float)t)) - 0.03f, WATER);
        ground(c, p, -0.42f, hx(0x5fa456));
        float in = (float)spring(-0.2, 0.9, t);
        Face f = bf(t); f.open = t > PH[0][1] && t < PH[0][1] + 1.2; f.look = {0.3f, 0.5f};
        bijlu(c, p, {0, 0.02f + 0.015f * (float)std::sin(t * 2)}, 1.6f * (0.9f + 0.1f * in), t, f, 0);
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.3f, 0.3f}) - 0.075f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.3f, 0.305f}, qp, BLUE); }
        break; }
    case 1: {  // side view: the dam wall goes up, the lake fills behind it
        float gy = -0.42f;
        fill(c, p.y - gy, hx(0x7a6a5a));
        hills(c, p, -0.3f, GRASS);
        fill(c, p.y - gy, hx(0x7a6a5a));
        float bd = SP(V[1] + 0.2, 0.7, t);
        V2 dt{0.02f, gy + 0.62f * bd};
        float fl = E(V[1] + 0.8, PH[1][2] + 0.8, t);
        float lvl = gy + 0.02f + (dt.y - 0.05f - gy - 0.02f) * fl;
        if (p.x < dt.x - 0.04f && p.y < lvl && p.y > gy) c = mix(WATERL, WATER, sstep(lvl, gy, p.y));
        fill(c, std::max(std::fabs(p.y - lvl - 0.006f * std::sin(p.x * 30 + (float)t * 2)) - 0.004f, p.x - (dt.x - 0.04f)), WHT, fl > 0.02f ? 0.7f : 0.f);
        float dam = std::max(std::max(p.y - dt.y, gy - p.y), std::max(-(p.x - (dt.x - 0.04f)), (p.x - dt.x) - (dt.y - p.y) * 0.55f));
        ink(c, dam, CONC, 0.004f);
        fill(c, std::fabs(p.y - gy - 0.01f - 0.005f * std::sin(p.x * 12 + (float)t)) - 0.012f, WATER, p.x > dt.x + 0.1f ? 1.f : 0.f);
        tag(c, p, rl::T_DAM, dt + V2{0.12f, 0.05f}, SP(V[1] + 0.8, 0.5, t), CREAM, INK);
        Face f = bf(t, true);
        bijlu(c, p, {0.33f, 0.3f}, 0.6f, t, f, 0);
        break; }
    case 2: {  // section: lake -> penstock -> down
        valley(c, p, -0.45f);
        c = vgrad(p, hx(0x5aa6ee), hx(0xd6ecff));
        float gy = -0.42f;
        fill(c, p.y - gy, hx(0x7a6a5a));
        V2 dt{-0.05f, 0.22f};  // dam crest
        float dam = std::max(std::max(p.y - dt.y, gy - p.y), std::max(-(p.x - (dt.x - 0.04f)), (p.x - dt.x) - (dt.y - p.y) * 0.55f));
        // reservoir on the left
        if (p.x < dt.x - 0.04f && p.y < dt.y - 0.03f && p.y > gy) { c = mix(WATERL, WATER, sstep(dt.y, gy, p.y)); }
        fill(c, std::max(std::fabs(p.y - (dt.y - 0.03f) - 0.008f * std::sin(p.x * 30 + (float)t * 2)) - 0.004f, p.x - (dt.x - 0.04f)), WHT, 0.7f);
        ink(c, dam, CONC, 0.004f);
        // penstock from the lake bottom-left through the dam down to the powerhouse
        V2 a{dt.x - 0.04f, -0.12f}, b{0.3f, -0.34f};
        float dp = sdSeg(p, a, b) - 0.03f;
        ink(c, dp, hx(0x5a6070), 0.004f);
        float flow = E(V[2] + 0.2, V[2] + 0.9, t);
        if (dp < -0.008f && flow > 0) {
            V2 d = (b - a) * (1.f / len(b - a));
            float along = (p.x - a.x) * d.x + (p.y - a.y) * d.y;
            if (along < len(b - a) * flow) {
                fill(c, dp + 0.008f, WATER);
                fill(c, std::fabs(std::fmod(along * 25 - (float)t * 12 + 100, 1.f) - 0.5f) - 0.15f, WATERL, 0.7f);
            }
        }
        ink(c, rbox(p, {0.36f, -0.33f}, {0.1f, 0.08f}, 0.01f), hx(0xe6d2b0), 0.004f);  // powerhouse
        ink(c, std::max(std::fabs(p.x - 0.36f) * 0.9f + (p.y + 0.25f) - 0.1f, -(p.y + 0.25f)), RED, 0.004f);
        tag(c, p, rl::T_PIPE, (a + b) * 0.5f + V2{0.08f, 0.08f}, SP(V[2] + 0.6, 0.5, t), CREAM, INK);
        break; }
    case 3: {  // the turbine spins
        c = vgrad(p, hx(0x1d3a6a), hx(0x3a6aa8));
        V2 tc{0, 0.02f};
        float spin = (float)(t - V[3]) * (2.0f + 4.0f * E(V[3], V[3] + 1.5, t));
        float r = len(p - tc);
        ink(c, r - 0.28f, hx(0x4a5068), 0.005f);
        fill(c, r - 0.25f, hx(0x2a3048));
        V2 q = rot(p - tc, -spin);
        for (int k = 0; k < 12; k++) {
            V2 qq = rot(q, -k * (float)PI / 6);
            float d = std::max(std::fabs(qq.y - 0.04f * std::sin(qq.x * 12)) - 0.018f, std::max(0.05f - qq.x, qq.x - 0.23f));
            ink(c, d, hx(0xc9ced9), 0.003f);
        }
        ink(c, r - 0.06f, hx(0xffc83d), 0.004f);
        fill(c, r - 0.02f, INK);
        for (int i = 0; i < 4; i++) {  // water jets hitting the blades
            float u = (float)std::fmod(t * 2 + i / 4.0, 1.0);
            V2 o{-0.5f + 0.25f * u, 0.22f - 0.05f * i};
            fill(c, sdSeg(p, o, o + V2{0.08f, -0.02f}) - 0.012f, WATERL, 0.9f);
        }
        tag(c, p, rl::T_TURB, {0, -0.33f}, SP(V[3] + 0.5, 0.5, t), CREAM, INK);
        break; }
    case 4: {  // generator: spinning magnet inside copper coils
        c = vgrad(p, hx(0x1d2246), hx(0x3a3f7a));
        V2 gc{-0.06f, 0.06f};
        float r = len(p - gc);
        ink(c, r - 0.27f, hx(0x4a5068), 0.005f);
        fill(c, r - 0.24f, hx(0x23263a));
        float spin = (float)(t - SC[4]) * 6;
        for (int k = 0; k < 8; k++) {  // copper coil blocks around
            V2 qq = rot(p - gc, -k * (float)PI / 4);
            float d = rbox(qq, {0.19f, 0}, {0.035f, 0.05f}, 0.01f);
            ink(c, d, COPPER, 0.003f);
            if (d < 0) fill(c, std::fabs(std::fmod(qq.y * 90 + 100, 1.f) - 0.5f) - 0.2f, hx(0xa85a20), 0.6f);
        }
        V2 q = rot(p - gc, -spin);
        float dm = rbox(q, {0, 0}, {0.13f, 0.035f}, 0.015f);
        ink(c, dm, q.x > 0 ? RED : hx(0x3f6fd8), 0.004f);
        text(c, p, rl::T_MAG, gc + rot(V2{0.08f, 0}, spin), 0.8f, WHT);
        text(c, p, rl::T_COIL, gc + rot(V2{-0.08f, 0}, spin), 0.8f, WHT);
        float on = E(PH[4][2], PH[4][2] + 0.4, t);
        if (on > 0) for (int i = 0; i < 10; i++) {  // electricity zipping along a wire to Bijlu
            float u = (float)std::fmod(t * 1.2 + i / 10.0, 1.0);
            V2 a = gc + V2{0.27f, 0.0f}, b{0.36f, -0.22f};
            fill(c, sdSeg(p, a, b) - 0.004f, COPPER);
            fill(c, len(p - (a + (b - a) * u)) - 0.012f, YEL, on);
        }
        Face f = bf(t, on > 0.5f);
        bijlu(c, p, {0.36f, -0.3f}, 0.55f, t, f, on);
        break; }
    case 5: {  // power lines to the house
        sunburst(c, p, {0, 0.1f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.6f, 1.2f, hx(0xfff0a0));
        hills(c, p, -0.25f, GRASS);
        ground(c, p, -0.38f, hx(0x5fa456));
        // dam at left, house at right, pylons in between
        ink(c, std::max(std::fabs(p.x + 0.42f) - 0.08f - (-0.1f - p.y) * 0.25f, std::max(p.y + 0.38f, -0.2f - p.y) * -1.f * 0 + std::max(-0.38f - p.y, p.y + 0.1f)), CONC, 0.004f);
        for (int k = 0; k < 3; k++) pylon(c, p, {-0.24f + 0.2f * k, -0.38f}, 0.3f);
        V2 hs{0.38f, -0.3f};
        ink(c, rbox(p, hs, {0.09f, 0.08f}, 0.01f), hx(0xf2e2c4), 0.004f);
        ink(c, std::max(std::fabs(p.x - hs.x) * 0.9f + (p.y - hs.y - 0.08f) - 0.1f, -(p.y - hs.y - 0.08f)), RED, 0.004f);
        float lit = E(SC[5] + 0.8, SC[5] + 1.4, t);
        fill(c, rbox(p, hs + V2{-0.04f, 0.01f}, {0.025f, 0.025f}, 0.004f), mix(hx(0x3a3f58), YEL, lit));
        fill(c, rbox(p, hs + V2{0.04f, 0.01f}, {0.025f, 0.025f}, 0.004f), mix(hx(0x3a3f58), YEL, lit));
        for (int k = 0; k < 4; k++) {  // wires sagging between pylons, with sparks running
            float x0 = -0.4f + 0.2f * k, x1 = std::min(x0 + 0.2f, 0.33f);
            float yb = -0.08f + 0.0f;
            V2 a{x0, yb + (k == 0 ? -0.15f : 0.f)}, b{x1, k == 3 ? -0.26f : yb};
            float d = 1e9f;
            for (int j = 0; j < 8; j++) { float u0 = j / 8.f, u1 = (j + 1) / 8.f;
                V2 pa = a + (b - a) * u0 - V2{0, 0.03f * 4 * u0 * (1 - u0)}, pb = a + (b - a) * u1 - V2{0, 0.03f * 4 * u1 * (1 - u1)};
                d = std::min(d, sdSeg(p, pa, pb)); }
            fill(c, d - 0.0025f, INK);
            float u = (float)std::fmod(t * 1.5 + k * 0.25, 1.0);
            fill(c, len(p - (a + (b - a) * u - V2{0, 0.03f * 4 * u * (1 - u)})) - 0.012f, YEL);
        }
        tag(c, p, rl::T_HOUSE, hs + V2{0, -0.13f}, SP(SC[5] + 0.8, 0.5, t), CREAM, INK);
        Face f = bf(t, t < PH[5][3]);
        bijlu(c, p, {0.0f, 0.2f + 0.02f * (float)std::sin(t * 2)}, 0.9f, t, f, 1);
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out34/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
