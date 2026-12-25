// s40b: storytelling remake of s40. Meera asks Dadaji why the flag goes up on 26 January; he tells her the story of the date.
// 1930 pledge -> 1947 freedom -> 1949 constitution ready -> two months' wait -> 26 January 1950. The chain hung over 1930 snaps in 1947.
// The national flag is only ever shown on its pole (no face on it), and never in the 1930 scene (today's flag dates from 1947).
#include "flat.hpp"
#include "timeline40b.hpp"
#include "reel40b.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push, u; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    double e = s.sc + 1 < NL ? SC[s.sc + 1] : END;
    s.u = (float)((s.t - SC[s.sc]) / (e - SC[s.sc]));
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 BOOK = hx(0x2f4f9a), BOOKD = hx(0x22396f), GOLD = hx(0xf2c94c), PAGE = hx(0xfbf4e2), GRASS = hx(0x6fbf6a), SKIN = hx(0xe0a57c),
                HAIR = hx(0x2b1d1a), SILV = hx(0xe9e9ee), KURTI = hx(0xe0568a), VEST = hx(0x8a5a3c), WOOD = hx(0xa0683c), IRON = hx(0x7b8296);
static float blinkAt(double t, double off = 0) { double k = std::fmod(t + off, 3.1); return k < 0.14 ? (float)std::sin(PI * k / 0.14) : 0.f; }
static bool talk(double t, double a, double b) { return t > a && t < b && std::sin(t * 17) + 0.5 * std::sin(t * 29) > 0; }

