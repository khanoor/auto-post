// Flat-explainer toolkit (style 9, the "Chand ka Safar" look): flat fills + ink outlines, top banner, pinned fact cards,
// pill rows, Hinglish caption pill with saffron/green tabs, sunburst, faces. A reel = voice/sNN.md + reelNN.hpp + flatNN.cpp.
#pragma once
#include "common.hpp"
#include "flatdefs.hpp"

static float PXS = 960;  // pixels per unit (frame height = 2 units)
static inline float cov(float d) { return clampf(0.5f - d * PXS, 0, 1); }
static inline V3 hx(uint32_t h) { return {((h >> 16) & 255) / 255.f, ((h >> 8) & 255) / 255.f, (h & 255) / 255.f}; }
static inline float S(double a, double b, double t) { return (float)ss(a, b, t); }
static inline float E(double a, double b, double t) { return (float)ease(a, b, t); }
static inline float SP(double a, double d, double t) { return (float)spring(a, d, t); }
static inline float rbox(V2 p, V2 c, V2 h, float r) { return sdBox(p - c, V2{h.x - r, h.y - r}) - r; }

static const V3 INK = hx(0x1d1e2a), CREAM = hx(0xf1e9d4), RED = hx(0xd9473c), SAFF = hx(0xf39a2b), GRN = hx(0x2e9e4f),
                WHT = hx(0xfbfaf6), YEL = hx(0xf6c445), NAVY = hx(0x1b2340), GREY = hx(0xdadde5), DGREY = hx(0x4a4e5c),
                BLUE = hx(0x3f8fd8), LAND = hx(0x52b45d), MOONC = hx(0xc9cad3), CHAKRA = hx(0x1f3c88), PINK = hx(0xf39aa0),
                ORNG = hx(0xff7a1c), SKY = hx(0x6fb6ff);
static const V3 RAINBOW[7] = {hx(0x8e44ad), hx(0x3f3fbf), hx(0x2f80ed), hx(0x27ae60), hx(0xf2c94c), hx(0xf2994a), hx(0xe74c3c)};  // V I B G Y O R
constexpr float OW = 0.0042f;  // ink outline width
static inline void fill(V3& c, float d, V3 col, float a = 1) { c = mix(c, col, cov(d) * a); }
static inline void ink(V3& c, float d, V3 col, float ow = OW, float a = 1) { c = mix(c, INK, cov(d - ow) * a); c = mix(c, col, cov(d) * a); }

// ---------------------------------------------------------------- text
struct Mask { int w = 0, h = 0; std::vector<uint8_t> a; };
static std::vector<Mask> MK;
static bool loadText(const char* fn, int n) {
    FILE* f = std::fopen(fn, "rb");
    if (!f) return false;
    for (int i = 0; i < n; i++) {
        Mask m; int32_t wh[2];
        if (std::fread(wh, 4, 2, f) != 2) { std::fclose(f); return false; }
        m.w = wh[0]; m.h = wh[1]; m.a.resize((size_t)m.w * m.h);
        if (std::fread(m.a.data(), 1, m.a.size(), f) != m.a.size()) { std::fclose(f); return false; }
        MK.push_back(std::move(m));
    }
    std::fclose(f);
    return true;
}
static inline float tw(int id) { return MK[id].w / 960.f; }  // width in units at scale 1
static void text(V3& c, V2 p, int id, V2 ctr, float sc, V3 col, float al = 1) {
    if (sc <= 0.01f || al <= 0) return;
    const Mask& m = MK[id];
    float x = (p.x - ctr.x) * 960 / sc + m.w * 0.5f - 0.5f, y = (ctr.y - p.y) * 960 / sc + m.h * 0.5f - 0.5f;
    if (x < -1 || y < -1 || x > m.w || y > m.h) return;
    int x0 = (int)std::floor(x), y0 = (int)std::floor(y);
    float fx = x - x0, fy = y - y0;
    auto at = [&](int xx, int yy) -> float { return (xx < 0 || yy < 0 || xx >= m.w || yy >= m.h) ? 0.f : m.a[(size_t)yy * m.w + xx] / 255.f; };
    float a = mixf(mixf(at(x0, y0), at(x0 + 1, y0), fx), mixf(at(x0, y0 + 1), at(x0 + 1, y0 + 1), fx), fy);
    c = mix(c, col, a * al);
}
// a label on a rounded tag (used for in-scene labels like "CO2", "LIFT")
static void tag(V3& c, V2 p, int id, V2 ctr, float sc, V3 bg, V3 fg) {
    if (sc <= 0.01f) return;
    ink(c, rbox(p, ctr, {(tw(id) * 0.5f + 0.022f) * sc, 0.03f * sc}, 0.03f * sc), bg, 0.003f);
    text(c, p, id, ctr, sc, fg);
}

