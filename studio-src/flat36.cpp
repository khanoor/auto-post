// s36 "Machhli paani mein saans kaise leti hai?" - flat explainer. Character: Machhu (a little orange fish).
#include "flat.hpp"
#include "timeline36.hpp"
#include "reel36.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 FISH = hx(0xff8a2a), FISHL = hx(0xffb36a), SAND = hx(0xe8cf8f), WEED = hx(0x3fae6a), GILLR = hx(0xe0414f), SKIN = hx(0xf2c29a);
static float ell(V2 v, V2 cc, V2 r) { V2 d{(v.x - cc.x) / r.x, (v.y - cc.y) / r.y}; return (len(d) - 1) * std::min(r.x, r.y); }
static void bubble(V3& c, V2 p, V2 ctr, float r, float a = 0.8f) {
    if (len(p - ctr) > r + 0.01f) return;
    fill(c, std::fabs(len(p - ctr) - r) - 0.0025f, WHT, a);
    fill(c, len(p - ctr - V2{-r * 0.35f, r * 0.35f}) - r * 0.22f, WHT, a);
}
static V3 underwater(V2 p, double t) {
    V3 c = vgrad(p, hx(0x4fb8ea), hx(0x0d3a6e), 0.9f, -0.9f);
    for (int k = 0; k < 5; k++) {  // light rays from the surface
        float x0 = -0.5f + 0.25f * k + 0.04f * (float)std::sin(t * 0.5 + k);
        fill(c, std::fabs(p.x - x0 - (0.9f - p.y) * 0.18f) - 0.03f - (0.9f - p.y) * 0.03f, WHT, 0.06f * sstep(-0.6f, 0.8f, p.y));
    }
    ground(c, p, -0.42f, SAND);
    for (int k = 0; k < 4; k++) {  // seaweed
        float x0 = k < 2 ? -0.5f + 0.08f * k : 0.42f + 0.07f * (k - 2), h = 0.32f + 0.06f * (k % 2);
        float u = (p.y + 0.42f) / h;
        if (u > 0 && u < 1) fill(c, std::fabs(p.x - x0 - 0.035f * u * (float)std::sin(p.y * 12 + t * 2 + k)) - 0.022f * (1 - u * 0.7f), WEED);
    }
    for (int k = 0; k < 10; k++) {  // rising bubbles
        float u = (float)std::fmod(t * 0.12 * (1 + 0.3 * (k % 3)) + rnd(k, 7), 1.0);
        bubble(c, p, {-0.5f + 0.11f * k + 0.015f * (float)std::sin(t * 3 + k), -0.4f + 1.3f * u}, 0.008f + 0.006f * (k % 3), 0.6f);
    }
    return c;
}
// Machhu: side view, facing dir (+1 right), s = scale. mouth/gill 0..1 open, mood: 0 ok, 1 happy, -1 sad
static void machhu(V3& c, V2 p, V2 o, float s, double t, float dir, float mouth, float gill, int mood, float ang = 0) {
    V2 q = rot((p - o) * (1.f / s), -ang); q.x *= dir;
    if (len(q) > 0.45f) return;
    float wag = 0.25f * (float)std::sin(t * 6);
    V2 tq = rot(q - V2{-0.17f, 0}, -wag);
    V2 tri[3] = {{0.02f, 0}, {-0.16f, 0.12f}, {-0.16f, -0.12f}};
    ink(c, sdPoly(tri, 3, tq) * s - 0.006f, FISH);
    V2 df[3] = {{-0.1f, 0.09f}, {0.07f, 0.11f}, {-0.06f, 0.2f}};
    ink(c, sdPoly(df, 3, q) * s - 0.004f, FISH);
    float b = ell(q, {0, 0}, {0.21f, 0.13f});
    ink(c, b * s, FISH);
    if (b < 0) {
        fill(c, std::max(b, -(q.y + 0.05f)) * s, FISHL);
        for (int k = 0; k < 2; k++) { float xs = -0.12f + 0.1f * k + 0.01f * std::sin(q.y * 30); ink(c, std::max(b + 0.003f, std::fabs(q.x - xs) - 0.018f) * s, WHT, 0.003f); }
        // gill slit, with red gill fringe showing when it opens
        float ga = len(q - V2{-0.03f, 0}) - 0.115f;
        bool arc = q.x > 0.05f && std::fabs(q.y) < 0.085f;
        if (arc && gill > 0) fill(c, std::max(std::fabs(ga - 0.012f * gill) - 0.012f * gill, -b - 0.01f) * s, GILLR);
        if (arc) fill(c, (std::fabs(ga) - 0.004f) * s, INK);
    }
    V2 pf = rot(q - V2{0.02f, -0.06f}, 0.5f + 0.3f * (float)std::sin(t * 5));
    ink(c, ell(pf, {-0.04f, 0}, {0.05f, 0.022f}) * s, FISHL, 0.003f);
    // face
    V2 e{0.12f, 0.035f};
    float bl = std::fmod(t, 2.9) < 0.12 ? 0.9f : 0.f;
    V2 eq = q - e; eq.y /= std::max(0.1f, 1 - bl);
    ink(c, (len(eq) - 0.03f) * s, WHT, 0.003f);
    fill(c, (len(eq - V2{0.008f, -0.002f}) - 0.015f) * s, INK);
    fill(c, (len(eq - V2{0.003f, 0.007f}) - 0.005f) * s, WHT);
    if (mood < 0) fill(c, sdSeg(q, e + V2{-0.03f, 0.05f}, e + V2{0.03f, 0.035f}) * s - 0.004f, INK);
    fill(c, (len(q - V2{0.1f, -0.025f}) - 0.018f) * s, PINK, 0.7f);
    V2 m = q - V2{0.19f, -0.025f};
    if (mouth > 0.05f) ink(c, (len(m) - 0.022f * mouth) * s, hx(0x7a2630), 0.003f);
    else {
        float r = 0.025f, d = mood < 0 ? ((m.y > 0) ? std::fabs(len(m - V2{0, -0.025f}) - r) - 0.005f : 1.f) : ((m.y < 0.005f) ? std::fabs(len(m - V2{0, 0.015f}) - r) - 0.005f : 1.f);
        if (std::fabs(m.x) < 0.03f) fill(c, d * s, INK);
    }
}
static void o2(V3& c, V2 p, V2 ctr, float r, V3 col = hx(0xdff4ff)) {
    if (len(p - ctr) > r + 0.01f) return;
    ink(c, len(p - ctr) - r, col, 0.003f);
    text(c, p, rl::T_O2, ctr, r / 0.032f * 0.85f, hx(0x1f5fa8));
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c = underwater(p, t);
    switch (s.sc) {
    case 0: {
        float in = SP(0.0, 0.8, t);
        machhu(c, p, {-0.02f + 0.02f * (float)std::sin(t * 1.3), 0.0f + 0.02f * (float)std::sin(t * 2)}, 1.55f * (0.85f + 0.15f * in), t, 1,
               t > PH[0][1] && t < PH[0][1] + 1.2 ? 0.8f : 0.f, 0.3f, 0);
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.3f, 0.33f}) - 0.075f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.3f, 0.335f}, qp, BLUE); }
        break; }
    case 1: {  // air has lots of oxygen, water a little
        float sy = 0.12f + 0.01f * (float)std::sin(p.x * 10 + t * 2);
        if (p.y > sy) {
            c = vgrad(p, hx(0x8fd0ff), hx(0xe6f6ff), 0.5f, 0.1f);
            fill(c, sdCloud(p, {0.3f, 0.42f}, 0.04f), WHT);
            // a kid breathing in
            V2 h{-0.3f, 0.33f};
            fill(c, len(p - (h + V2{0, -0.12f})) - 0.06f, hx(0x2f80ed));
            ink(c, len(p - h) - 0.075f, SKIN);
            fill(c, std::max(len(p - h) - 0.078f, (h.y + 0.02f) - p.y + 0.02f * std::sin(p.x * 60)), INK);
            Face f; f.sep = 0.028f; f.er = 0.012f; f.ey = -0.005f; f.my = -0.04f; f.mw = 0.015f; f.happy = true;
            face(c, p - h, 1.f, f);
        }
        fill(c, std::fabs(p.y - sy) - 0.004f, WHT, 0.9f);
        float a1 = E(PH[1][1], PH[1][1] + 1, t), a2 = E(PH[1][3], PH[1][3] + 1, t);
        for (int k = 0; k < 9; k++) {
            V2 q{-0.12f + 0.08f * (k % 5) + 0.02f * (float)std::sin(t * 1.5 + k), 0.2f + 0.08f * (k / 5) + 0.02f * (float)std::cos(t * 1.2 + k)};
            if (a1 > k / 9.f) o2(c, p, q, 0.032f);
        }
        for (int k = 0; k < 3; k++) {
            V2 q{-0.3f + 0.25f * k + 0.03f * (float)std::sin(t + k), -0.05f - 0.08f * (k % 2)};
            if (a2 > k / 3.f) o2(c, p, q, 0.026f, hx(0xbfe6ff));
        }
        machhu(c, p, {0.22f + 0.03f * (float)std::sin(t), -0.25f}, 0.75f, t, -1, 0, 0.3f, 1);
        tag(c, p, rl::T_AIR, {0.38f, 0.22f}, SP(PH[1][1], 0.5, t), CREAM, INK);
        tag(c, p, rl::T_WATER, {-0.32f, -0.22f}, SP(PH[1][2], 0.5, t), CREAM, INK);
        break; }
    case 2: {  // water in through the mouth, out through the gills
        float br = (float)(0.5 + 0.5 * std::sin(t * 4));
        V2 o{0.0f, 0.02f};
        float fs = 1.35f;
        for (int k = 0; k < 14; k++) {  // incoming stream
            float u = (float)std::fmod(t * 0.7 + k / 14.0, 1.0);
            V2 a{0.58f, 0.0f}, b = o + V2{0.2f * fs, -0.02f * fs};
            fill(c, len(p - (a + (b - a) * u)) - 0.011f, hx(0xbfe9ff), 0.9f * (1 - u * 0.3f));
        }
        if (t > PH[2][1] - 0.5) for (int k = 0; k < 12; k++) {  // outgoing from the gills
            float u = (float)std::fmod(t * 0.6 + k / 12.0, 1.0);
            V2 a = o + V2{0.08f * fs, -0.06f * fs}, b{0.05f, -0.38f};
            fill(c, len(p - (a + (b - a) * u + V2{0.02f * (float)std::sin(u * 9), 0})) - 0.01f, hx(0xbfe9ff), 0.8f * (1 - u));
        }
        machhu(c, p, o, fs, t, 1, br, 1 - br, 0);
        arrow(c, p, {0.56f, 0.12f}, {0.36f, 0.07f}, 0.01f, YEL, SP(V[2] + 0.4, 0.5, t));
        arrow(c, p, {0.1f, -0.12f}, {0.12f, -0.3f}, 0.01f, YEL, SP(PH[2][1], 0.5, t));
        tag(c, p, rl::T_IN, {0.36f, 0.2f}, SP(V[2] + 0.6, 0.5, t), CREAM, INK);
        tag(c, p, rl::T_OUT, {-0.12f, -0.33f}, SP(PH[2][1] + 0.2, 0.5, t), CREAM, INK);
        break; }
    case 3: {  // gill close-up: oxygen goes into the blood
        c = vgrad(p, hx(0x2a5a8a), hx(0x123050), 0.6f, -0.6f);
        for (int a = 0; a < 3; a++) {
            float y0 = 0.3f - 0.24f * a;
            for (int k = 0; k < 10; k++) {  // water flow between the arches
                float u = (float)std::fmod(t * 0.35 + k / 10.0 + a * 0.13, 1.0);
                fill(c, len(p - V2{-0.6f + 1.2f * u, y0 - 0.13f + 0.01f * (float)std::sin(u * 20)}) - 0.008f, hx(0x9fd6ff), 0.7f);
            }
            fill(c, std::max(std::fabs(p.y - y0) - 0.014f, std::fabs(p.x) - 0.48f), hx(0xb52a3a));
            float fx = std::fmod(p.x + 10.f, 0.035f) - 0.0175f;
            float fil = std::max(std::fabs(fx) - 0.008f, std::max(p.y - y0, (y0 - 0.085f) - p.y));
            ink(c, std::max(fil, std::fabs(p.x) - 0.47f), GILLR, 0.0025f);
            float pulse = (float)std::fmod(p.x * 3 - t * 1.5 + 10, 1.0);
            fill(c, std::max(std::fabs(p.y - y0) - 0.005f, std::fabs(p.x) - 0.47f), hx(0xff7080), 0.6f * sstep(0.7f, 1.f, pulse));
            for (int j = 0; j < 4; j++) {  // O2 hopping into the blood
                float u = (float)std::fmod(t * 0.6 + j * 0.25 + a * 0.4, 1.0);
                V2 q{-0.36f + 0.24f * j, y0 - 0.15f + 0.12f * u};
                float al = 1 - sstep(0.75f, 1.f, u);
                if (al > 0 && len(p - q) < 0.03f) { V3 cc = c; o2(cc, p, q, 0.022f, mix(hx(0xdff4ff), hx(0xff9aa6), u)); c = mix(c, cc, al); }
            }
        }
        tag(c, p, rl::T_GILL, {0, -0.36f}, SP(V[3] + 0.3, 0.5, t), CREAM, INK);
        break; }
    case 4: {  // out of water the gills stick together and dry
        c = vgrad(p, hx(0x7cc6ff), hx(0xfff1d0), 0.8f, -0.2f);
        sun(c, p, {0.33f, 0.36f}, 0.06f, t);
        sea(c, p, -0.2f, t);
        fill(c, p.y - (-0.25f + 0.08f * std::sin(p.x * 3 + 1.5f) - 0.15f * sstep(0.1f, -0.5f, p.x)), SAND);
        ground(c, p, -0.42f, hx(0xdcbf7c));
        V2 o{-0.08f, -0.18f};
        float gasp = (float)std::max(0.0, std::sin(t * 2.5));
        machhu(c, p, o, 1.2f, t * 0.2, 1, gasp, 0, -1, -0.12f);
        for (int k = 0; k < 3; k++) {
            float u = (float)std::fmod(t * 0.8 + k * 0.33, 1.0);
            fill(c, sdDrop(p, o + V2{0.05f + 0.08f * k, 0.22f - 0.12f * u}, 0.012f), hx(0x9fd6ff), 1 - u);
        }
        for (int k = 0; k < 3; k++) {  // heat waves
            float xx = -0.35f + 0.3f * k;
            fill(c, std::max(std::fabs(p.x - xx - 0.015f * std::sin(p.y * 40 - (float)t * 4)) - 0.004f, std::fabs(p.y - 0.25f) - 0.06f), hx(0xffb020), 0.6f);
        }
        float xa = SP(PH[4][1], 0.5, t);
        if (xa > 0) { V2 xc{0.3f, 0.05f}; float d = std::min(sdSeg(p, xc + V2{-0.06f, -0.06f} * xa, xc + V2{0.06f, 0.06f} * xa), sdSeg(p, xc + V2{-0.06f, 0.06f} * xa, xc + V2{0.06f, -0.06f} * xa)); ink(c, d - 0.016f, RED, 0.004f); }
        break; }
    case 5: {  // water is home
        sunburst(c, p, {0, 0.5f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.35f, 1.4f, hx(0xbfe9ff));
        machhu(c, p, {-0.32f + 0.05f * (float)std::sin(t * 1.1), -0.2f}, 0.55f, t * 1.2, 1, 0, 0.3f, 1);
        machhu(c, p, {0.33f, -0.28f + 0.02f * (float)std::sin(t * 1.7)}, 0.5f, t * 1.4, -1, 0, 0.3f, 1);
        machhu(c, p, {0.0f + 0.03f * (float)std::sin(t), 0.08f + 0.03f * (float)std::sin(t * 2)}, 1.3f, t, 1, 0, 0.4f, t < PH[5][1] ? 1 : 0);
        for (int k = 0; k < 4; k++) { float u = (float)std::fmod(t * 0.5 + k * 0.25, 1.0); bubble(c, p, {0.28f + 0.02f * (float)std::sin(t * 4 + k), 0.06f + 0.35f * u}, 0.012f + 0.006f * k, 1 - u); }
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out36/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