// ---------------------------------------------------------------- characters (local units, feet at 0,0)
static void arm(V3& c, V2 q, float s, V2 sh, V2 hand, float L, float bend, float w, V3 sleeve) {
    V2 d = hand - sh; float D = std::min(len(d), 2 * L - 0.001f); V2 n = d * (1 / std::max(1e-4f, len(d)));
    hand = sh + n * D;
    bend *= clampf(-d.y / 0.04f, -1, 1);  // elbow points outward and down whether the hand is up or down
    V2 el = sh + n * (D * 0.5f) + V2{-n.y, n.x} * (bend * std::sqrt(std::max(0.f, L * L - D * D * 0.25f)));
    ink(c, (len(q - hand) - w * 1.05f) * s, SKIN, 0.003f);
    ink(c, (std::min(sdSeg(q, sh, el), sdSeg(q, el, el + (hand - el) * 0.84f)) - w) * s, sleeve, 0.003f);
}
static float trap(V2 q, float y0, float w0, float y1, float w1) { V2 v[4] = {{-w0, y0}, {w0, y0}, {w1, y1}, {-w1, y1}}; return sdPoly(v, 4, q) - 0.012f; }
static void glasses(V3& c, V2 q, float s, V2 h, float sep, float r) {
    for (int k = -1; k <= 1; k += 2) fill(c, (std::fabs(len(q - h - V2{k * sep, 0}) - r) - 0.0028f) * s, INK);
    fill(c, (sdSeg(q, h + V2{-sep + r, 0.002f}, h + V2{sep - r, 0.002f}) - 0.0026f) * s, INK);
}
static void meera(V3& c, V2 p, V2 b, float s, double t, V2 rh, V2 lh, Face f) {
    V2 q = (p - b) * (1.f / s);
    if (std::fabs(q.x) > 0.3f || q.y < -0.05f || q.y > 0.56f) return;
    fill(c, (len(V2{q.x, q.y * 3.f}) - 0.1f) * s * 0.4f, V3{0, 0, 0}, 0.18f);
    float sway = 0.006f * (float)std::sin(t * 2.2);
    for (int k = -1; k <= 1; k += 2) {
        ink(c, (sdSeg(q, {k * 0.032f, 0.12f}, {k * 0.034f, 0.025f}) - 0.017f) * s, hx(0xfff3dc), 0.003f);
        ink(c, rbox(q, {k * 0.04f, 0.008f}, {0.027f, 0.012f}, 0.011f) * s, hx(0x7a3b2a), 0.003f);
    }
    V2 h{sway, 0.335f};
    for (int k = -1; k <= 1; k += 2) {  // plaits with ribbons
        V2 a = h + V2{k * 0.082f, -0.03f}, e = h + V2{k * (0.115f + sway), -0.135f};
        ink(c, (sdSeg(q, a, e) - 0.019f) * s, HAIR, 0.003f);
        ink(c, (len(q - e) - 0.021f) * s, YEL, 0.003f);
    }
    ink(c, (len(q - h - V2{0, 0.008f}) - 0.096f) * s, HAIR, 0.003f);
    float body = trap(q, 0.1f, 0.085f, 0.232f, 0.04f);
    ink(c, body * s, KURTI, 0.003f);
    fill(c, std::max(body, std::fabs(q.y - 0.105f) - 0.008f) * s, YEL);
    arm(c, q, s, {-0.045f, 0.222f}, lh, 0.075f, -1.f, 0.016f, KURTI);
    ink(c, (len(q - h) - 0.084f) * s, SKIN, 0.0025f);
    fill(c, std::max(len(q - h) - 0.086f, h.y + 0.058f - 0.75f * std::fabs(q.x - h.x) - q.y) * s, HAIR);
    f.sep = 0.035f; f.er = 0.019f; f.my = -0.034f; f.mw = 0.02f; f.ey = 0;
    f.blink = blinkAt(t, 1.3);
    face(c, q - h - V2{0, -0.012f}, s, f);
    fill(c, (len(q - h - V2{0, 0.032f}) - 0.0055f) * s, RED);
    arm(c, q, s, {0.045f, 0.222f}, rh, 0.075f, 1.f, 0.016f, KURTI);
}
static void dada(V3& c, V2 p, V2 b, float s, double t, V2 rh, V2 lh, Face f) {
    V2 q = (p - b) * (1.f / s);
    if (std::fabs(q.x) > 0.34f || q.y < -0.05f || q.y > 0.7f) return;
    fill(c, (len(V2{q.x, q.y * 3.f}) - 0.12f) * s * 0.4f, V3{0, 0, 0}, 0.18f);
    for (int k = -1; k <= 1; k += 2) {
        ink(c, (sdSeg(q, {k * 0.036f, 0.18f}, {k * 0.036f, 0.028f}) - 0.022f) * s, hx(0xf4f1ea), 0.003f);
        ink(c, rbox(q, {k * 0.043f, 0.009f}, {0.032f, 0.013f}, 0.012f) * s, hx(0x5b3a28), 0.003f);
    }
    float br = 0.003f * (float)std::sin(t * 1.8);
    arm(c, q, s, {-0.066f, 0.385f}, lh, 0.105f, -1.f, 0.02f, hx(0xfbfaf6));
    ink(c, trap(q, 0.13f, 0.082f, 0.4f, 0.056f) * s, hx(0xfbfaf6), 0.003f);
    float v = trap(q, 0.215f, 0.078f, 0.4f, 0.058f);
    ink(c, v * s, VEST, 0.003f);
    fill(c, std::max(v, std::fabs(q.x) - 0.0022f) * s, INK);
    for (int k = 0; k < 3; k++) fill(c, (len(q - V2{0.014f, 0.26f + 0.045f * k}) - 0.0055f) * s, GOLD);
    V2 h{0.004f * (float)std::sin(t * 1.3), 0.5f + br};
    for (int k = -1; k <= 1; k += 2) {
        ink(c, (len(q - h - V2{k * 0.083f, 0.012f}) - 0.027f) * s, SILV, 0.003f);
        ink(c, (len(q - h - V2{k * 0.086f, -0.018f}) - 0.015f) * s, SKIN, 0.003f);
    }
    ink(c, (len(q - h) - 0.086f) * s, SKIN, 0.003f);
    f.sep = 0.034f; f.er = 0.016f; f.ey = 0.004f; f.my = -0.043f; f.mw = 0.019f; f.blink = blinkAt(t);
    face(c, q - h, s, f);
    glasses(c, q, s, h + V2{0, 0.004f}, 0.034f, 0.026f);
    for (int k = -1; k <= 1; k += 2) {
        fill(c, (sdSeg(q, h + V2{k * 0.02f, 0.044f}, h + V2{k * 0.05f, 0.04f}) - 0.006f) * s, SILV);
        ink(c, (sdSeg(q, h + V2{k * 0.007f, -0.031f}, h + V2{k * 0.035f, -0.037f}) - 0.0085f) * s, SILV, 0.002f);
    }
    arm(c, q, s, {0.066f, 0.385f}, rh, 0.105f, 1.f, 0.02f, hx(0xfbfaf6));
}
// Dr. Ambedkar at his desk (drawn from the waist up; the desk covers the rest)
static void ambedkar(V3& c, V2 p, V2 b, float s, double t, V2 rh) {
    V2 q = (p - b) * (1.f / s);
    if (std::fabs(q.x) > 0.3f || q.y < -0.05f || q.y > 0.5f) return;
    const V3 SUIT = hx(0x2d4a8a);
    float body = trap(q, -0.02f, 0.105f, 0.17f, 0.075f);
    ink(c, body * s, SUIT, 0.003f);
    V2 sh[3] = {{-0.034f, 0.188f}, {0.034f, 0.188f}, {0, 0.07f}}; fill(c, sdPoly(sh, 3, q) * s, WHT);
    V2 ti[4] = {{-0.009f, 0.175f}, {0.009f, 0.175f}, {0.011f, 0.1f}, {-0.011f, 0.1f}}; fill(c, sdPoly(ti, 4, q) * s, RED);
    arm(c, q, s, {-0.085f, 0.155f}, {-0.09f, -0.005f}, 0.09f, -1.f, 0.021f, SUIT);
    V2 h{0, 0.275f - 0.004f * (float)std::sin(t * 2)};
    ink(c, (len(q - h - V2{0, 0.012f}) - 0.091f) * s, HAIR, 0.003f);
    ink(c, (len((q - h - V2{0, -0.008f})) - 0.083f) * s, SKIN, 0.0025f);
    fill(c, std::max(len(q - h - V2{0, 0.012f}) - 0.091f, h.y + 0.05f + 0.35f * (q.x - 0.03f) * (q.x > 0.03f ? -1.8f : 1.f) - q.y) * s, HAIR);
    Face f; f.sep = 0.034f; f.er = 0.015f; f.my = -0.043f; f.mw = 0.017f; f.cheek = 0; f.blink = blinkAt(t, 0.7); f.look = {0.3f, -0.8f};
    face(c, q - h - V2{0, -0.006f}, s, f);
    glasses(c, q, s, h + V2{0, -0.006f}, 0.034f, 0.026f);
    arm(c, q, s, {0.085f, 0.155f}, rh, 0.09f, 1.f, 0.021f, SUIT);
}
static void kitabu(V3& c, V2 p, V2 o, float s, double t, Face f, float glow = 0) {
    V2 q = (p - o) * (1.f / s);
    if (glow > 0) sunburst(c, p, o, (float)t * 0.4f, glow * 0.6f, 0.5f * s, YEL);
    if (std::fabs(q.x) > 0.3f || std::fabs(q.y) > 0.3f) return;
    f.sep = 0.045f; f.er = 0.022f; f.my = -0.045f; f.mw = 0.024f; f.blink = blinkAt(t, 0.4);
    fill(c, rbox(q - V2{0.012f, -0.015f}, {0, 0}, {0.16f, 0.21f}, 0.02f) * s, V3{0, 0, 0}, 0.25f);
    ink(c, rbox(q, {0.012f, -0.004f}, {0.155f, 0.2f}, 0.015f) * s, PAGE);
    ink(c, rbox(q, {0, 0}, {0.16f, 0.21f}, 0.02f) * s, BOOK);
    fill(c, std::max({q.x + 0.13f, -q.x - 0.16f, std::fabs(q.y) - 0.205f}) * s, BOOKD);
    fill(c, (std::fabs(rbox(q, {0.012f, 0}, {0.125f, 0.175f}, 0.01f)) - 0.004f) * s, GOLD);
    text(c, p, rl::T_BOOK, o + V2{0.012f, 0.13f} * s, s * 0.9f, GOLD);
    face(c, q - V2{0.012f, -0.02f}, s, f);
}

