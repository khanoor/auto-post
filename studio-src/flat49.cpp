// s49 "Din aur raat kaise hote hain?" - story reel. Riya calls her uncle in America: morning here, night there. Where did his sun go?
// With a ball and a torch he shows her: the sun stays, the Earth spins, so India and America take turns in the light.
#include "story.hpp"
#include "timeline49.hpp"
#include "reel49.hpp"
using namespace tl;
static St prep(int f) { return prepStory(f, SC, END); }
static const V3 USAC = hx(0xf0609a), OCEAN = hx(0x3d8fe0), DARKC = hx(0x0a1030);

// ---------------------------------------------------------------- a globe with real places (discs on the sphere: lat, lon, radius in degrees)
struct Sp { float x, y, z; };
static Sp dirOf(float lat, float lon) { float a = lat * (float)PI / 180, b = lon * (float)PI / 180; return {std::cos(a) * std::cos(b), std::cos(a) * std::sin(b), std::sin(a)}; }
static const float LANDS[][3] = {
    {60, 100, 24}, {50, 75, 18}, {35, 100, 16}, {62, 60, 15}, {62, 130, 16}, {35, 114, 9}, {28, 48, 11}, {35, 62, 10}, {18, 102, 7}, {50, 22, 12}, {62, 26, 9}, {41, -3, 6}, {48, 5, 7},
    {20, 8, 15}, {10, 20, 16}, {-5, 24, 13}, {-20, 24, 11}, {8, 42, 7}, {22, 26, 13}, {55, -105, 20}, {60, -130, 12}, {64, -150, 8}, {52, -74, 11}, {25, -102, 7}, {17, -94, 4}, {10, -84, 3}, {72, -40, 11},
    {-5, -60, 15}, {-20, -56, 11}, {-35, -66, 8}, {-47, -70, 5}, {5, -70, 8}, {-25, 134, 13}, {-22, 122, 8}, {24, 78, 9}, {17, 78, 6.5f}, {11, 78, 3.5f}, {40, -98, 14}, {38, -84, 9}, {40, -114, 9}};
