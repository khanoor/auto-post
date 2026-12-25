// Story kit for flat reels in story style (s45+): people, speech/thought bubbles and small props on top of flat.hpp.
// People stand with their feet at `b`, local units (a child is ~0.43 tall, an adult ~0.6), hands are local targets.
#pragma once
#include "flat.hpp"

struct St { double t; int sc; float lt, push, u; };
template <int N> static St prepStory(int f, const double (&SC)[N], double END) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, N); s.lt = (float)(s.t - SC[s.sc]);
    double e = s.sc + 1 < N ? SC[s.sc + 1] : END;
    s.u = (float)((s.t - SC[s.sc]) / (e - SC[s.sc]));
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 SKIN = hx(0xe0a57c), HAIR = hx(0x2b1d1a), SILV = hx(0xe4e4ea), WOOD = hx(0xa0683c), WOODD = hx(0x7a4c2a), GOLD = hx(0xf2c94c), LEAF = hx(0x4fa352);
static float ell(V2 v, V2 cc, V2 r) { V2 d{(v.x - cc.x) / r.x, (v.y - cc.y) / r.y}; return (len(d) - 1) * std::min(r.x, r.y); }
static float blinkAt(double t, double off = 0) { double k = std::fmod(t + off, 3.1); return k < 0.14 ? (float)std::sin(PI * k / 0.14) : 0.f; }
static bool talk(double t, double a, double b) { return t > a && t < b && std::sin(t * 17) + 0.5 * std::sin(t * 29) > 0; }
static float trap(V2 q, float y0, float w0, float y1, float w1) { V2 v[4] = {{-w0, y0}, {w0, y0}, {w1, y1}, {-w1, y1}}; return sdPoly(v, 4, q) - 0.012f; }
static void shadow(V3& c, V2 p, V2 b, float w) { fill(c, len(V2{p.x - b.x, (p.y - b.y) * 3.5f}) * 0.5f - w * 0.5f, V3{0, 0, 0}, 0.18f); }
static void glow(V3& c, V2 p, V2 o, float r, V3 col, float a) { float d = len(p - o) / r; if (d < 1 && a > 0) c = mix(c, col, clampf(a, 0, 1) * (1 - d) * (1 - d)); }