// ---------------------------------------------------------------- set pieces
static void hoist(V3& c, V2 p, V2 base, float H, float up, float s, double t) {  // tricolour hoisted up a fixed pole
    V2 top = base + V2{0, H};
    if (p.x < base.x - 0.05f || p.x > base.x + 0.2f * s) return;
    ink(c, rbox(p, base + V2{0, 0.01f}, {0.035f, 0.014f}, 0.004f), hx(0xd8c9a8), 0.003f);
    ink(c, sdSeg(p, base, top) - 0.006f, hx(0xb8bcc8), 0.003f);
    ink(c, len(p - top) - 0.011f, GOLD, 0.003f);
    V2 q = (p - V2{base.x + 0.006f, base.y + 0.13f * s + (H - 0.13f * s - 0.015f) * up}) * (1 / s);
    if (q.x < -0.01f || q.x > 0.19f) return;
    float u = q.x / 0.17f, y = q.y - 0.009f * std::sin(u * 7 - (float)t * 6) * u + 0.055f;
    float d = sdBox(V2{q.x - 0.085f, y}, V2{0.085f, 0.055f}) * s;
    ink(c, d, WHT, 0.003f);
    fill(c, std::max(d, (0.0183f - y) * s), SAFF);
    fill(c, std::max(d, (y + 0.0183f) * s), GRN);
    V2 w{q.x - 0.085f, y}; float r = len(w), a = std::atan2(w.y, w.x);
    fill(c, (std::fabs(r - 0.0145f) - 0.0016f) * s, CHAKRA);
    fill(c, std::max(r - 0.0145f, (std::fabs(std::fmod(a / (float)PI * 12 + 24.5f, 1.f) - 0.5f) - 0.13f) * r * 0.26f) * s, CHAKRA, 0.9f);
}
static void bunting(V3& c, V2 p, float y0, double t) {
    if (p.y < y0 - 0.12f || p.y > y0 + 0.02f) return;
    auto sag = [&](float x) { return y0 - 0.04f * (1 - 4 * (x / 1.2f) * (x / 1.2f)); };
    fill(c, std::fabs(p.y - sag(p.x)) - 0.002f, INK);
    float cell = std::floor((p.x + 2) / 0.08f), cx = (cell + 0.5f) * 0.08f - 2, sy = sag(cx);
    V2 tri[3] = {{cx - 0.03f, sy}, {cx + 0.03f, sy}, {cx, sy - 0.065f - 0.005f * (float)std::sin(t * 3 + cell)}};
    int k = ((int)cell % 3 + 3) % 3;
    ink(c, sdPoly(tri, 3, p), k == 0 ? SAFF : k == 1 ? WHT : GRN, 0.0025f);
}
static void fireworks(V3& c, V2 p, double t, float a) {
    if (a <= 0) return;
    for (int k = 0; k < 6; k++) {
        double ph = t * 0.6 + k * 0.17; float u = (float)std::fmod(ph, 1.0); int n = (int)ph + k * 7;
        V2 ctr{-0.45f + 0.9f * (float)rnd(n, 5), 0.12f + 0.33f * (float)rnd(n, 6)};
        if (len(p - ctr) > 0.2f) continue;
        V3 col = k % 3 == 0 ? SAFF : k % 3 == 1 ? WHT : hx(0x54d27a);
        float e = 1 - (1 - u) * (1 - u);
        for (int j = 0; j < 14; j++) {
            V2 d = rot(V2{1, 0}, j * 0.4488f);
            V2 a0 = ctr + d * (0.17f * e * 0.7f), a1 = ctr + d * (0.17f * e) - V2{0, 0.03f * u * u};
            fill(c, sdSeg(p, a0, a1) - 0.0045f * (1 - 0.6f * u), col, a * (1 - u * u));
        }
    }
}
// crowd of ordinary people seen from the back; raise 0..1 lifts their arms, lamp = little flames in the raised hands
static void crowd(V3& c, V2 p, float y0, double t, float raise, float lamp, V3 tint, float mixTint) {
    static const V3 SH[6] = {hx(0xf2ead8), hx(0xd98b4a), hx(0x8fa8c8), hx(0xe8d9b8), hx(0xb85c5c), hx(0x9ab88a)};
    if (p.y > y0 + 0.36f) return;
    for (int r = 0; r < 4; r++) {
        float w = 0.12f + 0.022f * r, yb = y0 - 0.085f * r, sc = 0.8f + 0.17f * r;
        int i0 = (int)std::floor((p.x + r * 0.06f) / w);
        for (int i = i0 - 1; i <= i0 + 1; i++) {
            uint32_t id = (uint32_t)(i + 50 + r * 100);
            float cx = (i + 0.5f) * w - r * 0.06f, j = (float)rnd(id, 3);
            float hop = 0.012f * raise * std::fabs((float)std::sin(t * 4 + j * 6));
            V2 q = (p - V2{cx, yb + 0.03f * j + hop}) * (1 / sc);
            float rr = clampf(raise * 1.5f - j * 0.5f, 0, 1);
            V3 shirt = mix(SH[hash(id) % 6], tint, mixTint), sk = mix(SKIN, tint, mixTint), hr = mix(j > 0.55f ? HAIR : hx(0xf4efe2), tint, mixTint * 0.8f);
            float side = rnd(id, 8) > 0.35 ? 1.f : -1.f;
            V2 sh{side * 0.032f, 0.0f}, hd = sh + rot(V2{0.f, -0.1f}, side * 2.9f * rr);
            if (rr > 0.02f) {
                ink(c, (sdSeg(q, sh, hd) - 0.0125f) * sc, shirt, 0.0025f);
                ink(c, (len(q - hd) - 0.0155f) * sc, sk, 0.0025f);
                if (lamp > 0 && (hash(id) >> 4) % 2 == 0) {
                    V2 fl = hd + V2{0, 0.03f};
                    fill(c, (len(q - fl) - 0.045f) * sc, hx(0xffb84a), 0.22f * lamp * rr);
                    fill(c, sdDrop(q, fl + V2{0.002f * (float)std::sin(t * 13 + j * 9), 0}, 0.011f) * sc, hx(0xffc23c), lamp * rr);
                }
            }
            ink(c, rbox(q, {0, -0.48f}, {0.05f, 0.5f}, 0.035f) * sc, shirt, 0.003f);
            ink(c, (len(q - V2{0, 0.055f}) - 0.036f) * sc, sk, 0.003f);
            fill(c, std::max(len(q - V2{0, 0.055f}) - 0.0365f, 0.045f - q.y) * sc, hr);  // hair or a white cap
        }
    }
    c = c * (1 - 0.6f * sstep(y0 - 0.2f, y0 - 0.62f, p.y));
}
// iron chain across the sky; brk 0 = whole, >0 = seconds since it snapped
static void chain(V3& c, V2 p, float y0, double t, float shake, float brk) {
    for (int k = -8; k <= 8; k++) {
        float x = k * 0.078f, y = y0 - 0.07f * (1 - (x / 0.6f) * (x / 0.6f)) + shake * 0.012f * (float)std::sin(t * 40 + k), rotA = 0.12f * x;
        if (brk > 0) {
            float dl = 0.02f * std::abs(k), b = std::max(0.f, brk - dl), dir = k == 0 ? 0.3f : (k > 0 ? 1.f : -1.f);
            x += dir * b * (0.35f + 0.1f * (float)rnd(k + 20, 1)); y += 0.35f * b - 1.6f * b * b; rotA += dir * b * (3 + 3 * (float)rnd(k + 20, 2));
        }
        V2 q = p - V2{x, y}; if (len(q) > 0.08f) continue;
        q = rot(q, -rotA);
        if (k & 1) ink(c, rbox(q, {0, 0}, {0.05f, 0.011f}, 0.01f), hx(0x5d6478), 0.003f);
        else { float d = std::fabs(rbox(q, {0, 0}, {0.043f, 0.024f}, 0.023f)) - 0.0085f; ink(c, d, IRON, 0.003f); }
    }
}
static void dove(V3& c, V2 p, V2 o, float s, double t) {
    V2 q = (p - o) * (1 / s); if (len(q) > 0.13f) return;
    float w = 0.055f * (float)std::sin(t * 11);
    V2 wg[3] = {{-0.02f, 0.008f}, {0.022f, 0.008f}, {-0.02f, 0.02f + w}};
    V2 tl_[3] = {{-0.03f, 0}, {-0.07f, 0.014f}, {-0.065f, -0.012f}};
    ink(c, std::min({len(V2{q.x, q.y * 1.9f}) * 0.7f - 0.027f, len(q - V2{0.042f, 0.012f}) - 0.016f, sdPoly(tl_, 3, q)}) * s, WHT, 0.0025f);
    ink(c, sdPoly(wg, 3, q) * s, hx(0xe8edf5), 0.0025f);
    fill(c, (len(q - V2{0.046f, 0.015f}) - 0.003f) * s, INK);
    V2 bk[3] = {{0.056f, 0.015f}, {0.056f, 0.006f}, {0.069f, 0.009f}}; fill(c, sdPoly(bk, 3, q) * s, ORNG);
}
static void cal(V3& c, V2 p, V2 o, float s, int big, int small, float al = 1) {  // calendar leaf: big text, optional small header text
    if (s <= 0.01f) return;
    float d = rbox(p, o, V2{0.12f, 0.11f} * s, 0.012f * s);
    ink(c, d, WHT, 0.0035f, al);
    fill(c, std::max(d, o.y + 0.058f * s - p.y), RED, al);
    for (int k = -1; k <= 1; k += 2) ink(c, rbox(p, o + V2{k * 0.06f, 0.112f} * s, V2{0.007f, 0.018f} * s, 0.006f * s), IRON, 0.002f, al);
    if (small >= 0) text(c, p, small, o + V2{0, 0.082f} * s, s * 0.85f, WHT, al);
    text(c, p, big, o + V2{0, -0.025f} * s, s, INK, al);
}
static void bubble(V3& c, V2 p, V2 o, V2 h, V2 tip, float a) {
    if (a <= 0.01f) return;
    V2 d = tip - o; V2 n{-d.y, d.x}; n = n * (0.028f / len(d));
    V2 tri[3] = {o + d * 0.35f + n, o + d * 0.35f - n, o + d * (0.35f + 0.65f * a)};
    ink(c, std::min(rbox(p, o, h * a, 0.05f * a), sdPoly(tri, 3, p)), WHT, 0.0035f);
}
// this morning: terrace, town, flag on its pole
static void terrace(V3& c, V2 p, double t, float up) {
    c = vgrad(p, hx(0x86c9f5), hx(0xffe9c9), 0.8f, -0.25f);
    sun(c, p, {-0.36f, 0.3f}, 0.065f, t);
    for (int k = 0; k < 2; k++) fill(c, sdCloud(p, {-0.65f + (float)std::fmod(t * 0.012 + 0.55 * k + 0.4, 1.3), 0.4f - 0.1f * k}, 0.05f), WHT, 0.9f);
    int i = (int)std::floor((p.x + 1) / 0.13f); float hh = -0.13f + 0.13f * h2(i, 3);
    V2 w{std::fmod(p.x + 1, 0.13f) - 0.065f, p.y - hh};
    static const V3 HC[4] = {hx(0xf0b98a), hx(0xe9d3a4), hx(0xb9cfe0), hx(0xe3a7a0)};
    ink(c, rbox(w, {0, -0.4f}, {0.062f, 0.4f}, 0.002f), HC[(i * 7 + 1) % 4], 0.002f);
    V2 wn{std::fmod(w.x + 1.f, 0.05f) - 0.025f, std::fmod(p.y + 2.f, 0.07f) - 0.035f};
    if (p.y < hh - 0.03f && std::fabs(w.x) < 0.05f) fill(c, rbox(wn, {0, 0}, {0.011f, 0.017f}, 0.001f), hx(0x54708c), 0.8f);
    ink(c, p.y + 0.24f, hx(0xf2dcc0));                                             // parapet
    fill(c, std::fabs(p.y + 0.255f) - 0.012f, hx(0xd98f5c));
    float col = std::fmod(p.x + 1.f, 0.09f) - 0.045f;
    if (p.y < -0.28f && p.y > -0.38f) fill(c, rbox({col, p.y}, {0, -0.33f}, {0.018f, 0.035f}, 0.016f), hx(0xd98f5c), 0.75f);
    ink(c, p.y + 0.39f, hx(0xd9a071));                                             // floor, tiles in perspective
    if (p.y < -0.39f) {
        float d = -0.39f - p.y, z = 1 / (0.12f + d);
        fill(c, std::fabs(std::fmod(p.x * z * 1.1f + 40.f, 1.f) - 0.5f) / (z * 1.1f) - 0.0015f, hx(0xb87d52), 0.7f);
        fill(c, std::fabs(std::fmod(z * 2.f, 1.f) - 0.5f) / (z * z * 2.f) - 0.0012f, hx(0xb87d52), 0.7f);
    }
    bunting(c, p, 0.51f, t);
    hoist(c, p, {0.31f, -0.42f}, 0.83f, up, 1.25f, t);
}