constexpr int NLD = sizeof(LANDS) / sizeof(LANDS[0]), IND0 = NLD - 6, USA0 = NLD - 3;
static std::vector<Sp> landDirs() { std::vector<Sp> v; for (auto& l : LANDS) v.push_back(dirOf(l[0], l[1])); return v; }
static const std::vector<Sp> LD = landDirs();
static void paintGlobe(V3& c, Sp n, float R) {  // surface colour at direction n; R = pixels scale of one radian
    float w = 0.03f * std::sin(n.x * 17 + 2) * std::sin(n.y * 19) + 0.02f * std::sin(n.z * 31 + n.x * 23), dl = 9, di = 9, du = 9;
    for (int i = 0; i < NLD; i++) {
        float a = std::acos(clampf(n.x * LD[i].x + n.y * LD[i].y + n.z * LD[i].z, -1, 1)) - LANDS[i][2] * (float)PI / 180;
        dl = std::min(dl, a); if (i >= USA0) du = std::min(du, a); else if (i >= IND0) di = std::min(di, a);
    }
    c = OCEAN; ink(c, (dl + w) * R, LAND, 0.0025f); ink(c, (di + w * 0.4f) * R, SAFF, 0.0025f); ink(c, (du + w * 0.4f) * R, USAC, 0.0025f);
    fill(c, (std::acos(clampf(n.z, -1, 1)) - 0.2f + w) * R, WHT); fill(c, (std::acos(clampf(-n.z, -1, 1)) - 0.36f + w) * R, WHT);
}
static void nightSide(V3& c, float x, float R, float a) { c = mix(c, DARKC, a * sstep(-0.05f * R, 0.09f * R, x)); }
static void globe(V3& c, V2 p, V2 o, float R, float lon0, float night, bool plain = false) {  // from the side, light from the left; lon0 faces us
    V2 q = p - o; float d = len(q) - R; ink(c, d, plain ? hx(0xf2f2f6) : OCEAN); if (d >= 0) return;
    if (!plain) {
        V2 k = rot(q * (1 / R), 0.3f); float z = std::sqrt(std::max(0.f, 1 - dot(k, k))); float a = lon0 * (float)PI / 180;  // view axis at lon0, tilted a little
        paintGlobe(c, {z * std::cos(a) - k.x * std::sin(a), z * std::sin(a) + k.x * std::cos(a), k.y}, R);
    } else for (int k = -1; k <= 1; k++) fill(c, std::max(d, std::fabs(q.y - k * R * 0.42f) - R * 0.1f), k ? RED : hx(0x3f8fd8));
    if (night > 0) nightSide(c, q.x, R, 0.78f * night); else fill(c, ell(rot(q - V2{-0.4f, 0.45f} * R, -0.7f), {0, 0}, {0.2f * R, 0.09f * R}), WHT, 0.5f);
    fill(c, std::fabs(d) - 0.0025f, INK);
}
static void globeTop(V3& c, V2 p, V2 o, float R, float turn, float night) {  // from above the North Pole: east runs counter-clockwise
    V2 q = p - o; float r = len(q), d = r - R; ink(c, d, OCEAN); if (d >= 0) return;
    float la = 90 - 90 * r / R, lo = std::atan2(q.y, q.x) * 180 / (float)PI - turn; paintGlobe(c, dirOf(la, lo), R * 0.64f);
    nightSide(c, q.x, R, 0.72f * night); fill(c, std::fabs(d) - 0.0025f, INK);
}
// ---------------------------------------------------------------- rooms and things
static void clockF(V3& c, V2 p, V2 o, float r, float hour) {
    V2 q = p - o; if (len(q) > r * 1.3f) return; ink(c, len(q) - r, WHT, 0.004f); fill(c, std::fabs(len(q) - r * 0.93f) - r * 0.05f, RED);
    for (int k = 0; k < 12; k++) fill(c, len(q - rot(V2{0, r * 0.74f}, k * 0.5236f)) - r * (k % 3 ? 0.03f : 0.055f), INK);
    fill(c, sdSeg(q, {0, 0}, rot(V2{0, r * 0.42f}, -hour * 0.5236f)) - r * 0.065f, INK); fill(c, sdSeg(q, {0, 0}, rot(V2{0, r * 0.64f}, -hour * 6.2832f)) - r * 0.045f, INK); fill(c, len(q) - r * 0.09f, RED);
}
static void room(V3& c, V2 p, double t, bool day, V3 wall, V2 w, float ws = 1) {  // window centred at w
    V3 wl = day ? wall : mix(wall * 0.45f, hx(0x232a5c), 0.55f); c = vgrad(p, wl * 1.02f, wl * 0.92f, 0.9f, -0.35f);
    if (std::fabs(std::fmod(p.x + 3.f, 0.14f) - 0.07f) < 0.018f) c = c * 0.975f;
    V2 h = V2{0.15f, 0.17f} * ws; float d = rbox(p, w, h, 0.012f); ink(c, d - 0.02f, day ? WHT : hx(0x9a9cc0), 0.004f);
    if (d < 0.01f) {
        V3 s = day ? vgrad(p, hx(0x6cc4f5), hx(0xfff0c0), w.y + h.y, w.y - h.y) : vgrad(p, hx(0x0e1438), hx(0x2c3a7a), w.y + h.y, w.y - h.y);
        if (day) { Face f; f.happy = true; sun(s, p, w + V2{0, 0.03f} * ws, 0.06f * ws, t, &f); fill(s, p.y - (w.y - 0.11f * ws + 0.02f * std::sin(p.x * 25)), hx(0x6cc070)); }
        else { stars(s, p, {0, 0}, 0.9f, 0, (float)t); moon(s, p, w + V2{0.02f, 0.05f} * ws, 0.05f * ws); for (int k = 0; k < 4; k++) { float hh = (0.07f + 0.05f * h2(k, 5)) * ws; V2 b{w.x + (-0.11f + 0.075f * k) * ws, w.y - h.y + hh * 0.5f}; fill(s, sdBox(p - b, V2{0.03f * ws, hh * 0.5f}), hx(0x151a40)); for (int j = 0; j < 2; j++) fill(s, sdBox(p - b - V2{(-0.011f + 0.022f * j) * ws, 0.012f * ws}, V2{0.005f, 0.007f}), hx(0xffd36a)); } }
        ink(c, d, s, 0.003f);
    }
    fill(c, std::max(d, std::min(std::fabs(p.x - w.x), std::fabs(p.y - w.y)) - 0.006f), day ? WHT : hx(0x9a9cc0));
    if (day) { V2 q = p - w; float bx = q.x + 0.35f * (q.y + 0.2f); if (q.y < -h.y - 0.02f) fill(c, std::fabs(bx) - h.x, hx(0xfff6c8), 0.28f); }
    float fl = p.y + 0.31f; ink(c, fl, day ? hx(0xc98a54) : hx(0x4a3a58)); fill(c, std::fabs(p.y + 0.3f) - 0.012f, day ? WHT : hx(0x7a78a0)); if (fl < -0.02f && std::fabs(std::fmod(p.y + 3.f, 0.09f) - 0.045f) < 0.002f) c = c * 0.86f;
}
static void phoneIn(V3& c, V2 p, V2 o, V2 h, double t, bool night, Face f, V2 rh, float ms, float my) {  // phone with Mama on the screen
    float d = rbox(p, o, h, 0.03f); if (d > 0.03f) return; ink(c, d, hx(0x2a2d3c), 0.004f); float e = rbox(p, o, {h.x - 0.014f, h.y - 0.02f}, 0.018f);
    if (e < 0.004f) { V3 s; V2 q = p - o; s = night ? vgrad(q, hx(0x1a2150), hx(0x3b4482), h.y, -h.y) : vgrad(q, hx(0xbfe6ff), hx(0xfff0c8), h.y, -h.y); if (night) { stars(s, q, {0, 0}, 0.7f, 0, (float)t); moon(s, q, {h.x * 0.6f, h.y * 0.68f}, h.x * 0.16f); }
        mama(s, q, {0, my}, ms, t, rh, {-0.1f, 0.2f}, f); c = mix(c, s, cov(e)); }
    fill(c, rbox(p, o + V2{0, h.y - 0.011f}, {0.02f, 0.003f}, 0.003f), hx(0x777a8a));
}
static void smallPhone(V3& c, V2 p, V2 o, float s, float a) { V2 q = rot(p - o, -a) * (1 / s); ink(c, rbox(q, {0, 0}, {0.024f, 0.042f}, 0.007f) * s, hx(0x2a2d3c), 0.003f); fill(c, rbox(q, {0, 0}, {0.018f, 0.034f}, 0.004f) * s, hx(0x8fd4ff)); }
static void beam(V3& c, V2 p, V2 a, V2 dir, float L, float w0, float w1, float al) { V2 q{dot(p - a, dir), dot(p - a, V2{-dir.y, dir.x})}; if (q.x > 0 && q.x < L && al > 0) fill(c, std::fabs(q.y) - (w0 + (w1 - w0) * q.x / L), hx(0xfff2a8), al); }
static void torch(V3& c, V2 p, V2 o, float a, float s, float on) {
    V2 q = rot(p - o, -a) * (1 / s); V2 hd[4] = {{0.03f, -0.02f}, {0.075f, -0.034f}, {0.075f, 0.034f}, {0.03f, 0.02f}};
    ink(c, std::min(rbox(q, {-0.01f, 0}, {0.05f, 0.018f}, 0.006f), sdPoly(hd, 4, q)) * s, RED, 0.003f); fill(c, rbox(q, {0.0f, 0.004f}, {0.01f, 0.005f}, 0.004f) * s, WHT);
    ink(c, rbox(q, {0.079f, 0}, {0.006f, 0.033f}, 0.003f) * s, mix(GREY, hx(0xfff2a8), on), 0.0025f);
}
static void sunGuy(V3& c, V2 p, V2 o, float r, double t) {  // the sun on holiday: hat, suitcase, little legs
    for (int k = -1; k <= 1; k += 2) { float st = 0.25f * r * (float)std::sin(t * 9 + (k > 0 ? 3.14 : 0)); fill(c, sdSeg(p, o + V2{k * 0.35f * r, -0.8f * r}, o + V2{k * 0.35f * r + st, -1.65f * r}) - 0.006f, INK); ink(c, ell(p, o + V2{k * 0.35f * r + st + 0.12f * r, -1.68f * r}, {0.27f * r, 0.13f * r}), BLUE, 0.0025f); }
    Face f; f.happy = true; sun(c, p, o, r, t, &f);
    ink(c, ell(p, o + V2{0, 0.78f * r}, {0.95f * r, 0.17f * r}), hx(0xf3dfae), 0.003f); ink(c, std::max(ell(p, o + V2{0, 0.8f * r}, {0.52f * r, 0.6f * r}), o.y + 0.8f * r - p.y), hx(0xf3dfae), 0.003f); fill(c, std::max(std::fabs(p.x - o.x) - 0.5f * r, std::fabs(p.y - o.y - 0.92f * r) - 0.07f * r), RED);
    V2 b = o + V2{1.55f * r, -0.85f * r}; fill(c, sdSeg(p, o + V2{0.9f * r, -0.2f * r}, b + V2{0, 0.5f * r}) - 0.006f, INK); ink(c, std::fabs(rbox(p, b + V2{0, 0.42f * r}, {0.2f * r, 0.16f * r}, 0.05f * r)) - 0.004f, WOODD, 0.002f); ink(c, rbox(p, b, {0.5f * r, 0.36f * r}, 0.08f * r), WOOD, 0.003f); fill(c, std::max(std::fabs(std::fabs(p.x - b.x) - 0.28f * r) - 0.045f * r, std::fabs(p.y - b.y) - 0.35f * r), GOLD);
}
static void spinArrow(V3& c, V2 p, V2 o, float rx, float ry, float a0, float a1, float w, V3 col) {  // curved arrow along an ellipse
    float d = 1e9f; auto P = [&](float a) { return o + V2{rx * std::cos(a), ry * std::sin(a)}; }; constexpr int N = 14; for (int i = 0; i < N; i++) d = std::min(d, sdSeg(p, P(a0 + (a1 - a0) * i / N), P(a0 + (a1 - a0) * (i + 1) / N)) - w);
    V2 e = P(a1), u = e - P(a1 - 0.08f * (a1 > a0 ? 1 : -1)); u = u * (1 / std::max(1e-5f, len(u))); V2 n{-u.y, u.x}; V2 tr[3] = {e + u * (w * 5), e + n * (w * 3), e - n * (w * 3)}; ink(c, std::min(d, sdPoly(tr, 3, p)), col, 0.003f);
}
static const V3 WR = hx(0xffdfb0), WM = hx(0xbfdcee);
static void drawScene(V3& c, V2 p, const St& s) {
    double t = s.t;
    switch (s.sc) {
    case 0: {
        float sp = E(rl::RAATH - 0.45, rl::RAATH + 0.05, t), X = 0.6f - 0.6f * sp, kx = -0.27f * sp;  // the second half slides in from the right
        if (p.x < X) {
            room(c, p, t, true, WR, {-0.3f - 0.07f * sp, 0.2f}, 0.95f); clockF(c, p, {0.2f - 0.3f * sp, 0.3f}, 0.06f + 0.01f * (1 - sp), 8.0f);
            float r = t < 2.9 && t > rl::CALL ? 1.f : 0.f; Face f; f.look = {0.9f, 0.1f}; f.happy = t < rl::RAATH - 0.5 && std::fmod(t, 3.0) > 1.4; f.open = talk(t, rl::KAHAN, V[0] + D[0]) || (t > rl::RAATH && t < rl::RAATH + 0.9);
            V2 b{kx, -0.48f}; float ks = 1.3f - 0.12f * sp; kid(c, p, b, ks, t, RIYA, {0.105f, 0.25f}, {-0.09f, 0.12f}, f); V2 ph = b + V2{0.115f, 0.285f} * ks; smallPhone(c, p, ph, 1.15f, -0.15f + 0.1f * r * (float)std::sin(t * 50));
            if (r > 0) for (int k = 1; k <= 3; k++) { float u = (float)std::fmod(t * 1.6 + k / 3.0, 1.0); fill(c, std::max(std::fabs(len(p - ph) - 0.05f - 0.1f * u) - 0.004f, 0.05f - (p.x - ph.x)), RED, 1 - u); }
        } else {
            V2 q = p - V2{X, 0}; room(c, q, t, false, WM, {0.36f, 0.2f}, 0.8f); clockF(c, q, {0.12f, 0.3f}, 0.06f, 9.5f); glow(c, q, {0.05f, -0.05f}, 0.25f, hx(0xffd98a), 0.25f);
            Face f; f.look = {-0.8f, 0.0f}; f.open = std::fmod(t, 1.9) > 1.4 && t < rl::KAHAN; V2 b{0.29f, -0.48f}; mama(c, q, b, 1.03f, t, {0.1f, 0.21f}, {-0.12f, 0.42f}, f); smallPhone(c, q, b + V2{-0.13f, 0.46f} * 1.03f, 1.05f, 0.15f);
        }
        ink(c, std::fabs(p.x - X) - 0.005f, WHT, 0.004f);
        tag(c, p, rl::T_IND, {-0.29f, 0.47f}, SP(rl::RAATH, 0.5, t) * 1.05f, SAFF, INK); tag(c, p, rl::T_USA, {0.29f, 0.47f}, SP(rl::RAATH + 0.1, 0.5, t) * 1.05f, USAC, WHT);
        float a = SP(rl::KAHAN + 0.5, 0.5, t); bubble(c, p, {-0.2f, 0.25f}, {0.17f, 0.085f}, {-0.26f, 0.08f}, a); if (a > 0) { sun(c, p, {-0.26f, 0.25f}, 0.037f * a, t); text(c, p, rl::QM, {-0.12f, 0.255f}, a * 0.85f, RED); }
        break; }
    case 1: {
        room(c, p, t, true, WR, {-0.33f, 0.26f}, 1.0f); sunburst(c, p, {-0.33f, 0.29f}, (float)t * 0.3f, 0.35f * E(rl::MERA, rl::MERA + 0.5, t), 0.6f, hx(0xfff6c0));
        if (t > rl::MERA) { Face g; g.happy = true; sun(c, p, {-0.33f, 0.29f}, 0.075f + 0.008f * (float)std::sin(t * 6), t, &g); }
        Face k; k.look = t > rl::MERA + 0.6 ? V2{-0.3f, 0.95f} : V2{0.9f, 0.2f}; k.open = t > rl::MERA + 0.6; kid(c, p, {-0.33f, -0.48f}, 1.05f, t, RIYA, {0.13f, 0.2f}, {-0.09f, 0.12f}, k);
        Face m; m.happy = t < rl::MERA + 0.2 || std::fmod(t, 1.6) < 0.7; m.open = !m.happy && talk(t, rl::MERA, V[1] + D[1]); float ha = t < rl::MERA ? 0.008f * std::fabs((float)std::sin(t * 14)) : 0.f; float pt = E(rl::MERA + 0.2, rl::MERA + 0.6, t);
        phoneIn(c, p, {0.17f, -0.09f + ha}, {0.235f, 0.33f}, t, true, m, V2{0.12f, 0.24f} * (1 - pt) + V2{-0.03f, 0.44f} * pt + V2{0.12f, 0.0f} * pt, 1.08f, -0.62f + ha);
        float a = SP(rl::MERA + 0.1, 0.5, t); say(c, p, rl::T_MERA, {0.17f, 0.42f}, {0.16f, 0.1f}, a * 1.0f);
        if (a > 0) arrow(c, p, {-0.05f, 0.35f}, {-0.17f, 0.32f}, 0.009f, RED, E(rl::MERA + 0.6, rl::MERA + 0.8, t));
        break; }
    case 2: {
        room(c, p, t, true, WR, {0.36f, 0.0f}, 0.8f); float a = SP(V[2] + 0.35, 0.6, t);
        Face k; k.look = {0.4f, 0.95f}; k.open = talk(t, rl::TOUR, V[2] + D[2]); kid(c, p, {-0.24f, -0.48f}, 1.1f, t, RIYA, {0.06f, 0.255f}, {-0.09f, 0.12f}, k);
        V2 o{0.02f, 0.3f}; think(c, p, o, 0.225f, {-0.2f, 0.06f}, a);
        if (a > 0.9f) {
            for (int k2 = 0; k2 < 2; k2++) { V2 b{k2 ? 0.25f : -0.24f, 0.13f}; ink(c, std::max(ell(p, b, {0.115f, 0.055f}), b.y - p.y), k2 ? USAC : SAFF, 0.003f); tag(c, p, k2 ? rl::T_USA : rl::T_IND, b + V2{0, 0.018f}, 0.72f, WHT, INK); }
            float u = E(rl::TOUR - 0.3, V[2] + D[2] + 0.1, t); for (int i = 0; i < 12; i++) { float v = (i + 0.5f) / 12; fill(c, len(p - V2{-0.22f + 0.46f * v, 0.24f + 0.13f * 4 * v * (1 - v)}) - 0.0045f, GREY, v < u ? 0.f : 0.9f); }
            sunGuy(c, p, {-0.21f + 0.4f * u, 0.27f + 0.08f * 4 * u * (1 - u) + 0.006f * std::fabs((float)std::sin(t * 9))}, 0.045f, t);
            text(c, p, rl::QM, {0.02f + 0.0f, 0.22f}, SP(rl::TOUR + 1.6, 0.5, t) * 0.75f, RED);
        }
        break; }
    case 3: {
        room(c, p, t, true, WR, {-0.36f, 0.28f}, 0.85f);
        Face m; m.happy = std::fmod(t, 2.2) < 0.5; m.open = !m.happy && talk(t, V[3], V[3] + D[3]); phoneIn(c, p, {0.3f, 0.3f}, {0.15f, 0.17f}, t, true, m, {0.12f, 0.24f}, 0.66f, -0.36f);
        float b = SP(rl::BALL, 0.5, t), tr = SP(rl::TORCH, 0.5, t), su = SP(rl::ISSUN, 0.5, t), ea = E(rl::ISEARTH, rl::ISEARTH + 0.5, t);
        Face k; k.happy = t > rl::ISEARTH + 0.9; k.look = t > rl::ISEARTH - 0.1 ? V2{-0.9f, 0} : t > rl::TORCH ? V2{0.9f, 0} : t > rl::BALL ? V2{-0.9f, 0} : V2{0.7f, 0.9f}; V2 bs{0, -0.48f};
        kid(c, p, bs, 1.25f, t, RIYA, V2{0.07f, 0.1f} * (1 - E(rl::TORCH - 0.3, rl::TORCH, t)) + V2{0.16f, 0.27f} * E(rl::TORCH - 0.3, rl::TORCH, t), V2{-0.07f, 0.1f} * (1 - E(rl::BALL - 0.3, rl::BALL, t)) + V2{-0.16f, 0.25f} * E(rl::BALL - 0.3, rl::BALL, t), k);
        V2 bo{-0.27f, -0.07f}; float R = 0.105f * b * (1 + 0.25f * ea); if (R > 0.01f) { V3 w = c; globe(w, p, bo, R, 78 - 12 * (float)(t - rl::ISEARTH), 0); V3 v = c; globe(v, p, bo, R, 0, 0, true); c = mix(v, w, ea); }
        V2 to = bs + V2{0.185f, 0.28f} * 1.25f; if (tr > 0.05f) { beam(c, p, to + rot(V2{0.13f, 0}, 0.9f), rot(V2{1, 0}, 0.9f), 0.35f, 0.035f, 0.15f, 0.55f * E(rl::ISSUN - 0.2, rl::ISSUN, t)); torch(c, p, to, 0.9f, 1.45f * tr, E(rl::ISSUN - 0.2, rl::ISSUN, t)); }
        if (su > 0.05f) { Face g; g.happy = true; sun(c, p, {0.41f, -0.03f}, 0.045f * su, t, &g); } tag(c, p, rl::T_SUN, {0.4f, -0.18f}, su * 1.15f, YEL, INK); tag(c, p, rl::T_EARTH, {-0.3f, -0.26f}, SP(rl::ISEARTH + 0.1, 0.5, t) * 1.15f, BLUE, WHT);
        break; }
    case 4: {
        c = vgrad(p, hx(0x1a1f48), hx(0x2c2f62), 0.8f, -0.3f); ink(c, p.y + 0.31f, hx(0x3a3052)); float on = E(rl::SHINE, rl::SHINE + 0.12, t); V2 g{0.24f, 0.05f}; float R = 0.185f; V2 b{-0.36f, -0.48f}, to = b + V2{0.165f, 0.37f} * 1.18f; V2 dir = (g - to) * (1 / len(g - to)); float an = std::atan2(dir.y, dir.x);
        beam(c, p, to + dir * 0.12f, dir, len(g - to) - 0.12f, 0.035f, R * 0.97f, 0.42f * on); glow(c, p, {-0.1f, 0}, 0.5f, hx(0xfff2a8), 0.2f * on);
        ink(c, rbox(p, g + V2{0, -R - 0.075f}, {0.014f, 0.08f}, 0.004f), WOOD, 0.003f); ink(c, ell(p, {g.x, -0.3f}, {0.1f, 0.024f}), WOOD, 0.003f);
        globe(c, p, g, R, 5, 1.f); if (len(p - g) < R) c = c * (0.45f + 0.55f * on); fill(c, std::fabs(len(p - g) - R) - 0.0025f, INK);
        Face k; k.look = {0.9f, 0.4f}; k.open = t > rl::UJ && t < rl::AN; k.happy = t > rl::AN + 0.4; kid(c, p, b, 1.18f, t, RIYA, {0.14f, 0.32f}, {-0.09f, 0.12f}, k); torch(c, p, to, an, 1.4f, on);
        tag(c, p, rl::T_DAY, {0.1f, 0.33f}, SP(rl::UJ + 0.1, 0.5, t) * 1.3f, YEL, INK); tag(c, p, rl::T_NIGHT, {0.41f, 0.33f}, SP(rl::AN, 0.5, t) * 1.3f, hx(0x4a4f9a), WHT);
        break; }
    case 5: {  // from above the pole; the two of them stand on the ball
        c = vgrad(p, hx(0x1a1f48), hx(0x2c2f62), 0.8f, -0.5f); V2 g{0.08f, 0.06f}; float R = 0.215f, u = E(rl::GHUM, rl::USAD + 0.5, t), turn = 42 + 170 * u; V2 to{-0.5f, g.y};
        beam(c, p, to + V2{0.13f, 0}, {1, 0}, g.x - to.x - 0.13f, 0.05f, R * 1.0f, 0.42f); glow(c, p, {-0.2f, g.y}, 0.4f, hx(0xfff2a8), 0.2f); 
        for (int k = 0; k < 2; k++) {  // Riya at 78 E, Mama at 90 W
            float a = ((k ? -80.f : 78.f) + turn) * (float)PI / 180; V2 q = rot(p - g, -(a - (float)PI / 2)); bool dk = std::cos(a) > 0.08f; Face f; f.happy = !dk; f.blink = dk ? 1.f : 0.f; f.cheek = 1; V3 w = c;
            if (k) mama(w, q, {0, R - 0.004f}, 0.33f, t, dk ? V2{0.09f, 0.2f} : V2{0.12f, 0.5f}, {-0.09f, 0.2f}, f); else kid(w, q, {0, R - 0.004f}, 0.42f, t, RIYA, dk ? V2{0.08f, 0.1f} : V2{0.11f, 0.34f}, {-0.08f, 0.1f}, f);
            bool on = std::fabs(w.x - c.x) + std::fabs(w.y - c.y) + std::fabs(w.z - c.z) > 0.004f; c = dk && on ? mix(w, DARKC, 0.35f) : w;
        }
        globeTop(c, p, g, R, turn, 1); torch(c, p, to, 0, 1.6f, 1);
        spinArrow(c, p, g, R * 0.42f, R * 0.42f, 0.6f + 6 * u, 0.6f + 6 * u + 2.0f, 0.007f, YEL);
        for (int k = 0; k < 2; k++) { float a = ((k ? -80.f : 78.f) + turn) * (float)PI / 180; V2 d = rot(V2{1, 0}, a); V2 o = g + d * (R + 0.225f) + V2{0.09f * clampf(d.x * 3, -1, 1), -0.13f * sstep(0.7f, 0.95f, std::fabs(d.x))}; o.x = clampf(o.x, -0.42f, 0.44f); tag(c, p, k ? rl::T_USA : rl::T_IND, o, 1.0f, k ? USAC : SAFF, k ? WHT : INK); }
        tag(c, p, rl::T_DAY, {-0.3f, 0.57f}, SP(SC[5] + 0.3, 0.5, t) * 1.2f, YEL, INK); tag(c, p, rl::T_NIGHT, {0.38f, 0.57f}, SP(SC[5] + 0.4, 0.5, t) * 1.2f, hx(0x4a4f9a), WHT);
        break; }
    case 6: {
        c = vgrad(p, hx(0x0c1030), hx(0x1c2358), 0.8f, -0.8f); stars(c, p, {0, 0}, 1, 0, (float)t); V2 so{-0.52f, 0.06f}, g{0.2f, 0.04f}; float R = 0.19f;
        glow(c, p, so, 0.75f, hx(0xffc04a), 0.6f); beam(c, p, so, {1, 0}, g.x - so.x, 0.12f, R, 0.16f); Face f; f.happy = std::fmod(t, 2.6) < 1.7; f.look = {0.9f, 0}; sun(c, p, so, 0.2f, t * 0.6, &f);
        float lon = 78 - 75 * (float)(t - SC[6]); globe(c, p, g, R, lon, 1); { V2 ax = rot(V2{0, 1}, -0.3f); for (int k = -1; k <= 1; k += 2) ink(c, sdSeg(p, g + ax * (k * (R + 0.005f)), g + ax * (k * (R + 0.05f))) - 0.006f, WHT, 0.0025f); }
        { V2 q = rot(p - g, 0.3f); spinArrow(c, q, {0, 0}, R * 1.22f, R * 0.3f, -2.7f, -0.55f, 0.008f, YEL); }
        float a = SP(rl::ONE, 0.5, t); tag(c, p, rl::T_STILL, {-0.3f, -0.28f}, SP(V[6] + 0.9, 0.5, t) * 1.0f, YEL, INK); tag(c, p, rl::T_SPIN, {0.22f, -0.35f}, SP(V[6] + 2.0, 0.5, t) * 1.05f, BLUE, WHT);
        if (a > 0.02f) { V2 o{0.2f, 0.41f}; float r = 0.085f * a, u = clampf((float)((t - rl::ONE) / 1.6), 0, 1); ink(c, len(p - o) - r, WHT, 0.004f); float an = std::fmod(std::atan2(p.x - o.x, p.y - o.y) + 6.2832f, 6.2832f); fill(c, std::max(std::fabs(len(p - o) - r * 0.8f) - r * 0.13f, an < 6.2832f * u ? -1.f : 1.f), GRN); text(c, p, rl::T_24, o, a * 1.15f, INK); }
        break; }
    case 7: {
        if (p.x < 0) { room(c, p, t, false, WR, {-0.38f, 0.2f}, 0.8f); clockF(c, p, {-0.12f, 0.3f}, 0.06f, 8.5f); glow(c, p, {-0.12f, 0}, 0.28f, hx(0xffd98a), 0.25f); Face f; f.look = {0.9f, 0.1f}; f.happy = t > rl::GM + 0.9 && t < rl::NOW; f.open = talk(t, rl::GM, V[7] + D[7]); V2 b{-0.27f, -0.48f}; kid(c, p, b, 1.18f, t, RIYA, {0.105f, 0.25f}, {-0.1f, 0.3f + 0.02f * (float)std::sin(t * 9)}, f); smallPhone(c, p, b + V2{0.115f, 0.285f} * 1.18f, 1.15f, -0.15f); }
        else { room(c, p, t, true, WM, {0.37f, 0.2f}, 0.85f); clockF(c, p, {0.12f, 0.3f}, 0.06f, 10.0f); Face f; f.look = {-0.8f, 0}; f.happy = std::fmod(t, 2.4) > 0.9; V2 b{0.29f, -0.48f}; mama(c, p, b, 1.03f, t, {0.14f, 0.5f + 0.02f * (float)std::sin(t * 9)}, {-0.12f, 0.42f}, f); smallPhone(c, p, b + V2{-0.13f, 0.46f} * 1.03f, 1.05f, 0.15f); }
        ink(c, std::fabs(p.x) - 0.005f, WHT, 0.004f); tag(c, p, rl::T_IND, {-0.29f, 0.47f}, 1.05f, SAFF, INK); tag(c, p, rl::T_USA, {0.29f, 0.47f}, 1.05f, USAC, WHT);
        say(c, p, rl::T_GM, {-0.21f, 0.18f}, {-0.25f, 0.07f}, SP(rl::GM, 0.5, t) * (1 - E(rl::NOW - 0.2, rl::NOW, t)) * 1.05f); text(c, p, rl::QM, {0.0f, 0.2f}, SP(rl::NOW + 0.3, 0.5, t) * (1.2f + 0.06f * (float)std::sin(t * 6)), YEL);
        break; }
    }
}
static V3 pixel(const St& s, float x, float y) {
    V2 P{x, y}; float z = 1 + 0.07f * s.push; V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c; drawScene(c, p, s); finishLook(c, P, s.t);
    drawUI(c, P, s.t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out49/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