// ---------------------------------------------------------------- UI (reference look)
static void banner(V3& c, V2 p, int id, float pop) {
    float s = 0.7f + 0.3f * pop;
    V2 h{(tw(id) * 0.5f + 0.03f) * s, 0.026f * s};
    float d = rbox(p, {0, 0.80f}, h, h.y);
    ink(c, d, NAVY, 0.003f);
    fill(c, std::fabs(d + 0.006f) - 0.0012f, hx(0x3c4a7a));
    text(c, p, id, {0, 0.80f}, s, SAFF);
}
static void card(V3& c, V2 p, V2 ctr, int t1, int t2, V3 subCol, float pop) {
    if (pop <= 0.001f) return;
    float s = pop;
    V2 h{std::max(0.2f, std::max(tw(t1), tw(t2)) * 0.5f + 0.035f) * s, 0.07f * s};
    fill(c, rbox(p, ctr + V2{0.007f, -0.01f}, h, 0.012f * s) - 0.004f, V3{0, 0, 0}, 0.35f);
    ink(c, rbox(p, ctr, h, 0.012f * s), CREAM, 0.003f);
    ink(c, sdCircle(p - (ctr + V2{0, h.y - 0.014f * s}), 0.008f * s), hx(0x8b8f9c), 0.002f);
    text(c, p, t1, ctr + V2{0, 0.012f * s}, s, INK);
    text(c, p, t2, ctr + V2{0, -0.034f * s}, s, subCol);
}
static void caption(V3& c, V2 p, int id, float pop) {
    float s = 0.86f + 0.14f * pop;
    V2 ctr{0, -0.56f}, h{(tw(id) * 0.5f + 0.04f) * s, 0.048f * s};
    fill(c, rbox(p, ctr + V2{0.006f, -0.009f}, h, 0.014f) - 0.004f, V3{0, 0, 0}, 0.4f);
    ink(c, rbox(p, ctr, h, 0.014f), CREAM, 0.0035f);
    ink(c, rbox(p, ctr + V2{-h.x + 0.035f, h.y}, {0.024f, 0.0065f}, 0.004f), SAFF, 0.002f);
    ink(c, rbox(p, ctr + V2{h.x - 0.035f, h.y}, {0.024f, 0.0065f}, 0.004f), GRN, 0.002f);
    text(c, p, id, ctr, s, INK);
}
static void pillRow(V3& c, V2 p, const PillE& r, double t) {
    float total = 0; for (int k = 0; k < r.n; k++) total += tw(r.first + k) + 0.07f;
    float gap = 0.015f, x = -(total + gap * (r.n - 1)) * 0.5f;
    for (int k = 0; k < r.n; k++) {
        float w = tw(r.first + k) + 0.07f; double tk = r.t0 + k * r.dt;
        bool on = t >= tk; float pop = SP(tk, 0.5, t), s = 0.85f + 0.15f * pop;
        V2 ctr{x + w * 0.5f, 0.60f};
        ink(c, rbox(p, ctr, {w * 0.5f * s, 0.03f * s}, 0.03f * s), on ? GRN : hx(0x3a3f55), 0.0025f);
        text(c, p, r.first + k, ctr, s * 0.9f, on ? WHT : hx(0x8a90a8));
        x += w + gap;
    }
}
template <int NB, int NC, int NK, int NP>
static void drawUI(V3& c, V2 P, double t, int sc, double scStart, const int (&BAN)[NB], const CapE (&caps)[NC],
                   const CardE (&cards)[NK], const PillE (&pills)[NP]) {
    banner(c, P, BAN[sc], sc == 0 ? 1.f : SP(scStart, 0.5, t));
    for (auto& k : cards) {
        if (k.sc != sc) continue;
        V2 pos = k.slot == 0 ? V2{-0.215f, 0.60f} : k.slot == 1 ? V2{0.215f, 0.60f} : V2{0, 0.60f};
        card(c, P, pos, k.t1, k.t2, k.green ? GRN : RED, SP(k.t, 0.7, t));
    }
    for (auto& r : pills) if (r.sc == sc && t >= r.t0 - 0.6) pillRow(c, P, r, t);
    int ci = 0; for (int i = 0; i < NC; i++) if (t >= caps[i].t) ci = i;
    caption(c, P, caps[ci].id, ci == 0 ? 1.f : SP(caps[ci].t, 0.6, t));
}