static void drawScene(V3& c, V2 p, const St& s) {
    double t = s.t;
    switch (s.sc) {
    case 0: {  // Meera's question
        terrace(c, p, t, 1);
        Face d; d.look = {-0.8f, -0.5f};
        dada(c, p, {0.13f, -0.44f}, 1.0f, t, {0.1f, 0.2f}, {-0.1f, 0.2f}, d);
        Face m; m.look = {0.7f, 0.6f}; m.open = talk(t, rl::AUG, V[0] + D[0] - 0.1);
        float pt = E(0.5, 1.1, t);
        V2 rh = V2{0.08f, 0.1f} * (1 - pt) + V2{0.16f, 0.32f + 0.01f * (float)std::sin(t * 5)} * pt;
        meera(c, p, {-0.22f, -0.45f}, 1.12f, t, rh, {-0.09f, 0.11f}, m);
        float b = SP(rl::AUG, 0.6, t), wq = SP(rl::WHY, 0.5, t);
        bubble(c, p, {-0.24f, 0.2f}, {0.2f, 0.135f}, {-0.2f, 0.02f}, b);
        if (b > 0) {
            float slide = E(rl::WHY - 0.1, rl::WHY + 0.3, t);
            cal(c, p, {-0.24f - 0.085f * slide, 0.195f}, b * (0.9f - 0.2f * slide), rl::T_15, rl::T_AUG);
            text(c, p, rl::QM, {-0.12f, 0.2f}, wq * 1.3f, RED);
        }
        break; }
    case 1: {  // Dadaji begins; the memory cloud swallows the screen
        float z = 1.28f; V2 k{p.x / z - 0.02f, (p.y + 0.42f) / z - 0.42f};
        terrace(c, k, t, 1);
        Face d; d.look = {-0.6f, 0.2f}; d.open = talk(t, rl::TALE, V[1] + D[1]);
        dada(c, k, {0.12f, -0.44f}, 1.0f, t, {0.17f, 0.46f + 0.02f * (float)std::sin(t * 3)}, {-0.17f, 0.24f}, d);
        Face m; m.look = {0.6f, 0.9f}; m.happy = false;
        meera(c, k, {-0.17f, -0.45f}, 1.02f, t, {0.03f, 0.18f}, {-0.02f, 0.17f}, m);
        float a = SP(rl::TALE, 0.7, t), g = E(SC[2] - 0.75, SC[2], t);
        if (a > 0) {
            V2 o{-0.2f, 0.3f + 0.01f * (float)std::sin(t * 2)};
            for (int i = 0; i < 2; i++) ink(c, len(p - V2{0.0f - 0.03f * i, 0.17f + 0.035f * i}) - (0.012f + 0.007f * i) * a, CREAM, 0.003f);
            o = o * (1 - g);
            V3 in = mix(hx(0xf3dfb4), hx(0x1c2348), g);
            ink(c, sdCloud(p, o, (0.11f + 1.3f * g * g) * a), in, 0.0035f);
            cal(c, p, o + V2{0, -0.015f}, a * 0.82f * (1 + g), rl::T_26, rl::T_JAN, 1 - g);
        }
        break; }
    case 2: {  // 1930: the pledge under the chain
        c = vgrad(p, hx(0x141a3c), hx(0x5a4a78), 0.8f, -0.3f);
        stars(c, p, {0, 0}, 0.8f * sstep(-0.1f, 0.3f, p.y), 0, (float)t);
        moon(c, p, {0.36f, 0.42f}, 0.055f);
        hills(c, p, -0.12f, hx(0x2c2c54));
        fill(c, len(V2{p.x, (p.y + 0.35f) * 1.4f}) - 0.5f, hx(0xffa040), 0.1f * E(rl::OATH, rl::OATH + 1.5, t));
        float r = E(rl::OATH + 0.4, rl::OATH + 1.5, t);
        float dn = E(SC[2], SC[2] + 1.0, t);
        chain(c, p, 0.33f + 0.4f * (1 - dn), t, E(rl::ROAR, rl::ROAR + 0.3, t), 0);
        crowd(c, p, -0.2f, t, r, 1, hx(0x2a2450), 0.38f - 0.15f * r);
        break; }
    case 3: {  // 1947: the chain snaps, the tricolour goes up, but there is no rule book yet
        float d = E(rl::FREE - 0.4, rl::FREE + 0.8, t);
        c = mix(vgrad(p, hx(0x1c2348), hx(0x6a4a78), 0.8f, -0.3f), vgrad(p, hx(0x7cc4f3), hx(0xffd9a0), 0.8f, -0.3f), d);
        sunburst(c, p, {0, -0.18f}, (float)t * 0.2f, d * 0.4f, 1.1f, hx(0xfff0b0));
        sun(c, p, {0.17f, -0.42f + 0.36f * d}, 0.1f, t);
        hills(c, p, -0.17f, mix(hx(0x2c2c54), GRASS, d));
        for (int k = 0; k < 4; k++) {
            float u = (float)(t - rl::FREE) - 0.18f * k;
            if (u > 0) dove(c, p, {-0.6f + 0.62f * u + 0.03f * k, -0.05f + 0.13f * k + 0.05f * u + 0.02f * (float)std::sin(t * 3 + k)}, 1.f, t + k * 0.3);
        }
        hoist(c, p, {-0.12f, -0.3f}, 0.72f, E(rl::FREE, rl::FREE + 1.3, t), 1.35f, t);
        crowd(c, p, -0.3f, t, d * (1 - 0.6f * E(rl::NOBOOK, rl::NOBOOK + 0.5, t)), 0, hx(0x2a2450), 0.3f * (1 - d));
        chain(c, p, 0.33f, t, t < rl::FREE ? 1 : 0, (float)std::max(0.0, t - rl::FREE));
        float n = SP(rl::NOBOOK + 0.3, 0.6, t);
        if (n > 0) {
            V2 o{0.3f, 0.2f}; float bx = rbox(p, o, V2{0.12f, 0.155f} * n, 0.012f);
            fill(c, bx, WHT, 0.45f);
            bool side = std::fabs(p.x - o.x) / 0.12f > std::fabs(p.y - o.y) / 0.155f;
            float along = side ? p.y : p.x;
            if (std::fmod(along * 26 + 50.f + (float)t * 0.8f, 1.f) < 0.62f) fill(c, std::fabs(bx) - 0.004f, INK);
            text(c, p, rl::T_BOOK, o + V2{0, 0.1f}, n * 0.85f, INK, 0.75f);
            text(c, p, rl::QM, o + V2{0, -0.03f}, n * (1.1f + 0.08f * (float)std::sin(t * 5)), RED);
        }
        break; }
    case 4: {  // the drafting room: days and nights go by, the pile of pages grows
        c = vgrad(p, hx(0xead2a6), hx(0xcfa974), 0.8f, -0.4f);
        float cyc = (float)(t - SC[4]) * 0.85f, day = 0.5f + 0.5f * std::cos(cyc * 2 * (float)PI);
        V2 wo{-0.3f, 0.24f};
        float wd = rbox(p, wo, {0.15f, 0.17f}, 0.01f);
        if (wd < 0.03f) {
            ink(c, wd - 0.014f, WOOD, 0.003f);
            V3 sk = mix(hx(0x1a2350), hx(0x8fd0f7), day);
            fill(c, wd, sk);
            float th = cyc * 2 * (float)PI;
            V3 in = sk; ink(in, len(p - wo - V2{0.09f * std::sin(th), -0.13f + 0.21f * std::cos(th)}) - 0.032f, hx(0xffc93c), 0.003f);
            ink(in, len(p - wo - V2{-0.09f * std::sin(th), -0.13f - 0.21f * std::cos(th)}) - 0.028f, MOONC, 0.003f);
            c = mix(c, in, cov(wd));
            fill(c, std::max(std::min(std::fabs(p.x - wo.x), std::fabs(p.y - wo.y)) - 0.005f, wd), WOOD);
        }
        float dark = 1 - day; c = c * (1 - 0.22f * dark);
        for (int k = 0; k < 3; k++) {  // bookshelf
            float y = 0.1f + 0.14f * k; if (p.x < 0.1335f) break;
            V2 q{std::fmod(p.x, 0.034f) - 0.017f, p.y - y}; int i = (int)(p.x / 0.034f);
            static const V3 BC[4] = {hx(0xa8433a), hx(0x3e6a5a), hx(0x5a4a7a), hx(0xb98a3a)};
            float bh = 0.036f + 0.016f * h2(i, k);
            ink(c, rbox(q, {0, bh}, {0.0145f, bh}, 0.002f), BC[(int)(h2(i, k + 9) * 4) & 3], 0.002f);
            ink(c, std::max(std::fabs(p.y - y + 0.008f) - 0.008f, 0.15f - p.x), WOOD, 0.003f);
        }
        sunburst(c, p, {0.33f, -0.1f}, (float)t * 0.4f, 0.8f * E(rl::READY, rl::READY + 0.4, t), 0.6f, YEL);
        for (int k = 0; k < 2; k++) {  // colleagues reading at the back
            V2 b{k ? 0.4f : -0.4f, -0.2f}; V2 q = p - b;
            ink(c, rbox(q, {0, 0.02f}, {0.07f, 0.1f}, 0.04f), k ? hx(0xf4efe2) : hx(0x7a6a5a), 0.003f);
            V2 h{0, 0.175f + 0.004f * (float)std::sin(t * 3 + k * 2)};
            ink(c, len(q - h) - 0.062f, SKIN, 0.003f);
            fill(c, std::max(len(q - h) - 0.064f, h.y + (k ? 0.022f : 0.03f) - q.y), k ? hx(0xf4efe2) : HAIR);
            Face f; f.sep = 0.024f; f.er = 0.012f; f.my = -0.028f; f.mw = 0.014f; f.cheek = 0; f.look = {k ? -0.3f : 0.3f, -0.9f}; f.blink = blinkAt(t, 1 + k);
            face(c, q - h, 1, f);
            ink(c, rbox(rot(q, 0.05f * (k ? 1 : -1)), {0, -0.01f}, {0.06f, 0.045f}, 0.004f), PAGE, 0.003f);
            for (int l = 0; l < 3; l++) fill(c, rbox(q, {0, 0.01f - 0.018f * l}, {0.04f, 0.002f}, 0.001f), hx(0x9aa3b5));
        }
        float wr = (float)std::sin(t * 9) * 0.014f, wx = 0.02f * (float)std::fmod(t * 1.1, 1.0);
        ambedkar(c, p, {0, -0.24f}, 1.12f, t, {0.045f + wx * 1.5f, 0.015f + wr * 0.5f});
        ink(c, rbox(p, {0, -0.3f}, {0.54f, 0.045f}, 0.01f), WOOD, 0.004f);
        ink(c, rbox(p, {0, -0.62f}, {0.5f, 0.28f}, 0.01f), hx(0x8a5632), 0.004f);
        ink(c, rbox(p, {0, -0.262f}, {0.085f, 0.014f}, 0.004f), PAGE, 0.003f);
        V2 nib = V2{0, -0.24f} + V2{0.045f + wx * 1.5f, 0.015f + wr * 0.5f} * 1.12f;
        fill(c, sdSeg(p, nib + V2{-0.012f, -0.022f}, nib + V2{0.03f, 0.05f}) - 0.004f, INK);
        int pg = (int)(13 * clampf((float)((t - V[4]) / (rl::READY - V[4])), 0, 1));   // finished pages pile up
        float gone = E(rl::READY - 0.15, rl::READY + 0.15, t);
        for (int k = 0; k < pg && gone < 1; k++) ink(c, rbox(p, {0.3f + 0.006f * std::sin(k * 2.3f), -0.248f + 0.0125f * k}, {0.075f, 0.006f}, 0.002f), k % 2 ? PAGE : hx(0xefe3c4), 0.002f, 1 - gone);
        ink(c, rbox(p, {-0.32f, -0.235f}, {0.022f, 0.025f}, 0.006f), hx(0x27407a), 0.003f);  // ink pot
        int yr = std::min(2, (int)((t - V[4]) / ((rl::NOV - V[4]) / 2.0)));
        cal(c, p, {0.0f, 0.36f}, 0.9f, rl::T_Y47 + std::max(0, yr), -1);
        float bk = SP(rl::READY, 0.7, t);
        if (bk > 0) { Face f; f.happy = true; kitabu(c, p, {0.35f, -0.1f}, 0.8f * bk, t, f); }
        break; }
    case 5: {  // the book waits, the months turn
        c = vgrad(p, hx(0x9fb8d8), hx(0xe9e2ef), 0.8f, -0.3f);
        fill(c, p.y + 0.3f, hx(0xb98a5a)); fill(c, std::fabs(p.y + 0.3f) - 0.003f, INK);
        ink(c, rbox(p, {0, -0.33f}, {0.46f, 0.03f}, 0.01f), WOOD, 0.004f);
        for (int k = -1; k <= 1; k += 2) ink(c, rbox(p, {k * 0.38f, -0.6f}, {0.025f, 0.24f}, 0.006f), hx(0x8a5632), 0.004f);
        V2 co{0.33f, 0.4f};  // clock spinning fast
        ink(c, len(p - co) - 0.085f, WOOD, 0.0035f); ink(c, len(p - co) - 0.07f, WHT, 0.002f);
        for (int k = 0; k < 12; k++) fill(c, len(p - co - rot(V2{0, 0.058f}, k * 0.5236f)) - 0.004f, INK);
        float a = -(float)(t - SC[5]) * 5;
        fill(c, sdSeg(p, co, co + rot(V2{0, 0.052f}, a)) - 0.0035f, INK); fill(c, sdSeg(p, co, co + rot(V2{0, 0.035f}, a / 12)) - 0.005f, RED);
        Face f; float la = (float)std::sin(t * 1.7); f.look = {la > 0 ? 0.9f : -0.9f, 0.3f}; f.sad = t < rl::WAITQ && t > V[5] + 0.7;
        if (t > rl::WAITQ) { f.look = {0, 0.9f}; f.open = true; }
        float hop = 0.018f * std::fabs((float)std::sin(t * 5.2)) * (t < rl::WAITQ ? 1 : 0.3f);
        kitabu(c, p, {-0.24f, -0.075f + hop}, 1.05f, t, f);
        V2 o{0.2f, 0.06f}; double t1 = V[5] + (rl::WAITQ - V[5]) * 0.4, t2 = V[5] + (rl::WAITQ - V[5]) * 0.75;
        double tn[2] = {t1, t2}; int cur = t < t1 ? 0 : t < t2 ? 1 : 2;
        cal(c, p, o, 1.35f, rl::T_NOV + cur, -1);
        for (int k = 0; k < 2; k++) {  // torn-off leaf flutters away
            float u = (float)(t - tn[k]); if (u < 0 || u > 1.1f) continue;
            V2 lo = o + V2{0.25f * u + 0.05f * std::sin(u * 9), 0.12f * u - 1.1f * u * u}; V2 q = rot(p - lo, 1.6f * u) + lo;
            cal(c, q, lo, 1.3f, rl::T_NOV + k, -1, 1 - sstep(0.7f, 1.1f, u));
        }
        text(c, p, rl::T_Q2, {-0.05f, 0.42f}, SP(rl::WAITQ, 0.5, t) * (1 + 0.05f * (float)std::sin(t * 7)), RED);
        break; }
    case 6: {  // the same date: the pledge comes true
        float n = E(rl::DATE - 0.2, rl::DATE + 0.8, t);
        c = vgrad(p, hx(0x141a44), mix(hx(0x5a4a78), hx(0x3a5ab0), n), 0.8f, -0.35f);
        stars(c, p, {0, 0}, 0.7f * sstep(-0.1f, 0.3f, p.y), 0, (float)t);
        fireworks(c, p, t, E(rl::REPUB - 0.2, rl::REPUB + 0.3, t));
        hills(c, p, -0.16f, hx(0x2f6a48));
        float ar = E(rl::DATE + 0.1, rl::DATE + 0.7, t);
        if (ar > 0) arrow(c, p, {-0.33f, 0.46f}, {-0.33f + 0.62f * ar, 0.46f}, 0.007f, SAFF);
        float bk = SP(V[6] + 0.2, 0.7, t), gl = E(rl::REPUB - 0.3, rl::REPUB + 0.4, t);
        Face f; f.happy = t > rl::DATE; f.look = {0, 0.8f};
        kitabu(c, p, {0, 0.1f + 0.012f * (float)std::sin(t * 2.4)}, (0.85f + 0.15f * gl) * bk, t, f, 0.35f + 0.65f * gl);
        crowd(c, p, -0.26f, t, 0.75f + 0.25f * gl, 1, hx(0x2a2450), 0.2f);
        break; }
    case 7: {  // back on the terrace: now Meera knows, and salutes
        terrace(c, p, t, 1);
        sunburst(c, p, {0.4f, 0.32f}, (float)t * 0.2f, 0.28f * sstep(-0.24f, -0.1f, p.y), 0.8f, hx(0xfff3b8));
        hoist(c, p, {0.31f, -0.42f}, 0.83f, 1, 1.25f, t);
        for (int k = 0; k < 26; k++) {  // marigold petals
            float u = (float)std::fmod(rnd(k, 1) + (t - SC[7]) * (0.12 + 0.08 * rnd(k, 2)), 1.0);
            V2 o{-0.6f + 1.2f * (float)rnd(k, 3) + 0.03f * (float)std::sin(t * 2 + k), 0.72f - 1.15f * u}; V2 q = rot(p - o, (float)t * 2 + k);
            if (len(q) < 0.03f) ink(c, len(V2{q.x, q.y * 1.9f}) * 0.7f - 0.0085f, k % 2 ? SAFF : YEL, 0.002f, E(SC[7], SC[7] + 0.6, t));
        }
        Face d; d.happy = true;
        dada(c, p, {0.12f, -0.44f}, 1.0f, t, {0.1f, 0.2f}, {-0.16f, 0.24f}, d);
        float sl = E(V[7] + 0.7, V[7] + 1.3, t); bool ask = t > rl::LIKE;
        Face m; m.look = ask ? V2{0, 0} : V2{0.8f, 0.6f}; m.happy = !ask && sl > 0.9f; m.open = false;
        V2 rh = V2{0.08f, 0.1f} * (1 - sl) + V2{0.078f, 0.352f} * sl;
        meera(c, p, {-0.2f, -0.45f}, 1.15f, t, rh, {-0.075f, 0.1f}, m);
        break; }
    }
}
static V3 pixel(const St& s, float x, float y) {
    V2 P{x, y};
    float z = 1 + 0.07f * s.push + 0.045f * (s.sc == 1 ? 0.f : s.u);
    V2 p{x / z, (y + 0.05f) / z - 0.05f};
    V3 c{0, 0, 0};
    drawScene(c, p, s);
    finishLook(c, P, s.t);
    drawUI(c, P, s.t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out40b/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
