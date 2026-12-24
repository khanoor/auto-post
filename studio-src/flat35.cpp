// s35 "Titli kaise banti hai?" - flat explainer. Character: Rangoli (a caterpillar that becomes a butterfly).
#include "flat.hpp"
#include "timeline35.hpp"
#include "reel35.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 LEAF = hx(0x5fbf4a), LEAFD = hx(0x3f8f34), CAT = hx(0x9ad94f), CAT2 = hx(0xb4e46a), CATD = hx(0x5f9a30),
                PUP = hx(0x7ccf6a), GOLD = hx(0xf2c94c), BARK = hx(0x8a5a3a), GRASS = hx(0x6fbf6a), SHELL = hx(0xf6efd8);
static Face cf(double t, bool happy = false) {
    Face f; f.sep = 0.04f; f.er = 0.021f; f.ey = 0.012f; f.my = -0.035f; f.mw = 0.022f; f.happy = happy;
    f.blink = std::fmod(t, 3.1) < 0.12 ? (float)std::sin(PI * std::fmod(t, 3.1) / 0.12) : 0.f;
    return f;
}
// face for a round head of radius R at ctr
static void faceOn(V3& c, V2 p, V2 ctr, float R, const Face& f) { face(c, (p - ctr) * (0.1f / R), R / 0.1f, f); }
static float sdLeaf(V2 q, float L, float W) { float R = (L * L + W * W) / (2 * W); return len(V2{std::fabs(q.x), std::fabs(q.y) + (R - W)}) - R; }
static float ell(V2 v, V2 cc, V2 r) { V2 d{(v.x - cc.x) / r.x, (v.y - cc.y) / r.y}; return (len(d) - 1) * std::min(r.x, r.y); }
static void leaf(V3& c, V2 p, V2 ctr, float ang, float L, float W, V3 col) {
    V2 q = rot(p - ctr, -ang);
    float d = sdLeaf(q, L, W);
    ink(c, d, col);
    if (d < 0) {
        fill(c, std::max(std::fabs(q.y) - 0.004f, std::fabs(q.x) - L * 0.92f), LEAFD);
        for (int k = -3; k <= 3; k++) { V2 a{k * L * 0.22f, 0}; fill(c, std::min(sdSeg(q, a, a + V2{L * 0.16f, W * 0.6f}), sdSeg(q, a, a + V2{L * 0.16f, -W * 0.6f})) - 0.0025f, LEAFD, 0.7f); }
    }
}
// Rangoli: head at o, body trails behind along -dir; s = scale, n segments
static void rangoli(V3& c, V2 p, V2 o, V2 dir, float s, int n, float fat, double t, const Face& f, float al = 1) {
    if (al <= 0) return;
    if (len(p - o) > s * (0.075f * fat * n + 0.2f)) return;
    V3 c0 = c;
    V2 nrm{-dir.y, dir.x};
    for (int i = n; i >= 1; i--) {
        float w = 0.012f * std::sin((float)t * 6 - i * 0.9f);
        V2 ci = o - dir * (s * 0.07f * fat * i) + nrm * (s * w);
        float r = s * 0.058f * fat * (1 - 0.035f * i);
        fill(c, len(p - (ci - nrm * (r * 0.95f))) - r * 0.24f, CATD);
        ink(c, len(p - ci) - r, i % 2 ? CAT : CAT2);
        fill(c, len(p - (ci + nrm * (r * 0.4f))) - r * 0.2f, YEL);
    }
    float hr = s * 0.068f * fat;
    for (int k = -1; k <= 1; k += 2) {
        V2 a = o + nrm * (hr * 0.75f) + dir * (k * hr * 0.35f), b = a + nrm * (hr * 0.75f) + dir * (k * hr * 0.3f);
        fill(c, sdSeg(p, a, b) - 0.0035f, INK); fill(c, len(p - b) - hr * 0.13f, RED);
    }
    ink(c, len(p - o) - hr, CAT2);
    faceOn(c, p, o, hr, f);
    if (al < 1) c = mix(c0, c, al);
}
static void butterfly(V3& c, V2 p, V2 o, float s, double t, float flap, const Face& f) {
    V2 q = (p - o) * (1.f / s);
    if (len(q) > 0.5f) return;
    V2 w{std::fabs(q.x) / std::max(0.15f, flap), q.y};
    float up = ell(w, {0.17f, 0.09f}, {0.17f, 0.13f}), lo = ell(w, {0.12f, -0.1f}, {0.11f, 0.1f});
    ink(c, lo * s, YEL);
    fill(c, ell(w, {0.13f, -0.12f}, {0.045f, 0.04f}) * s, hx(0x8e44ad));
    ink(c, up * s, ORNG);
    fill(c, ell(w, {0.15f, 0.08f}, {0.07f, 0.055f}) * s, hx(0xe74c3c));
    fill(c, std::max(up, -(up + 0.022f)) * s, INK, 0.85f);
    fill(c, (len(w - V2{0.26f, 0.15f}) - 0.02f) * s, WHT);
    fill(c, (len(w - V2{0.21f, 0.2f}) - 0.014f) * s, WHT);
    fill(c, (len(w - V2{0.3f, 0.08f}) - 0.012f) * s, WHT);
    ink(c, rbox(q, {0, -0.05f}, {0.025f, 0.13f}, 0.025f) * s, hx(0x4a3a5a));
    for (int k = -1; k <= 1; k += 2) { fill(c, (sdSeg(q, {k * 0.02f, 0.13f}, {k * 0.08f, 0.27f}) - 0.005f) * s, INK); fill(c, (len(q - V2{k * 0.08f, 0.27f}) - 0.014f) * s, INK); }
    ink(c, (len(q - V2{0, 0.1f}) - 0.06f) * s, hx(0x6a5a7a));
    faceOn(c, p, o + V2{0, 0.1f * s}, 0.06f * s, f);
}
static void flower(V3& c, V2 p, V2 ctr, float r, V3 col, float sway) {
    fill(c, sdSeg(p, ctr, V2{ctr.x, -0.44f}) - 0.006f, LEAFD);
    V2 q = p - ctr; if (len(q) > r * 2.2f) return;
    for (int k = 0; k < 5; k++) { V2 pc = rot(V2{0, r}, k * 1.2566f + sway); ink(c, len(q - pc) - r * 0.62f, col, 0.003f); }
    ink(c, len(q) - r * 0.5f, YEL, 0.003f);
}
static void pupa(V3& c, V2 p, V2 ctr, float r, float cover, bool split = false) {
    float d = sdDrop(p, ctr, r);
    float cut = ctr.y + 2.1f * r - cover * 3.3f * r;  // covered from the top down
    float dd = std::max(d, cut - p.y);
    ink(c, dd, split ? hx(0xb9d9a0) : PUP);
    if (dd < 0) {
        for (int k = 1; k < 4; k++) fill(c, std::fabs(p.y - (ctr.y + r * (0.9f - 0.55f * k))) - 0.003f, hx(0x5aa84c), 0.7f);
        for (int k = -1; k <= 1; k += 2) fill(c, len(p - (ctr + V2{k * r * 0.45f, r * 0.65f})) - r * 0.07f, GOLD);
        if (split) fill(c, sdSeg(p, ctr + V2{0, -r}, ctr + V2{0, r * 1.2f}) - 0.01f, hx(0x3a5a34));
    }
}
static V3 garden(V2 p, double t) {
    V3 c = vgrad(p, hx(0x6fb8f0), hx(0xd8f0ff));
    fill(c, sdCloud(p, {-0.32f + 0.01f * (float)t, 0.44f}, 0.05f), WHT, 0.9f);
    fill(c, sdCloud(p, {0.34f - 0.008f * (float)t, 0.38f}, 0.04f), WHT, 0.9f);
    hills(c, p, -0.18f, hx(0x9ad88a));
    hills(c, p + V2{0.4f, 0}, -0.3f, GRASS);
    ground(c, p, -0.42f, hx(0x5fa456));
    return c;
}
static void sparkle(V3& c, V2 p, V2 ctr, float r, float a) {
    if (a <= 0) return;
    V2 q = p - ctr; q.x = std::fabs(q.x); q.y = std::fabs(q.y);
    float d = std::pow(q.x, 0.5f) + std::pow(q.y, 0.5f) - std::sqrt(r);
    fill(c, d * 0.1f, WHT, a);
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c = garden(p, t);
    switch (s.sc) {
    case 0: {
        ink(c, sdSeg(p, {-0.7f, -0.02f}, {0.6f, -0.12f}) - 0.018f, BARK);
        leaf(c, p, {-0.02f, -0.12f}, -0.08f, 0.4f, 0.12f, LEAF);
        Face f = cf(t); f.open = t > PH[0][1] && t < PH[0][1] + 1.3; f.look = {0.4f, 0.6f};
        float in = SP(0.0, 0.8, t);
        rangoli(c, p, {0.2f, 0.07f}, {1, 0}, 1.25f * (0.85f + 0.15f * in), 6, 1.f, t, f);
        float qp = SP(PH[0][1], 0.6, t);
        if (qp > 0) { ink(c, len(p - V2{0.3f, 0.33f}) - 0.075f * qp, WHT, 0.003f); text(c, p, rl::QM, {0.3f, 0.335f}, qp, BLUE); }
        break; }
    case 1: {  // a tiny egg on a leaf
        leaf(c, p, {0, -0.1f}, 0.08f, 0.56f, 0.2f, LEAF);
        float e = SP(V[1] - 0.1, 0.7, t);
        V2 ec{0.04f, -0.02f};
        if (e > 0) {
            float d = ell(p, ec, {0.065f * e, 0.085f * e});
            fill(c, ell(p, ec + V2{0.008f, -0.01f}, {0.065f * e, 0.085f * e}), V3{0, 0, 0}, 0.2f);
            ink(c, d, SHELL);
            for (int k = 0; k < 6; k++) fill(c, (len(p - (ec + V2{0.03f * std::cos(k * 1.1f), 0.05f * std::sin(k * 1.7f)} * e)) - 0.006f * e), hx(0xe6dcbc));
            Face f = cf(t, true); f.cheek = 0.8f;
            faceOn(c, p, ec + V2{0, -0.01f * e}, 0.07f * e, f);
        }
        for (int k = 0; k < 4; k++) sparkle(c, p, ec + rot(V2{0.13f, 0}, k * 1.57f + (float)t * 0.7f), 0.012f, 0.8f * e * (0.5f + 0.5f * (float)std::sin(t * 4 + k)));
        tag(c, p, rl::T_EGG, ec + V2{0, 0.15f}, SP(V[1] + 0.8, 0.5, t), CREAM, INK);
        break; }
    case 2: {  // the caterpillar hatches and eats and eats
        V2 lc{0, -0.16f};
        float nb = clampf((float)(t - V[2] - 1.2) * 1.4f, 0, 5);
        float d = sdLeaf(p - lc, 0.56f, 0.2f);
        for (int k = 0; k < 5; k++) if (nb > k) d = std::max(d, -(len(p - V2{0.42f - 0.1f * k, 0.035f}) - 0.055f * std::min(1.f, nb - k)));
        ink(c, d, LEAF);
        if (d < 0) fill(c, std::max(std::fabs(p.y - lc.y) - 0.004f, std::fabs(p.x) - 0.5f), LEAFD);
        V2 sc{-0.36f, 0.0f};  // broken egg shell
        for (int k = -1; k <= 1; k += 2) {
            V2 hc = sc + V2{k * 0.045f, 0};
            float hd = std::max(ell(p, hc, {0.045f, 0.06f}), p.y - (hc.y + 0.01f + 0.012f * std::fabs(std::sin(p.x * 120))));
            ink(c, hd, SHELL);
        }
        float g = E(V[2] + 0.6, PH[2][2] + 0.8, t);
        int n = 3 + (int)(4 * g);
        Face f = cf(t); f.open = std::fmod(t * 3.0, 1.0) < 0.5 && t > V[2] + 1.0; f.look = {0.8f, 0.2f};
        rangoli(c, p, {0.3f - 0.06f * std::min(nb, 3.f), 0.07f + 0.03f * g}, {1, 0}, 0.95f, n, 0.8f + 0.4f * g, t, f);
        break; }
    case 3: {  // it hangs from a twig and wraps itself in a shell: the pupa
        ink(c, sdSeg(p, {-0.7f, 0.33f}, {0.45f, 0.29f}) - 0.016f, BARK);
        leaf(c, p, {0.33f, 0.36f}, 0.5f, 0.12f, 0.05f, LEAF);
        float wr = E(V[3] + 0.6, PH[3][2] + 0.3, t);
        Face f = cf(t, wr > 0.6f);
        V2 hc{0.02f, -0.1f};
        rangoli(c, p, hc, {0, -1}, 1.0f, 5, 1.05f, t * 0.3, f, 1 - sstep(0.85f, 1.f, wr));
        fill(c, sdSeg(p, {0.02f, 0.31f}, {0.02f, 0.22f}) - 0.004f, WHT, 0.9f);
        pupa(c, p, {0.02f, -0.06f}, 0.13f, wr);
        if (wr > 0.9f) { Face g = cf(t, true); faceOn(c, p, {0.02f, -0.04f}, 0.08f, g); }
        tag(c, p, rl::T_PUPA, {0.3f, -0.08f}, SP(PH[3][2], 0.5, t), CREAM, INK);
        break; }
    case 4: {  // inside the pupa everything changes
        ink(c, sdSeg(p, {-0.7f, 0.42f}, {0.7f, 0.4f}) - 0.016f, BARK);
        V2 pc{0, -0.12f};
        float r = 0.22f, dP = sdDrop(p, pc, r);
        ink(c, dP, PUP);
        float a = E(V[4] + 0.3, V[5] - 0.3, t);
        if (dP < -0.015f) {
            V3 in = mix(hx(0xd9f2c8), hx(0xfff3c0), a);
            V3 c2 = in;
            for (int k = 0; k < 16; k++) {
                float ang = (float)t * (1.5f + 0.1f * k) + k * 0.4f, rr = 0.03f + 0.012f * (k % 8);
                fill(c2, len(p - (pc + V2{rr * std::cos(ang), 0.05f + rr * 1.3f * std::sin(ang)})) - 0.012f, RAINBOW[k % 7], 1 - 0.8f * a);
            }
            Face f = cf(t, true);
            butterfly(c2, p, pc + V2{0, 0.06f}, 0.5f * (0.6f + 0.4f * a), t, 0.6f, f);
            V3 c3 = in;
            for (int k = 0; k < 16; k++) {
                float ang = (float)t * (1.5f + 0.1f * k) + k * 0.4f, rr = 0.03f + 0.012f * (k % 8);
                fill(c3, len(p - (pc + V2{rr * std::cos(ang), 0.05f + rr * 1.3f * std::sin(ang)})) - 0.012f, RAINBOW[k % 7]);
            }
            c = mix(c3, c2, a);
            fill(c, std::fabs(dP + 0.015f) - 0.004f, hx(0x5aa84c));
        }
        fill(c, sdSeg(p, {0, 0.41f}, {0, 0.33f}) - 0.004f, WHT, 0.9f);
        for (int k = 0; k < 6; k++) {
            V2 sp{-0.35f + 0.14f * k, 0.1f + 0.18f * (float)std::sin(k * 2.3f)};
            sparkle(c, p, sp, 0.014f, (float)(0.5 + 0.5 * std::sin(t * 5 + k * 1.3)));
        }
        break; }
    case 5: {  // out comes a colourful butterfly
        sunburst(c, p, {0, 0.12f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.55f, 1.2f, hx(0xfff0a0));
        flower(c, p, {-0.38f, -0.28f}, 0.045f, hx(0xe74c3c), (float)t * 0.3f);
        flower(c, p, {0.4f, -0.31f}, 0.04f, hx(0x8e44ad), -(float)t * 0.3f);
        flower(c, p, {-0.12f, -0.36f}, 0.035f, hx(0x2f80ed), (float)t * 0.2f);
        flower(c, p, {0.18f, -0.37f}, 0.035f, hx(0xf2994a), 0.f);
        ink(c, sdSeg(p, {-0.7f, 0.4f}, {-0.2f, 0.38f}) - 0.014f, BARK);
        pupa(c, p, {-0.33f, 0.2f}, 0.06f, 1, true);
        float fly = E(V[5] - 0.2, V[5] + 1.2, t);
        V2 o = V2{-0.3f, 0.2f} * (1 - fly) + V2{0.02f, 0.08f + 0.025f * (float)std::sin(t * 2.2)} * fly;
        Face f = cf(t, t < PH[5][2]); f.look = {0, 0.3f};
        butterfly(c, p, o, 0.4f + 0.9f * fly, t, 0.5f + 0.45f * (float)std::cos(t * 9), f);
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out35/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