// ---------------------------------------------------------------- shapes & world pieces
static void stars(V3& c, V2 p, V2 scroll, float amt, float streak = 0, float tw_ = 0) {
    if (amt <= 0) return;
    for (int layer = 0; layer < 2; layer++) {
        float cell = layer ? 0.07f : 0.045f;
        V2 q = p + scroll * (layer ? 1.0f : 0.55f);
        int ix = (int)std::floor(q.x / cell), iy = (int)std::floor(q.y / cell);
        for (int oy = -1; oy <= 1; oy++) for (int ox = -1; ox <= 1; ox++) {
            int cx = ix + ox, cy = iy + oy;
            float r = h2(cx * 3 + layer, cy);
            if (r > 0.55f) continue;
            V2 sp{(cx + h2(cx, cy * 7 + 1)) * cell, (cy + h2(cx * 5 + 2, cy)) * cell};
            float rad = (0.0018f + 0.003f * h2(cx + 9, cy + 4)) * (layer ? 1.2f : 0.8f);
            float d = streak > 0 ? sdSeg(q, sp, sp + V2{streak * (layer ? 1.f : 0.5f), 0}) - rad : len(q - sp) - rad;
            fill(c, d, WHT, amt * (0.65f + 0.35f * std::sin(tw_ * (3 + 4 * r) + r * 40)));
        }
    }
}
static void earth(V3& c, V2 p, V2 ctr, float r, double t, float glow = 1) {
    float d = len(p - ctr) - r;
    if (d > 0.06f) return;
    fill(c, d - 0.025f * r / 0.2f, SKY, 0.18f * glow);
    ink(c, d, BLUE);
    if (d < 0) {
        V2 q = (p - ctr) * (1 / r);
        float n = fbm(V2{q.x * 1.8f + (float)t * 0.06f + 3.1f, q.y * 1.8f + 7.2f}, 4);
        fill(c, -(n - 0.52f) * r * 0.12f, LAND);
        float cl = fbm(V2{q.x * 2.6f - (float)t * 0.04f, q.y * 4.0f + 1.3f}, 3) - 0.62f;
        fill(c, -cl * r * 0.1f, WHT, 0.85f);
        c = c * (1 - sstep(0.1f, 0.9f, -(q.x * 0.55f + q.y * 0.35f)) * 0.28f);
        fill(c, std::fabs(d) - OW * 0.5f, INK);
    }
}
// moon disc; lit = -1..1 phase (-1 new, 0 half (right side lit), 1 full); waxing lights from the right
static void moonPhase(V3& c, V2 p, V2 ctr, float r, float lit, V3 dark = hx(0x3b3f57)) {
    float d = len(p - ctr) - r;
    if (d > 0.02f) return;
    ink(c, d, MOONC);
    if (d >= 0) return;
    V2 q = (p - ctr) * (1 / r);
    static const float CR[6][3] = {{-0.35f, 0.3f, 0.22f}, {0.3f, 0.4f, 0.14f}, {0.1f, -0.35f, 0.26f}, {-0.45f, -0.3f, 0.12f}, {0.5f, -0.1f, 0.1f}, {-0.05f, 0.05f, 0.09f}};
    for (auto& k : CR) fill(c, (len(q - V2{k[0], k[1]}) - k[2]) * r, hx(0xa6a8b6));
    if (lit < 0.999f) {  // terminator: ellipse x = -lit * sqrt(1-y^2)
        float xt = -lit * std::sqrt(std::max(0.f, 1 - q.y * q.y));
        float dd = (xt - q.x) * r;  // >0 = left of terminator = dark
        fill(c, -dd, dark, 0.92f);
        fill(c, std::fabs(d) - OW * 0.5f, INK);
    }
}
static void moon(V3& c, V2 p, V2 ctr, float r) { moonPhase(c, p, ctr, r, 1.f); }
static void sunburst(V3& c, V2 p, V2 ctr, float rot_, float amt, float R = 1.0f, V3 col = YEL) {
    if (amt <= 0) return;
    V2 q = p - ctr;
    float r = len(q), a = std::atan2(q.y, q.x) + rot_;
    constexpr int N = 18;
    float seg = 2 * (float)PI / N, k = std::fmod(a / seg + 100.f, 1.f);
    float d = (std::fabs(k - 0.5f) - 0.24f) * seg * r;
    fill(c, d, col, amt * (1 - sstep(R * 0.7f, R, r)) * sstep(0.02f, 0.08f, r) * 0.95f);
}
// tricolour flag on a pole, base on the ground, h = 0..1 grow
static void flag(V3& c, V2 p, V2 base, float h, double t) {
    if (h <= 0.01f) return;
    V2 top = base + V2{0, 0.42f * h};
    ink(c, sdSeg(p, base, top) - 0.006f, hx(0xb8bcc8), 0.003f);
    V2 q = p - top;
    if (q.x < -0.01f || q.x > 0.18f) return;
    float u = q.x / 0.17f, y = q.y - 0.008f * std::sin(u * 7 - (float)t * 6) * u + 0.055f;
    float d = sdBox(V2{q.x - 0.085f, y}, V2{0.085f * h, 0.055f * h});
    ink(c, d, WHT, 0.003f);
    fill(c, std::max(d, -(y - 0.0183f)), SAFF);
    fill(c, std::max(d, (y + 0.0183f)), GRN);
    fill(c, std::fabs(len(V2{q.x - 0.085f, y}) - 0.012f) - 0.0025f, CHAKRA);
}
// cute face in local units (q already in the character's frame, `sc` converts to screen distance)
struct Face { float sep = 0.05f, ey = 0.f, er = 0.024f, my = -0.045f, mw = 0.026f; bool happy = false, open = false, sad = false; float blink = 0; V2 look{0, 0}; float cheek = 1; };
static void face(V3& c, V2 q, float sc, const Face& f) {
    for (int s = -1; s <= 1; s += 2) {
        V2 e{s * f.sep, f.ey};
        if (f.happy) {
            V2 k = q - e - V2{0, -f.er * 0.5f};
            fill(c, ((k.y > -0.004f) ? std::fabs(len(k) - f.er * 0.9f) - f.er * 0.27f : 1.f) * sc, INK);
        } else {
            V2 k = q - e; k.y /= std::max(0.08f, 1 - f.blink);
            ink(c, (len(k) - f.er) * sc, WHT, 0.003f);
            fill(c, (len(k - f.look * (f.er * 0.33f) - V2{0, -0.002f}) - f.er * 0.5f) * sc, INK);
            fill(c, (len(k - f.look * (f.er * 0.33f) - V2{-f.er * 0.17f, f.er * 0.17f}) - f.er * 0.17f) * sc, WHT);
        }
        if (f.cheek > 0) fill(c, (len(q - V2{s * (f.sep + f.er * 1.6f), f.ey - f.er * 1.5f}) - f.er * 0.75f) * sc, PINK, 0.7f * f.cheek);
    }
    V2 m = q - V2{0, f.my + (f.sad ? -f.mw * 1.2f : 0)};
    if (f.open) { ink(c, (len(V2{m.x, (m.y + f.mw * 0.2f) * 1.3f}) - f.mw * 0.7f) * sc, hx(0x7a2630), 0.003f); return; }
    float r = f.happy ? f.mw * 1.35f : f.mw;
    float d = f.sad ? ((m.y > 0.004f) ? std::fabs(len(m) - r) - 0.006f : 1.f) : ((m.y < -0.004f) ? std::fabs(len(m) - r) - 0.006f : 1.f);
    fill(c, d * sc, INK);
}
static float sdCloud(V2 p, V2 ctr, float w) {
    return std::min({len(p - ctr) - w, len(p - (ctr + V2{-w, -w * 0.3f})) - w * 0.7f, len(p - (ctr + V2{w, -w * 0.25f})) - w * 0.75f,
                     rbox(p, ctr + V2{0, -w * 0.55f}, {w * 1.6f, w * 0.45f}, w * 0.44f)});
}
// water drop: round bottom at ctr (radius r), point up (convex hull of a circle and the tip)
static float sdDrop(V2 p, V2 ctr, float r) {
    V2 q = p - ctr; q.x = std::fabs(q.x);
    float h = r * 2.1f, sn = r / h;
    V2 n{std::sqrt(1 - sn * sn), sn}, Tp = n * r, T{0, h};
    V2 e = T - Tp; e = e * (1 / len(e));
    if (dot(q - Tp, e) < 0) return len(q) - r;
    if (dot(q - T, e) > 0) return len(q - T);
    return dot(q, n) - r;
}
static void arrow(V3& c, V2 p, V2 a, V2 b, float w, V3 col, float al = 1) {
    if (al <= 0) return;
    V2 d = b - a; float L = len(d); if (L < 1e-4f) return;
    V2 u = d * (1 / L), n{-u.y, u.x};
    float hl = std::min(L * 0.5f, w * 3.2f);
    float ds = sdSeg(p, a, b - u * hl) - w;
    V2 tri[3] = {b, b - u * hl + n * (w * 2.4f), b - u * hl - n * (w * 2.4f)};
    float dh = sdPoly(tri, 3, p);
    ink(c, std::min(ds, dh), col, 0.003f, al);
}
static void sun(V3& c, V2 p, V2 ctr, float r, double t, const Face* f = nullptr, V3 col = hx(0xffc93c)) {
    V2 q = p - ctr; float d = len(q);
    if (d > r * 1.9f) return;
    float a = std::atan2(q.y, q.x) + (float)t * 0.3f;
    float k = std::fmod(a / (2 * (float)PI / 12) + 100.f, 1.f);
    float ray = std::max((std::fabs(k - 0.5f) - 0.18f) * d * 0.5f, d - r * (1.55f + 0.08f * (float)std::sin(t * 3)));
    ray = std::max(ray, -(d - r * 1.12f));
    ink(c, ray, hx(0xffb020), 0.003f);
    ink(c, d - r, col);
    if (f) face(c, q * (1 / r) * 0.2f, r / 0.2f, *f);
}
static void sea(V3& c, V2 p, float y0, double t, V3 col = hx(0x2f7fd0)) {
    float w = y0 + 0.012f * std::sin(p.x * 18 + (float)t * 2) + 0.008f * std::sin(p.x * 7 - (float)t * 1.3f);
    ink(c, p.y - w, col);
    for (int i = 1; i < 4; i++) {
        float yy = y0 - 0.06f * i + 0.008f * std::sin(p.x * 14 + (float)t * 2 + i);
        if (p.y < w) fill(c, std::fabs(p.y - yy) - 0.003f, hx(0x7fc1ff), 0.5f * sstep(0.f, 0.4f, std::sin(p.x * 9 + i * 2.f)));
    }
}
static void ground(V3& c, V2 p, float y0, V3 col) {
    ink(c, p.y - (y0 + 0.015f * std::sin(p.x * 5 + 1) + 0.008f * std::sin(p.x * 13)), col);
}
static void hills(V3& c, V2 p, float y0, V3 col) { fill(c, p.y - (y0 + 0.06f * std::sin(p.x * 4 + 1) + 0.03f * std::sin(p.x * 11)), col); }
static V3 vgrad(V2 p, V3 top, V3 bot, float y0 = 0.9f, float y1 = -1.0f) { return mix(top, bot, sstep(y0, y1, p.y)); }