static void arm(V3& c, V2 q, float s, V2 sh, V2 hand, float L, float bend, float w, V3 sleeve) {
    V2 d = hand - sh; float D = std::min(len(d), 2 * L - 0.001f); V2 n = d * (1 / std::max(1e-4f, len(d)));
    hand = sh + n * D;
    bend *= clampf(-d.y / 0.04f, -1, 1);  // the elbow points outward and down whether the hand is up or down
    V2 el = sh + n * (D * 0.5f) + V2{-n.y, n.x} * (bend * std::sqrt(std::max(0.f, L * L - D * D * 0.25f)));
    ink(c, (len(q - hand) - w * 1.05f) * s, SKIN, 0.003f);
    ink(c, (std::min(sdSeg(q, sh, el), sdSeg(q, el, el + (hand - el) * 0.84f)) - w) * s, sleeve, 0.003f);
}
static void specs(V3& c, V2 q, float s, V2 h, float sep, float r) {
    for (int k = -1; k <= 1; k += 2) fill(c, (std::fabs(len(q - h - V2{k * sep, 0}) - r) - 0.0028f) * s, INK);
    fill(c, (sdSeg(q, h + V2{-sep + r, 0.002f}, h + V2{sep - r, 0.002f}) - 0.0026f) * s, INK);
}
struct Kid { V3 top, trim, low; bool girl; };
static const Kid CHIKU{hx(0xf08a3c), hx(0xfff3dc), hx(0x3f6fb8), false}, RIYA{hx(0x8a5fd0), hx(0xf6c445), hx(0xffe3ee), true};
static void kid(V3& c, V2 p, V2 b, float s, double t, const Kid& K, V2 rh, V2 lh, Face f) {
    V2 q = (p - b) * (1.f / s);
    if (std::fabs(q.x) > 0.32f || q.y < -0.05f || q.y > 0.58f) return;
    shadow(c, q, {0, 0}, 0.11f);
    float sway = 0.006f * (float)std::sin(t * 2.2);
    for (int k = -1; k <= 1; k += 2) {
        ink(c, (sdSeg(q, {k * 0.032f, 0.12f}, {k * 0.034f, 0.025f}) - 0.017f) * s, K.girl ? K.low : SKIN, 0.003f);
        if (!K.girl) ink(c, rbox(q, {k * 0.032f, 0.095f}, {0.027f, 0.03f}, 0.006f) * s, K.low, 0.003f);
        ink(c, rbox(q, {k * 0.04f, 0.008f}, {0.027f, 0.012f}, 0.011f) * s, hx(0x7a3b2a), 0.003f);
    }
    V2 h{sway, 0.335f};
    if (K.girl) for (int k = -1; k <= 1; k += 2) {  // two high buns
        ink(c, (len(q - h - V2{k * 0.075f, 0.078f}) - 0.036f) * s, HAIR, 0.003f);
        fill(c, (std::fabs(len(q - h - V2{k * 0.066f, 0.066f}) - 0.022f) - 0.004f) * s, K.trim);
    }
    ink(c, (len(q - h - V2{0, 0.008f}) - (K.girl ? 0.096f : 0.092f)) * s, HAIR, 0.003f);
    float body = K.girl ? trap(q, 0.1f, 0.085f, 0.232f, 0.04f) : trap(q, 0.112f, 0.05f, 0.232f, 0.043f);
    ink(c, body * s, K.top, 0.003f);
    if (K.girl) fill(c, std::max(body, std::fabs(q.y - 0.105f) - 0.008f) * s, K.trim);
    else for (int k = 0; k < 2; k++) fill(c, std::max(body, std::fabs(q.y - 0.145f - 0.04f * k) - 0.008f) * s, K.trim);
    arm(c, q, s, {-0.045f, 0.222f}, lh, 0.075f, -1.f, 0.016f, K.top);
    for (int k = -1; k <= 1; k += 2) if (!K.girl) ink(c, (len(q - h - V2{k * 0.084f, -0.012f}) - 0.017f) * s, SKIN, 0.0025f);
    ink(c, (len(q - h) - 0.084f) * s, SKIN, 0.0025f);
    float fr = K.girl ? h.y + 0.05f + 0.02f * std::cos((q.x - h.x) * 60) - 0.4f * std::fabs(q.x - h.x)
                      : h.y + 0.046f + 0.012f * std::fabs((float)std::sin((q.x - h.x) * 75)) - 0.15f * std::fabs(q.x - h.x);
    fill(c, std::max(len(q - h) - 0.086f, fr - q.y) * s, HAIR);
    if (!K.girl) ink(c, sdSeg(q, h + V2{0.0f, 0.095f}, h + V2{0.022f, 0.118f}) * s - 0.006f * s, HAIR, 0.002f);
    f.sep = 0.035f; f.er = 0.019f; f.my = -0.034f; f.mw = 0.02f; f.ey = 0; f.blink = std::max(f.blink, blinkAt(t, 1.3));
    face(c, q - h - V2{0, -0.012f}, s, f);
    arm(c, q, s, {0.045f, 0.222f}, rh, 0.075f, 1.f, 0.016f, K.top);
}
static void nani(V3& c, V2 p, V2 b, float s, double t, V2 rh, V2 lh, Face f) {  // saree, silver bun, glasses
    const V3 SAREE = hx(0x2f9a8c), BORD = hx(0xf2c94c), BL = hx(0xc2476a);
    V2 q = (p - b) * (1.f / s);
    if (std::fabs(q.x) > 0.34f || q.y < -0.05f || q.y > 0.72f) return;
    shadow(c, q, {0, 0}, 0.14f);
    for (int k = -1; k <= 1; k += 2) ink(c, rbox(q, {k * 0.045f, 0.009f}, {0.032f, 0.013f}, 0.012f) * s, hx(0x5b3a28), 0.003f);
    arm(c, q, s, {-0.06f, 0.36f}, lh, 0.1f, -1.f, 0.019f, BL);
    float body = trap(q, 0.03f, 0.1f, 0.375f, 0.05f);
    ink(c, body * s, SAREE, 0.003f);
    fill(c, std::max(body, std::fabs(q.y - 0.045f) - 0.012f) * s, BORD);
    for (int k = -1; k <= 1; k++) fill(c, std::max(body, std::max(std::fabs(q.x - k * 0.022f) - 0.0016f, std::fabs(q.y - 0.14f) - 0.075f)) * s, hx(0x1f6f66));
    float up = std::max(body, 0.29f - q.y);
    fill(c, std::max(up, -(q.x * 0.75f + (q.y - 0.3f) - 0.02f)) * s, BL);                      // blouse shows on one side
    fill(c, std::max(up, std::fabs(q.x * 0.75f + (q.y - 0.3f) - 0.02f) - 0.007f) * s, BORD);  // pallu border
    V2 h{0.004f * (float)std::sin(t * 1.4), 0.47f + 0.003f * (float)std::sin(t * 1.8)};
    ink(c, (len(q - h - V2{0.0f, 0.105f}) - 0.036f) * s, SILV, 0.003f);
    ink(c, (len(q - h - V2{0, 0.01f}) - 0.094f) * s, SILV, 0.003f);
    ink(c, (len(q - h - V2{0, -0.004f}) - 0.084f) * s, SKIN, 0.0025f);
    fill(c, std::max(len(q - h - V2{0, -0.002f}) - 0.088f, h.y + 0.058f - 0.55f * std::fabs(q.x - h.x) - q.y) * s, SILV);
    fill(c, std::max(std::fabs(q.x - h.x) - 0.0015f, std::fabs(q.y - h.y - 0.08f) - 0.02f) * s, hx(0x9a9aa8));
    f.sep = 0.034f; f.er = 0.016f; f.ey = 0.0f; f.my = -0.042f; f.mw = 0.019f; f.blink = std::max(f.blink, blinkAt(t));
    face(c, q - h, s, f);
    specs(c, q, s, h + V2{0, 0.0f}, 0.034f, 0.026f);
    fill(c, (len(q - h - V2{0, 0.036f}) - 0.007f) * s, RED);
    for (int k = -1; k <= 1; k += 2) fill(c, (len(q - h - V2{k * 0.082f, -0.03f}) - 0.007f) * s, GOLD);
    arm(c, q, s, {0.06f, 0.36f}, rh, 0.1f, 1.f, 0.019f, BL);
}
static void mama(V3& c, V2 p, V2 b, float s, double t, V2 rh, V2 lh, Face f) {  // young uncle: hoodie, moustache
    const V3 TOP = hx(0x3a7fc4), LOW = hx(0x394463);
    V2 q = (p - b) * (1.f / s);
    if (std::fabs(q.x) > 0.36f || q.y < -0.05f || q.y > 0.72f) return;
    shadow(c, q, {0, 0}, 0.13f);
    for (int k = -1; k <= 1; k += 2) {
        ink(c, (sdSeg(q, {k * 0.034f, 0.2f}, {k * 0.036f, 0.03f}) - 0.024f) * s, LOW, 0.003f);
        ink(c, rbox(q, {k * 0.043f, 0.01f}, {0.034f, 0.015f}, 0.013f) * s, WHT, 0.003f);
    }
    arm(c, q, s, {-0.066f, 0.385f}, lh, 0.105f, -1.f, 0.021f, TOP);
    float body = trap(q, 0.2f, 0.064f, 0.4f, 0.058f);
    ink(c, body * s, TOP, 0.003f);
    fill(c, std::fabs(rbox(q, {0, 0.24f}, {0.04f, 0.028f}, 0.01f)) * s - 0.002f * s, hx(0x24568c));
    for (int k = -1; k <= 1; k += 2) fill(c, (sdSeg(q, {k * 0.014f, 0.395f}, {k * 0.016f, 0.34f}) - 0.003f) * s, WHT);
    V2 h{0.004f * (float)std::sin(t * 1.3), 0.5f + 0.003f * (float)std::sin(t * 1.8)};
    ink(c, (len(q - h - V2{0, 0.012f}) - 0.092f) * s, HAIR, 0.003f);
    for (int k = -1; k <= 1; k += 2) ink(c, (len(q - h - V2{k * 0.086f, -0.012f}) - 0.016f) * s, SKIN, 0.0025f);
    ink(c, (len(q - h - V2{0, -0.004f}) - 0.084f) * s, SKIN, 0.0025f);
    fill(c, std::max(len(q - h - V2{0, 0.006f}) - 0.09f, h.y + 0.045f + 0.3f * (q.x - h.x + 0.03f) - q.y) * s, HAIR);
    f.sep = 0.034f; f.er = 0.017f; f.ey = 0.0f; f.my = -0.048f; f.mw = 0.018f; f.blink = std::max(f.blink, blinkAt(t, 0.6));
    face(c, q - h, s, f);
    for (int k = -1; k <= 1; k += 2) {
        fill(c, (sdSeg(q, h + V2{k * 0.02f, 0.034f}, h + V2{k * 0.048f, 0.032f}) - 0.0045f) * s, HAIR);
        fill(c, (sdSeg(q, h + V2{k * 0.004f, -0.032f}, h + V2{k * 0.03f, -0.038f}) - 0.006f) * s, HAIR);
    }
    arm(c, q, s, {0.066f, 0.385f}, rh, 0.105f, 1.f, 0.021f, TOP);
}

