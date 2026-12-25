// s47 "Shehad kaise banta hai?" - story reel. On her first day at work Mithu the bee brings home nectar, but it is thin like water.
// Her big sister shows her: from mouth to mouth, into the cells, fanned with wings until it thickens, then sealed with wax.
#include "story.hpp"
#include "timeline47.hpp"
#include "reel47.hpp"
using namespace tl;
static St prep(int f) { return prepStory(f, SC, END); }
static const V3 BEEY = hx(0xffc62e), BEEB = hx(0x3a2618), NECT = hx(0xd8f2ea), HONEY = hx(0xf5a313), HONEYD = hx(0xd07c08), COMB = hx(0xf0b03c), COMBD = hx(0xc67f1c), WAXC = hx(0xffe6a6);
static V3 juice(float k) { return mix(NECT, HONEY, k); }

struct BeeO { int kind = 0; float flap = 1; V2 rh{0.1f, -0.04f}, lh{-0.1f, -0.04f}; float bag = -1; V3 bagc{0, 0, 0}; float beak = 0; };  // kind 0 Mithu (pink bow), 1 Didi (red scarf, bindi), 2 worker
static void bee(V3& c, V2 p, V2 o, float s, double t, Face f, const BeeO& b) {
    V2 q = (p - o) * (1.f / s);
    if (len(q) > 0.36f) return;
    float fl = 0.3f * b.flap * (float)std::sin(t * 45 + b.kind);
    for (int k = -1; k <= 1; k += 2) for (int j = 0; j < 2; j++) {
        V2 w = rot(q - V2{k * 0.05f, 0.0f}, -k * (0.45f - 0.6f * j + fl)); float d = ell(w, {k * (0.12f - 0.02f * j), 0.01f}, {0.12f - 0.03f * j, 0.052f - 0.012f * j});
        fill(c, d * s, hx(0xeaf6ff), 0.75f); fill(c, (std::fabs(d) - 0.003f) * s, INK, 0.75f);
    }
    V2 st[3] = {{-0.02f, -0.2f}, {0.02f, -0.2f}, {0, -0.255f}}; ink(c, sdPoly(st, 3, q) * s, BEEB, 0.0025f);
    float bd = ell(q, {0, -0.105f}, {0.092f, 0.112f});
    ink(c, bd * s, BEEY);
    for (int k = 0; k < 3; k++) fill(c, std::max(bd + 0.001f, std::fabs(q.y + 0.065f + 0.055f * k + 1.2f * q.x * q.x) - 0.0125f) * s, BEEB);
    if (b.bag >= 0) {  // honey stomach seen through the belly
        V2 bo{0, -0.115f}; float r = 0.066f, d = len(q - bo) - r; ink(c, d * s, WHT, 0.003f);
        fill(c, std::max(d + 0.007f, q.y - (bo.y - r + 2 * r * b.bag + 0.004f * std::sin(q.x * 70 + (float)t * 7))) * s, b.bagc);
        fill(c, (std::fabs(d) - 0.003f) * s, INK);
    }
    for (int k = -1; k <= 1; k += 2) { V2 sh{k * 0.07f, -0.03f}, h = k > 0 ? b.rh : b.lh; fill(c, (sdSeg(q, sh, h) - 0.0085f) * s, INK); ink(c, (len(q - h) - 0.0155f) * s, BEEB, 0.0025f); fill(c, (sdSeg(q, {k * 0.035f, -0.195f}, {k * 0.05f, -0.24f}) - 0.0075f) * s, INK); }
    for (int k = -1; k <= 1; k += 2) { V2 a{k * 0.035f, 0.15f}, m{k * 0.05f, 0.2f}, e{k * 0.08f, 0.215f + 0.006f * (float)std::sin(t * 6 + k)}; fill(c, std::min(sdSeg(q, a, m), sdSeg(q, m, e)) * s - 0.0045f * s, INK); ink(c, (len(q - e) - 0.0125f) * s, BEEB, 0.002f); }
    V2 h{0, 0.075f};
    ink(c, (len(q - h) - 0.092f) * s, BEEY);
    fill(c, std::max(len(q - h) - 0.092f, h.y + 0.062f - 0.35f * std::fabs(q.x) - q.y) * s, BEEB);
    f.sep = 0.038f; f.er = 0.022f; f.my = -0.037f; f.mw = 0.02f; f.ey = -0.002f; f.blink = std::max(f.blink, blinkAt(t, b.kind * 0.9 + 0.3));
    face(c, q - h, s, f);
    if (b.beak > 0) fill(c, (sdSeg(q, h + V2{0, -0.05f}, h + V2{0, -0.05f - 0.07f * b.beak}) - 0.005f) * s, BEEB);
    if (b.kind == 0) { V2 bo{0.055f, 0.155f}; for (int k = -1; k <= 1; k += 2) { V2 tr[3] = {bo, bo + V2{k * 0.045f, 0.026f}, bo + V2{k * 0.045f, -0.026f}}; ink(c, sdPoly(tr, 3, q) * s, hx(0xf0609a), 0.0025f); } ink(c, (len(q - bo) - 0.011f) * s, hx(0xf0609a), 0.0025f); }
    if (b.kind == 1) { ink(c, (sdSeg(q, {-0.055f, -0.012f}, {0.055f, -0.012f}) - 0.017f) * s, RED, 0.003f); ink(c, (sdSeg(q, {0.045f, -0.02f}, {0.065f, -0.075f}) - 0.013f) * s, RED, 0.003f); fill(c, (len(q - h - V2{0, 0.034f}) - 0.0065f) * s, RED); }
}
struct Hex { float d; V2 q; int id; };  // d < 0 inside a cell (negative distance to its wall), q = local, id = hash
static Hex hexAt(V2 p, float sz) {
    V2 u = p * (1 / sz) + V2{50, 51.9615f}; auto md = [](float a, float m) { return a - m * std::floor(a / m) - m * 0.5f; };
    V2 a{md(u.x, 1.f), md(u.y, 1.7320508f)}, b{md(u.x - 0.5f, 1.f), md(u.y - 0.8660254f, 1.7320508f)}; V2 g = dot(a, a) < dot(b, b) ? a : b; V2 id = u - g; V2 h{std::fabs(g.x), std::fabs(g.y)};
    return {(std::max(h.x, h.x * 0.5f + h.y * 0.8660254f) - 0.5f) * sz, g * sz, (int)std::lround(id.x * 2) * 131 + (int)std::lround(id.y / 0.8660254f)};
}
static void hive(V3& c, V2 p, float dark = 0) {  // inside the hive
    c = vgrad(p, hx(0xffcf5e), hx(0xe08e22), 0.8f, -0.6f);
    Hex h = hexAt(p, 0.17f); float r = h2(h.id, 3);
    fill(c, h.d + 0.012f, mix(hx(0xf3b03a), hx(0xd98b20), r), 0.55f);
    fill(c, std::max(h.d + 0.012f, h.q.y + 0.02f), mix(hx(0xe59a1e), hx(0xc87614), r), 0.35f);
    fill(c, -h.d - 0.006f, hx(0xffdc86), 0.28f);
    c = c * (1 - dark);
}
static void jar(V3& c, V2 p, V2 o, float s, float fillA, int label = -1) {
    if (s <= 0.01f) return; V2 q = (p - o) * (1 / s);
    float d = rbox(q, {0, 0}, {0.1f, 0.105f}, 0.035f); ink(c, d * s, hx(0xf3fbff), 0.0035f);
    fill(c, std::max(d + 0.01f, q.y + 0.1f - 0.19f * fillA) * s, HONEY); fill(c, rbox(q, {-0.072f, 0.0f}, {0.007f, 0.06f}, 0.007f) * s, WHT, 0.7f);
    ink(c, rbox(q, {0, 0.118f}, {0.09f, 0.022f}, 0.008f) * s, RED, 0.003f);
    if (label >= 0) { ink(c, rbox(q, {0, -0.01f}, {0.082f, 0.032f}, 0.006f) * s, CREAM, 0.0025f); text(c, p, label, o + V2{0, -0.01f} * s, s * 0.95f, INK); }
}
static void flower(V3& c, V2 p, V2 o, float s, double t, V3 col, float base) {
    V2 sw{0.01f * (float)std::sin(t * 1.5 + o.x * 9), 0}; o = o + sw;
    if (p.y < o.y + 0.13f * s && std::fabs(p.x - o.x) < 0.16f * s) {
        ink(c, sdSeg(p, o, {o.x - sw.x, base}) - 0.007f, LEAF, 0.0025f);
        ink(c, ell(rot(p - V2{o.x + 0.035f, o.y - 0.13f * s}, -0.6f), {0, 0}, {0.04f, 0.016f}), LEAF, 0.0025f);
        for (int k = 0; k < 6; k++) { V2 q = rot(p - o, -k * 1.0472f); ink(c, ell(q, {0, 0.065f * s}, {0.033f * s, 0.05f * s}), col, 0.003f); }
        ink(c, len(p - o) - 0.034f * s, hx(0xffd23e), 0.003f);
    }
}
static void leafCup(V3& c, V2 p, V2 o, float s, double t, V3 liq, bool drip) {  // little green cup full of nectar
    V2 q = (p - o) * (1 / s); if (len(q) > 0.3f) return;
    float d = std::max(ell(q, {0, 0.02f}, {0.085f, 0.075f}), q.y - 0.02f); ink(c, ell(q, {0, 0.02f}, {0.085f, 0.022f}) * s, liq, 0.003f); ink(c, std::max(d, 0.02f - 0.022f * std::sqrt(std::max(0.f, 1 - sq(q.x / 0.085f))) - q.y > 0 ? d : d) * s, LEAF, 0.0035f);
    ink(c, ell(q, {0, 0.02f}, {0.085f, 0.022f}) * s, liq, 0.003f);
    if (drip) for (int k = 0; k < 2; k++) { float u = (float)std::fmod(t * 1.1 + k * 0.5, 1.0); ink(c, sdDrop(q, {0.075f, 0.0f - 0.2f * u * u}, 0.011f) * s, liq, 0.002f, 1 - u * u); }
}
static void drawScene(V3& c, V2 p, const St& s) {
    double t = s.t;
    switch (s.sc) {
    case 0: {
        hive(c, p); fill(c, p.y + 0.44f, hx(0xb8701a)); fill(c, std::fabs(p.y + 0.44f) - 0.003f, INK);
        V2 en{-0.42f, 0.2f}; ink(c, len(p - en) - 0.13f, hx(0xa8dcff), 0.006f); fill(c, len(p - en - V2{0.03f, 0.03f}) - 0.035f, hx(0xfff2a0));
        for (int i = 0; i < 2; i++) { BeeO w; w.kind = 2; Face f; f.happy = i; bee(c, p, {0.4f - 0.1f * i + 0.015f * (float)std::sin(t * 1.7 + i * 2), 0.36f - 0.25f * i}, 0.42f, t + i, f, w); }
        float in = E(0.0, 1.4, t); V2 o = en + (V2{0.0f, -0.05f} - en) * in + V2{0, 0.02f * (float)std::sin(t * 3)}; float z = 0.5f + 0.95f * in;
        Face f; f.happy = t < rl::THIN - 0.2; f.look = {0.3f, -0.9f}; if (t > rl::WHERE) f.look = {0.f, 0.9f}; f.open = talk(t, rl::THIN + 0.4, V[0] + D[0]); f.sad = !f.happy && !f.open;
        BeeO m; float cup = E(rl::RAS - 0.2, rl::RAS + 0.4, t); m.rh = V2{0.12f, 0.04f} * (1 - cup) + V2{0.09f, -0.08f} * cup; m.lh = V2{-0.12f, 0.04f} * (1 - cup) + V2{-0.05f, -0.1f} * cup;
        bee(c, p, o, z, t, f, m);
        if (cup > 0) leafCup(c, p, o + V2{0.03f, -0.12f} * z, 1.25f * cup, t, NECT, t > rl::THIN);
        tag(c, p, rl::T_DAY1, {0.0f, 0.4f}, SP(1.2, 0.5, t) * (1 - E(rl::THIN - 0.3, rl::THIN, t)) * 1.1f, hx(0xf0609a), WHT);
        float a = SP(rl::THIN + 0.5, 0.5, t) * (1 - E(rl::WHERE - 0.25, rl::WHERE, t));
        say(c, p, rl::T_WATER, {0.1f, 0.4f}, {0.05f, 0.24f}, a);
        float b = SP(rl::WHERE, 0.5, t); bubble(c, p, {0.18f, 0.38f}, {0.19f, 0.115f}, {0.07f, 0.17f}, b);
        jar(c, p, {0.1f, 0.375f}, 0.68f * b, 0.8f); text(c, p, rl::QM, {0.27f, 0.385f}, b, RED);
        break; }
    case 1: {  // you do not find honey, you make it
        hive(c, p); fill(c, p.y + 0.44f, hx(0xb8701a)); fill(c, std::fabs(p.y + 0.44f) - 0.003f, INK);
        Face f; f.look = {0.8f, 0.5f}; f.open = t > rl::MAKE + 0.3; BeeO m; m.rh = {0.06f, -0.1f}; m.lh = {-0.05f, -0.1f};
        bee(c, p, {-0.28f, -0.14f + 0.015f * (float)std::sin(t * 3)}, 1.05f, t, f, m); leafCup(c, p, {-0.27f, -0.26f + 0.015f * (float)std::sin(t * 3)}, 0.9f, t, NECT, false);
        Face d; d.happy = t < rl::NOTGET; d.look = {-0.8f, -0.2f}; d.open = talk(t, rl::NOTGET, V[1] + D[1]); BeeO w; w.kind = 1; float up = E(rl::MAKE, rl::MAKE + 0.3, t); w.lh = V2{-0.12f, -0.02f} * (1 - up) + V2{-0.13f, 0.1f} * up; w.rh = {0.12f, -0.1f};
        bee(c, p, {0.21f, -0.06f + 0.015f * (float)std::sin(t * 2.6 + 1)}, 1.45f, t, d, w);
        say(c, p, rl::T_NOT, {-0.05f, 0.36f}, {0.12f, 0.2f}, SP(rl::NOTGET, 0.5, t) * (1 - E(rl::MAKE - 0.2, rl::MAKE, t)));
        say(c, p, rl::T_MAKE, {-0.03f, 0.38f}, {0.12f, 0.2f}, SP(rl::MAKE, 0.5, t) * 1.12f, hx(0xfff0b0));
        break; }
    case 2: {  // the flower field
        c = vgrad(p, hx(0x7cc8f5), hx(0xdff4ff), 0.8f, -0.2f); sun(c, p, {-0.38f, 0.38f}, 0.07f, t);
        for (int k = 0; k < 2; k++) fill(c, sdCloud(p, {-0.65f + (float)std::fmod(t * 0.02 + 0.6 * k + 0.3, 1.3), 0.42f - 0.12f * k}, 0.05f), WHT, 0.95f);
        hills(c, p, -0.12f, hx(0x8fd07a)); ground(c, p, -0.27f, hx(0x5fb35a));
        static const V3 FC[4] = {hx(0xf0609a), hx(0xff8a3c), hx(0x9a6af0), hx(0xf25a5a)}; static const float FX[4] = {-0.4f, -0.13f, 0.16f, 0.43f}, FY[4] = {-0.13f, -0.2f, -0.12f, -0.2f};
        for (int i = 0; i < 9; i++) flower(c, p, {-0.52f + 0.13f * i, -0.27f - 0.02f * (i % 2)}, 0.5f, t, FC[(i + 1) % 4], -0.36f);
        for (int i = 0; i < 4; i++) flower(c, p, {FX[i], FY[i]}, 1.15f, t, FC[i], -0.47f);
        float zoom = E(rl::BAG - 0.2, rl::BAG + 0.5, t); double L = (rl::BAG - V[2]) / 3; double q = std::max(0.0, (t - V[2]) / L); int i = std::min(2, (int)q); float fr = q >= 3 ? 1.f : (float)(q - i), mv = sstep(0.55f, 1.f, fr); int j = std::min(3, i + 1);
        V2 a{FX[i], FY[i] + 0.25f}, b{FX[j], FY[j] + 0.25f}; if (q >= 3) a = b = V2{FX[3], FY[3] + 0.25f}; V2 o = a + (b - a) * mv + V2{0, 0.07f * std::sin(mv * (float)PI) + 0.008f * (float)std::sin(t * 5)};
        o = o * (1 - zoom) + V2{-0.02f, 0.08f + 0.012f * (float)std::sin(t * 3)} * zoom; float z = 0.72f + 0.95f * zoom;
        float fil = clampf((float)((t - V[2]) / (rl::BAG + 1.6 - V[2])), 0.05f, 0.92f);
        Face f; f.happy = zoom > 0.5f || fr < 0.5f; BeeO m; m.beak = 1 - std::max(mv, zoom); m.bag = zoom > 0.05f ? fil : -1; m.bagc = NECT * 0.92f; m.flap = 1; bee(c, p, o, z, t, f, m);
        for (int k = 0; k < 6; k++) { float u = (float)std::fmod(t * 0.9 + k / 6.0, 1.0); if (zoom > 0.5f) { V2 st{-0.4f + 0.8f * (k % 2), -0.1f}; V2 m2 = st + (o + V2{0, 0.03f * z} - st) * u + V2{0, 0.08f * std::sin(u * 3.14f)}; ink(c, sdDrop(p, m2, 0.012f), NECT, 0.0025f, (1 - u) * (1 - E(rl::BAG + 1.6, rl::BAG + 1.9, t))); } }
        float tg = SP(rl::BAG + 0.5, 0.5, t); if (tg > 0) arrow(c, p, {0.32f, -0.21f}, {0.12f, -0.12f}, 0.007f, INK, tg); tag(c, p, rl::T_BAG, {0.36f, -0.24f}, tg * 1.1f, CREAM, INK);
        tag(c, p, rl::T_NECTAR, {0.2f, 0.33f}, SP(V[2] + 0.8, 0.5, t) * (1 - zoom) * 1.1f, CREAM, INK);
        break; }
    case 3: {  // from mouth to mouth
        hive(c, p, 0.05f); ink(c, rbox(p, {0, -0.32f}, {0.6f, 0.03f}, 0.01f), COMBD, 0.004f);
        double q = std::max(0.0, (t - V[3] - 0.5) / ((V[3] + D[3] - V[3] - 0.9) / 3)); int i = std::min(3, (int)q); float fr = q >= 3 ? 0 : (float)(q - i), mv = sstep(0.3f, 0.95f, fr);
        static const float X[4] = {-0.41f, -0.14f, 0.14f, 0.41f}; float prog = clampf((float)q / 3.f, 0, 1);
        for (int k = 0; k < 4; k++) {
            Face f; bool has = k == i && mv < 0.5f, next = k == i + 1 && mv > 0.2f; f.open = (k == i && mv > 0.05f && mv < 0.6f) || (next && mv < 1); f.look = {k <= i ? 0.8f : -0.8f, -0.1f}; f.happy = !f.open && (k < i || has);
            BeeO b; b.kind = k == 0 ? 0 : k == 1 ? 1 : 2; b.flap = 0.4f; b.rh = {0.1f, -0.0f}; b.lh = {-0.1f, 0.0f}; bee(c, p, {X[k], -0.08f + (k % 2 ? 0.08f : 0) + 0.008f * (float)std::sin(t * 4 + k)}, 0.86f, t, f, b);
        }
        int n = std::min(3, i + 1); auto M = [&](int k) { return V2{X[k], -0.05f + (k % 2 ? 0.07f : 0)}; }; V2 dp = M(i) + (M(n) - M(i)) * mv + V2{0, 0.17f * std::sin(mv * (float)PI) + 0.02f}; V3 col = juice(0.75f * prog);
        glow(c, p, dp, 0.13f, WHT, 0.6f); ink(c, sdDrop(p, dp, 0.034f), col, 0.0035f); fill(c, len(p - dp - V2{-0.012f, 0.008f}) - 0.007f, WHT, 0.9f);
        for (int k = 0; k < 4; k++) { V2 o{-0.24f + 0.16f * k, 0.36f}; bool on = k <= i; ink(c, sdDrop(p, o, 0.036f * (on ? 1.f : 0.8f)), on ? juice(0.25f * k) : hx(0xc9a24a), 0.003f, on ? 1.f : 0.5f); if (k < 3) arrow(c, p, o + V2{0.05f, 0.01f}, o + V2{0.115f, 0.01f}, 0.005f, INK, k < i ? 1.f : 0.35f); }
        break; }
    case 4: {  // into the cells: still runny
        hive(c, p, 0.1f); V2 o{0, 0.02f}; float sz = 0.235f, fl = E(V[4] + 0.2, rl::STILL - 0.3, t);
        Hex h = hexAt(p - o, sz); V2 cc = p - h.q; bool in = std::fabs(cc.x) < 0.5f && std::fabs(cc.y - 0.0f) < 0.33f;
        if (in) {
            ink(c, -h.d - 0.5f, COMB); c = WAXC; fill(c, h.d + 0.012f, hx(0x9a5a12)); fill(c, std::fabs(h.d + 0.012f) - 0.003f, INK);
            float dl = 0.12f * h2(h.id, 7), lv = clampf((fl - dl) / 0.85f, 0, 1) * 0.62f; float y = -sz * 0.57f + sz * 1.1f * lv + 0.006f * std::sin(p.x * 40 + (float)t * 6);
            fill(c, std::max(h.d + 0.017f, h.q.y - y), juice(0.4f)); fill(c, std::max(h.d + 0.017f, std::fabs(h.q.y - y) - 0.003f), WHT, 0.7f);
            fill(c, std::max(h.d + 0.02f, ell(h.q, {-0.05f, -0.06f}, {0.012f, 0.028f})), WHT, 0.5f);
        }
        for (int k = 0; k < 2; k++) if (fl < 1) { V2 a{k ? 0.24f : -0.24f, 0.26f}; float u = (float)std::fmod(t * 1.6 + k * 0.5, 1.0); ink(c, sdDrop(p, a + V2{0, -0.17f * u}, 0.018f), juice(0.4f), 0.0025f, 1 - u * u); }
        float dn = E(rl::STILL - 0.3, rl::STILL + 0.2, t);
        for (int k = 0; k < 2; k++) { Face f; f.sad = dn > 0.5f; f.look = {k ? -0.4f : 0.4f, -0.9f}; f.open = k == 0 && talk(t, rl::STILL, V[4] + D[4]); BeeO b; b.kind = k; b.lh = {-0.07f, -0.12f}; b.rh = {0.07f, -0.12f}; bee(c, p, {k ? 0.25f : -0.25f, 0.33f + 0.012f * (float)std::sin(t * 3 + k)}, 0.72f + 0.1f * k, t, f, b); }
        if (dn > 0) for (int k = 0; k < 4; k++) { float X = -0.36f + 0.24f * k, u = (float)std::fmod(t * 0.9 + k * 0.29, 1.0); ink(c, sdDrop(p, {X, -0.31f - 0.12f * u}, 0.014f), juice(0.4f), 0.0025f, dn * (1 - u)); }
        tag(c, p, rl::T_STILL, {0, 0.02f}, SP(rl::STILL, 0.5, t) * 1.35f, RED, WHT);
        break; }
    case 5: {  // everyone fans
        hive(c, p, 0.08f); float dry = E(rl::DRY - 0.8, V[5] + D[5] - 0.2, t);
        V2 o{0, -0.22f}; float w = 0.3f, hh = 0.13f, d = rbox(p, o, {w, hh}, 0.02f); ink(c, d - 0.018f, WAXC, 0.004f); ink(c, d, hx(0x9a5a12), 0.003f);
        float lv = o.y - hh + 2 * hh * (0.88f - 0.3f * dry) + (0.009f * (1 - 0.8f * dry)) * std::sin(p.x * 24 + (float)t * 7); V3 jc = juice(0.4f + 0.6f * dry);
        fill(c, std::max(d + 0.004f, p.y - lv), jc); fill(c, std::max(d + 0.004f, std::fabs(p.y - lv) - 0.004f), WHT, 0.6f);
        Face lf; lf.happy = dry > 0.6f; lf.look = {0, 0.8f}; if (p.y < lv) face(c, (p - V2{0, -0.27f}) * (1 / 1.0f), 1.0f, lf);
        for (int k = 0; k < 14; k++) { float u = (float)std::fmod(t * 0.55 + rnd(k, 2), 1.0); V2 m{-0.25f + 0.5f * (float)rnd(k, 3) + 0.03f * std::sin(u * 9 + k), lv + 0.02f + 0.48f * u}; float al = E(rl::DRY - 0.4, rl::DRY + 0.2, t) * std::sin(u * (float)PI); ink(c, sdDrop(p, m, 0.0135f), hx(0x9fdcff), 0.0025f, al); }
        float fan = E(V[5] + 0.7, V[5] + 1.2, t);
        for (int k = 0; k < 4; k++) {
            float sd = k % 2 ? 1.f : -1.f; Face f; f.happy = k == 3; f.open = k == 0 && fan > 0; f.look = {-sd * 0.8f, -0.6f}; BeeO b; b.kind = k == 0 ? 0 : k == 1 ? 1 : 2; b.flap = 0.5f + 1.3f * fan; b.lh = {-0.11f, -0.07f}; b.rh = {0.11f, -0.07f};
            V2 bo{sd * (0.41f - 0.03f * (k / 2)), k < 2 ? -0.09f : 0.2f}; bee(c, p, bo + V2{0, 0.012f * (float)std::sin(t * 5 + k)}, 0.82f - 0.1f * (k / 2), t, f, b);
            for (int j = 0; j < 3; j++) { float u = (float)std::fmod(t * 1.5 + j / 3.0 + k * 0.2, 1.0); V2 st = bo + V2{-sd * (0.15f + 0.13f * u), -0.03f - 0.06f * j * 0.7f - 0.1f * u}; V2 q = p - st; fill(c, std::max(std::fabs(q.y - 0.012f * std::sin(q.x * 45)) - 0.0042f, std::fabs(q.x) - 0.045f), WHT, 0.85f * fan * std::sin(u * (float)PI)); }
        }
        V2 g{0, 0.44f}; float L = 0.21f; ink(c, rbox(p, g, {L, 0.016f}, 0.016f), WHT, 0.003f); fill(c, std::max(rbox(p, g, {L - 0.004f, 0.012f}, 0.012f), p.x - (-L + 2 * L * (0.08f + 0.9f * dry))), juice(0.3f + 0.7f * clampf((p.x + L) / (2 * L), 0, 1)));
        ink(c, len(p - g - V2{-L + 2 * L * (0.08f + 0.9f * dry), 0}) - 0.026f, HONEY, 0.003f); tag(c, p, rl::T_THIN, g + V2{-0.33f, 0}, 1, NECT, INK); tag(c, p, rl::T_THICK, g + V2{0.34f, 0}, 1 + 0.2f * SP(rl::THICK, 0.5, t), HONEY, INK);
        break; }
    case 6: {  // golden honey, wax lids
        hive(c, p, 0.12f); float sz = 0.27f; V2 o{0, 0.05f}; sunburst(c, p, o, (float)t * 0.25f, 0.5f * E(V[6], V[6] + 0.6, t), 0.9f, hx(0xfff2b0));
        for (int i = 0; i < 7; i++) {  // one cell and its six neighbours
            V2 cc = o + (i == 0 ? V2{0, 0} : rot(V2{sz, 0}, (i - 1) * 1.0472f)); V2 q = p - cc; V2 h{std::fabs(q.x), std::fabs(q.y)}; float d = std::max(h.x, h.x * 0.5f + h.y * 0.8660254f) - sz * 0.5f; if (d > 0.02f) continue;
            ink(c, d, WAXC, 0.004f); ink(c, d + 0.017f, HONEY, 0.003f); fill(c, std::max(d + 0.02f, q.y + 0.03f + 0.01f * std::sin(q.x * 30 + (float)t * 2)), HONEYD, 0.45f); fill(c, ell(rot(q - V2{-0.045f, 0.045f}, -0.7f), {0, 0}, {0.028f, 0.01f}), WHT, 0.85f);
            float tw_ = std::max(0.f, (float)std::sin(t * 4 + i * 1.9)); V2 k = q - V2{0.04f, 0.03f}; fill(c, std::fabs(k.x * k.y) * 90 + len(k) - 0.022f * tw_, WHT);
            float a = i == 0 ? E(rl::WAX + 2.0, rl::WAX + 2.35, t) : E(rl::WAX + 0.25 * i, rl::WAX + 0.25 * i + 0.3, t);
            if (a > 0) { V2 m = q - V2{0, 0.16f * (1 - a)}; V2 g{std::fabs(m.x), std::fabs(m.y)}; float e = std::max(g.x, g.x * 0.5f + g.y * 0.8660254f) - sz * 0.5f + 0.013f; ink(c, e, hx(0xffdf94), 0.0035f, a); fill(c, std::fabs(e + 0.022f) - 0.002f, hx(0xd9a53c), a); for (int r = 0; r < 5; r++) fill(c, std::max(e + 0.03f, len(m - V2{(float)rnd(i * 7 + r, 2) * 0.16f - 0.08f, (float)rnd(i * 7 + r, 3) * 0.16f - 0.08f}) - 0.006f), hx(0xeec066), a); }
        }
        for (int k = 0; k < 2; k++) { Face f; f.happy = true; BeeO b; b.kind = k; b.lh = {-0.12f, 0.03f}; b.rh = {0.12f, 0.03f}; bee(c, p, {k ? 0.43f : -0.43f, -0.24f + 0.02f * (float)std::sin(t * 4 + k)}, 0.72f, t, f, b); }
        tag(c, p, rl::T_WAX, {0.36f, 0.4f}, SP(rl::WAX + 0.4, 0.5, t) * 1.15f, hx(0xffdf94), INK);
        break; }
    case 7: {  // a lifetime in a teaspoon
        hive(c, p); sunburst(c, p, {0.0f, 0.05f}, (float)t * 0.3f, 0.7f, 1.2f, hx(0xfff2b0)); fill(c, p.y + 0.38f, hx(0xb06a3a)); fill(c, std::fabs(p.y + 0.38f) - 0.003f, INK);
        jar(c, p, {0.31f, -0.2f}, 1.55f, 0.88f, rl::T_HONEY);
        Face f; f.happy = true; BeeO m; m.lh = {-0.12f, 0.06f}; m.rh = {0.125f, 0.0f}; bee(c, p, {-0.27f, -0.1f + 0.02f * (float)std::sin(t * 3)}, 1.25f, t, f, m);
        BeeO w; w.kind = 1; Face g; g.happy = true; bee(c, p, {0.37f, 0.26f + 0.015f * (float)std::sin(t * 2.7)}, 0.66f, t, g, w);
        float a = SP(rl::SPOON - 0.5, 0.6, t); if (a > 0) { V2 so{0.02f, 0.2f}; V2 q = rot(p - so, 0.35f) * (1 / a); ink(c, rbox(q, {-0.2f, 0}, {0.13f, 0.009f}, 0.008f) * a, GREY, 0.003f); ink(c, ell(q, {0, 0}, {0.085f, 0.05f}) * a, GREY, 0.0035f); fill(c, ell(q, {0, 0}, {0.07f, 0.037f}) * a, hx(0xb4bac8)); ink(c, ell(q, {0.01f, -0.004f}, {0.036f, 0.02f}) * a, HONEY, 0.0025f); fill(c, ell(q, {0.0f, 0.004f}, {0.01f, 0.004f}) * a, WHT, 0.9f); }
        tag(c, p, rl::T_LIFE, {-0.05f, 0.4f}, SP(rl::SPOON - 0.2, 0.5, t) * 1.05f, CREAM, INK);
        break; }
    }
}
static V3 pixel(const St& s, float x, float y) {
    V2 P{x, y}; float z = 1 + 0.07f * s.push; V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c; drawScene(c, p, s); finishLook(c, P, s.t);
    drawUI(c, P, s.t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out47/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