// drifting specks + vignette (applied to every frame before the UI layer)
static void finishLook(V3& c, V2 P, double t) {
    for (int i = 0; i < 22; i++) {
        V2 sp{std::fmod((float)rnd(i, 41) * 1.2f + (float)t * 0.012f * (float)(rnd(i, 43) - 0.3), 1.2f) - 0.6f,
              1.0f - std::fmod((float)rnd(i, 45) * 2.0f + (float)t * (0.03f + 0.04f * (float)rnd(i, 47)), 2.0f)};
        fill(c, len(P - sp) - 0.0028f, WHT, 0.3f);
    }
    c = c * (1 - 0.38f * sstep(0.55f, 1.25f, len(V2{P.x / 0.75f, P.y})));
}
static int sceneOf(double t, const double* SC, int n) { int s = 0; for (int i = 0; i < n; i++) if (t >= SC[i]) s = i; return s; }

// main(): --texts dumps the text table for tools/textmask.sh; otherwise renders frames
template <int NT, class Prep, class Pix>
static int runFlat(int argc, char** argv, const char* textbin, const TDef (&TX)[NT], Prep prep, Pix pix) {
    if (argc > 1 && std::string(argv[1]) == "--texts") { for (auto& d : TX) std::printf("%d|%d|%s\n", d.font, d.px, d.s); return 0; }
    if (!loadText(textbin, NT)) { std::fprintf(stderr, "missing %s (tools/flatreel.sh builds it)\n", textbin); return 1; }
    if (argc > 2) PXS = std::stoi(argv[2]) / 2.f;
    RAW_SRGB = true;
    return runFrames(argc, argv, 1, 1, prep, pix);
}