// ---------------------------------------------------------------- bubbles and props
static void bubble(V3& c, V2 p, V2 o, V2 h, V2 tip, float a, V3 col = WHT) {  // speech bubble at o (half size h), tail towards tip
    if (a <= 0.01f) return;
    V2 d = tip - o, n{-d.y, d.x}; n = n * (0.024f / std::max(1e-4f, len(d)));
    V2 tri[3] = {o + d * 0.3f + n, o + d * 0.3f - n, o + d * (0.3f + 0.7f * std::min(a, 1.f))};
    ink(c, std::min(rbox(p, o, h * a, std::min(0.045f, std::min(h.x, h.y)) * a), sdPoly(tri, 3, p)), col, 0.0035f);
}
static void say(V3& c, V2 p, int id, V2 o, V2 tip, float a, V3 col = WHT, V3 fg = INK) {  // bubble with one line of text
    if (a <= 0.01f) return;
    bubble(c, p, o, {tw(id) * 0.5f + 0.032f, 0.044f}, tip, a, col);
    text(c, p, id, o, a, fg);
}
static void think(V3& c, V2 p, V2 o, float w, V2 from, float a, V3 col = WHT) {  // thought cloud
    if (a <= 0.01f) return;
    V2 e = o + V2{0, -w * 0.8f};
    for (int i = 0; i < 3; i++) ink(c, len(p - from - (e - from) * (0.18f + 0.3f * i)) - (0.009f + 0.007f * i) * a, col, 0.003f);
    ink(c, sdCloud(p, o, w * a), col, 0.0035f);
}
static void cross(V3& c, V2 p, V2 o, float r, float a) {  // red "no" sign
    if (a <= 0.01f) return;
    r *= a; V2 q = p - o;
    ink(c, std::min(std::fabs(len(q) - r) - r * 0.11f, sdSeg(q, V2{-0.68f, 0.68f} * r, V2{0.68f, -0.68f} * r) - r * 0.1f), RED, 0.0025f);
}
static void heart(V3& c, V2 p, V2 o, float r, V3 col, float al = 1) {
    if (r <= 0.002f || al <= 0) return;
    V2 q = p - o; q.x = std::fabs(q.x);
    V2 tri[3] = {{0, r * 0.45f}, {r * 0.98f, r * 0.12f}, {0, -r}}; V2 t2[3] = {{0, r * 0.45f}, {r * 0.98f, r * 0.12f}, {0.0f, -r}};
    (void)t2;
    ink(c, std::min(len(q - V2{r * 0.5f, r * 0.35f}) - r * 0.53f, sdPoly(tri, 3, q)), col, 0.0025f, al);
}
static void thermo(V3& c, V2 p, V2 o, float h, float lvl, V3 col) {  // thermometer, lvl 0..1
    V2 q = p - o;
    float d = std::min(rbox(q, {0, h * 0.5f}, {0.016f, h * 0.5f}, 0.015f), len(q) - 0.03f);
    ink(c, d, WHT, 0.003f);
    fill(c, std::min(len(q) - 0.021f, sdSeg(q, {0, 0}, {0, 0.02f + (h - 0.035f) * clampf(lvl, 0, 1)}) - 0.0075f), col);
    for (int k = 1; k < 6; k++) fill(c, sdSeg(q, {0.018f, h * k / 6}, {0.028f, h * k / 6}) - 0.0015f, INK);
}
static void flame(V3& c, V2 p, V2 b, float h, double t, float ph) {
    float s = h * (1 + 0.12f * (float)std::sin(t * 9 + ph * 5));
    V2 q = p - b; q.x += 0.12f * q.y * (float)std::sin(t * 6 + ph);
    ink(c, sdDrop(q, {0, s * 0.32f}, s * 0.32f), hx(0xf2632a), 0.003f);
    fill(c, sdDrop(q, {0, s * 0.24f}, s * 0.2f), hx(0xffb52e));
    fill(c, sdDrop(q, {0, s * 0.17f}, s * 0.1f), hx(0xfff0a8));
}
