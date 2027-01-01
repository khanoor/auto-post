// s52 "Doodh se dahi kaise banta hai?" - story reel. Dadi stirs a spoon of curd into warm milk and promises magic by morning. Pinki wonders who works in
// the pot all night: tiny bacteria that eat the milk's sugar, double again and again, and turn it sour, which sets the milk.
#include "story2.hpp"
#include "timeline52.hpp"
#include "reel52.hpp"
using namespace tl;
static St prep(int f) { return prepStory(f, SC, END); }
static const V3 MILK = hx(0xfffdf6), MILKD = hx(0xdfe9f4), JC[4] = {hx(0xffc56a), hx(0x9ad8f0), hx(0xc4aef8), hx(0xffa3b5)};
static void table(V3& c, V2 p, float y, bool night) { V3 w = night ? hx(0x8a5a4c) : hx(0xc78450); ink(c, rbox(p, {0, y - 0.024f}, {0.7f, 0.024f}, 0.006f), w, 0.004f); ink(c, rbox(p, {0, y - 0.26f}, {0.62f, 0.21f}, 0.004f), w * 0.8f, 0.004f); for (int k = -2; k <= 2; k++) fill(c, std::max(std::fabs(p.x - k * 0.22f) - 0.0025f, p.y - y + 0.05f), w * 0.6f); }
static void spoonS(V3& c, V2 p, V2 o, float s, float a, float fillA) { V2 q = rot(p - o, -a) * (1 / s); if (len(q) > 0.4f) return; ink(c, rbox(q, {0.15f, 0}, {0.13f, 0.008f}, 0.007f) * s, GREY, 0.0032f); ink(c, ell(q, {0, 0}, {0.045f, 0.027f}) * s, GREY, 0.0032f); if (fillA > 0) ink(c, std::min(ell(q, {0, 0.012f}, {0.036f, 0.02f}), len(q - V2{-0.006f, 0.024f}) - 0.016f) * s, WHT, 0.0025f, fillA); }
static void sparkles(V3& c, V2 p, V2 o, float R, double t, int n, float a) { for (int i = 0; i < n; i++) { float an = i * 2.4f + (float)t * 0.3f, r = R * (0.7f + 0.3f * (float)rnd(i, 3)); V2 q = p - o - V2{std::cos(an), std::sin(an) * 0.8f} * r; float tw = std::max(0.f, (float)std::sin(t * 4 + i * 1.7)); fill(c, std::fabs(q.x * q.y) * 90 + len(q) - 0.03f * tw, hx(0xfff2a0), a); } }
static void steam(V3& c, V2 p, V2 o, double t, float a) { for (int k = -1; k <= 1; k++) { float y = p.y - o.y; if (y < 0 || y > 0.2f) continue; fill(c, std::fabs(p.x - o.x - k * 0.05f - 0.014f * std::sin(y * 34 - (float)t * 4 + k)) - 0.0055f, WHT, a * std::sin(y / 0.2f * (float)PI)); } }
static void drawScene(V3& c, V2 p, const St& s) {
    double t = s.t; const float HP = (float)PI;
    switch (s.sc) {
    case 0: {
        kitchen2(c, p, t, true); window2(c, p, {-0.3f, 0.34f}, {0.12f, 0.11f}, true, t); shelf(c, p, {0.33f, 0.44f}, 0.16f);
        V2 d{0.25f, -0.56f}; float ds = 1.38f; float dip = E(rl::SPOON - 0.1, rl::SPOON + 0.7, t), st = E(rl::SPOON + 0.8, rl::SPOON + 1.1, t) * (1 - E(rl::WHAT - 0.2, rl::WHAT + 0.1, t)); V2 mp{-0.02f, -0.2f}; V2 sp = mp + V2{-0.01f, 0.37f} + V2{0.0f, -0.135f} * dip + V2{0.025f * (float)std::sin(t * 6), 0.006f * (float)std::cos(t * 6)} * st; float sa = 0.35f + 0.5f * dip; V2 hand = sp + rot(V2{0.26f, 0}, sa) * 0.68f;
        Face f; f.look = {-0.8f, -0.6f}; f.happy = t > 1.0 && t < 2.2; woman(c, p, d, ds, t, DADI, {0.1f, 0.22f}, (hand - d) * (1 / ds), f);
        table(c, p, -0.2f, true); steam(c, p, mp + V2{0, 0.28f}, t, 0.8f); matka(c, p, mp, 1.15f, 0.02f + 5, MILK);
        if (sp.y > mp.y + 0.25f) spoonS(c, p, sp, 0.72f, sa, 1 - E(rl::SPOON + 0.6, rl::SPOON + 0.8, t)); else { V3 k = c; spoonS(k, p, sp, 0.72f, sa, 0); if (p.y > mp.y + 0.245f) c = k; }
        V2 hd = hand; ink(c, len(p - hd) - 0.027f, SKIN, 0.003f);
        Face k; k.look = {0.9f, 0.5f}; k.open = talk(t, 4.44, V[0] + D[0]); float in = E(1.2, 2.2, t); kid(c, p, {-0.72f + 0.37f * in, -0.5f + 0.02f * std::fabs((float)std::sin(t * 11)) * (in < 1 ? 1.f : 0.f)}, 1.12f, t, PINKI, {0.1f, 0.15f + 0.12f * E(rl::WHAT - 0.3, rl::WHAT, t)}, {-0.09f, 0.14f}, k);
        tag(c, p, rl::T_MILK, {-0.02f, -0.3f}, SP(0.8, 0.5, t) * (1 - E(rl::SPOON - 0.2, rl::SPOON, t)) * 1.1f, CREAM, INK); tag(c, p, rl::T_SPOON, {0.02f, -0.3f}, SP(rl::SPOON, 0.5, t) * (1 - E(rl::WHAT - 0.3, rl::WHAT - 0.1, t)) * 1.1f, CREAM, INK);
        say(c, p, rl::T_WHAT, {-0.33f, 0.15f}, {-0.33f, 0.0f}, SP(rl::WHAT, 0.5, t) * 1.15f);
        break; }
    case 1: {  // magic by morning
        kitchen2(c, p, t, true); window2(c, p, {0.02f, 0.42f}, {0.1f, 0.075f}, true, t); float m = E(rl::MAGIC - 0.1, rl::MAGIC + 0.5, t); sunburst(c, p, {0.0f, -0.02f}, (float)t * 0.3f, 0.5f * m, 0.6f, hx(0xfff2a0));
        Face f; f.happy = t < rl::MAGIC; f.look = {-0.9f, -0.2f}; f.open = talk(t, rl::MAGIC, V[1] + D[1]); V2 d{0.3f, -0.64f}; woman(c, p, d, 1.5f, t, DADI, {0.1f, 0.2f}, V2{-0.15f, 0.34f} + V2{0.02f, 0.16f} * m, f);
        table(c, p, -0.2f, true); float lid = 0.22f * (1 - E(V[1], V[1] + 0.7, t)); matka(c, p, {0.0f, -0.2f}, 1.15f, lid, MILK); Face k; k.look = {0.8f, 0.4f}; k.open = m > 0.5f; kid(c, p, {-0.34f, -0.5f}, 1.2f, t, PINKI, {0.1f, 0.16f + 0.1f * m}, {-0.1f, 0.16f + 0.1f * m}, k); sparkles(c, p, {0, 0.02f}, 0.25f, t, 9, m);
        say(c, p, rl::T_MAGIC, {-0.1f, 0.28f}, {0.17f, 0.13f}, SP(rl::MAGIC, 0.5, t) * 1.15f, hx(0xfff0b0));
        break; }
    case 2: {  // awake in bed
        c = vgrad(p, hx(0x3b3f78), hx(0x6a5f9c), 0.8f, -0.4f); fill(c, std::max(std::fabs(std::fmod(p.x + 3.f, 0.12f) - 0.06f) - 0.002f, -1.f), hx(0x4a4d88), 0.6f); window2(c, p, {0.36f, 0.36f}, {0.11f, 0.12f}, true, t); fill(c, p.y + 0.42f, hx(0x3a2f58)); fill(c, std::fabs(p.y + 0.42f) - 0.003f, INK);
        ink(c, rbox(p, {-0.17f, -0.1f}, {0.26f, 0.2f}, 0.06f), WOODD, 0.004f); ink(c, rbox(p, {-0.17f, -0.07f}, {0.17f, 0.085f}, 0.05f), WHT, 0.0035f);
        Face k; k.look = {(float)std::sin(t * 1.4) * 0.8f, 0.9f}; k.open = talk(t, rl::INPOT + 1.2, V[2] + D[2]); kid(c, p, {-0.17f, -0.43f}, 1.18f, t, PINKI, {0.09f, 0.2f}, {-0.09f, 0.2f}, k);
        { V2 q = p - V2{0.02f, -0.34f}; float d = rbox(q, {0, 0}, {0.5f, 0.115f - 0.012f * std::sin(p.x * 9)}, 0.05f); ink(c, d, hx(0xf28fb0), 0.004f); float cx = std::fmod(p.x + 3.f, 0.13f) - 0.065f, cy = std::fmod(p.y + 3.f, 0.11f) - 0.055f; fill(c, std::max(d + 0.006f, len(V2{cx, cy}) - 0.017f), hx(0xfff0b0)); ink(c, rbox(p, {0.0f, -0.235f}, {0.475f, 0.022f}, 0.02f), WHT, 0.0035f); for (int i = -1; i <= 1; i += 2) ink(c, len(p - V2{-0.17f + i * 0.12f, -0.225f}) - 0.027f, SKIN, 0.003f); }
        float a = SP(rl::INPOT, 0.6, t); think(c, p, {0.08f, 0.35f}, 0.125f, {-0.09f, 0.13f}, a); if (a > 0.1f) { matka(c, p, {0.03f, 0.235f}, 0.55f * a, 0, MILK); float sh = 0.004f * (float)std::sin(t * 30); (void)sh; text(c, p, rl::QM, {0.17f, 0.33f}, 0.9f * a * (1 + 0.1f * (float)std::sin(t * 6)), RED); }
        break; }
    case 3: {  // who is inside
        kitchen2(c, p, t, true); table(c, p, -0.27f, true); matka(c, p, {-0.33f, -0.27f}, 0.85f, 0, MILK); float a = SP(V[3] + 0.3, 0.7, t), sm = E(rl::UNSEEN - 0.1, rl::UNSEEN + 0.5, t); V2 o{0.1f, 0.1f}; float r = 0.34f * a;
        fill(c, std::min(sdSeg(p, {-0.33f, -0.19f}, o + V2{-0.2f, 0.27f} * a), sdSeg(p, {-0.33f, -0.19f}, o + V2{-0.02f, -0.34f} * a)) - 0.003f, CREAM, a); fill(c, len(p - V2{-0.33f, -0.19f}) - 0.014f, CREAM);
        float d = len(p - o) - r; ink(c, d - 0.014f, WOOD, 0.004f); if (d < 0.01f) { V3 k = mix(MILK, MILKD, 0.5f + 0.5f * std::sin(p.x * 9 + p.y * 7 + (float)t)); float z = 1 - 0.72f * sm; for (int i = 0; i < 9; i++) { float an = i * 2.4f + 0.2f * (float)std::sin(t * 0.8 + i), R = i == 0 ? 0 : 0.1f + 0.022f * i; V2 m = o + V2{std::cos(an) * R * 1.1f, std::sin(an) * R} + V2{0.012f * (float)std::sin(t * 2 + i), 0.012f * (float)std::cos(t * 1.7 + i * 2)}; Face f; f.happy = i % 2; f.look = {(float)std::sin(t + i), 0.2f}; if (SP(V[3] + 0.8 + 0.1 * i, 0.5, t) > 0.05f) jeevanu(k, p, m, (i == 0 ? 0.85f : 0.6f) * z * SP(V[3] + 0.8 + 0.1 * i, 0.5, t), t, JC[i % 4], 0.4f * (float)std::sin(i * 2.1 + t * 0.6), f); } ink(c, d, k, 0.003f); }
        tag(c, p, rl::T_JEEV, {0.1f, -0.3f}, SP(V[3] + 1.3, 0.5, t) * 1.2f, YEL, INK); tag(c, p, rl::T_SMALL, {0.1f, 0.34f}, SP(rl::SMALL + 0.1, 0.5, t) * 1.25f, RED, WHT);
        break; }
    case 4: {  // eat and double
        c = mix(MILK, MILKD, 0.5f + 0.5f * std::sin(p.x * 6 + p.y * 5 + (float)t * 0.8f)); c = mix(c, hx(0xc9d9ee), 0.35f * sstep(0.2f, 0.8f, len(p)));
        double T[4] = {V[4], rl::TWO + 0.25, rl::FOUR, rl::EIGHT}; int n = 0; for (int i = 1; i < 4; i++) if (t > T[i]) n = i; auto P = [&](int lv, int i) { int cols = lv == 0 ? 1 : lv < 3 ? 2 : 2, rows = lv < 2 ? 1 : lv == 2 ? 2 : 4; float gx = lv == 0 ? 0 : 0.4f, gy = lv == 3 ? 0.17f : 0.26f; return V2{((i % cols) - (cols - 1) * 0.5f) * gx, 0.02f + ((rows - 1) * 0.5f - (i / cols)) * gy}; };
        float eat = (float)(t - V[4]); for (int i = 0; i < 12; i++) { double te = V[4] + 0.15 + 0.14 * i; float u = E(te, te + 0.3, t); if (u >= 1) continue; V2 m0{-0.42f + 0.28f * (i % 4), 0.3f - 0.25f * (i / 4)}; if (len(m0) < 0.15f) m0.x += 0.2f; V2 m = m0 + (V2{0, 0} - m0) * u; ink(c, rbox(rot(p - m, i + (float)t), {0, 0}, {0.021f * (1 - u), 0.021f * (1 - u)}, 0.004f), WHT, 0.003f); } (void)eat;
        int cnt = 1 << n; float u = n ? E(T[n], T[n] + 0.45, t) : 0; for (int i = 0; i < cnt; i++) { V2 b = P(n, i), a = n ? P(n - 1, i / 2) : b; if (n == 3) { a = P(2, i / 2); } V2 m = a + (b - a) * u + V2{0.01f * (float)std::sin(t * 3 + i), 0.01f * (float)std::cos(t * 2.6 + i * 2)}; float pre = n < 3 ? E(T[n + 1] - 0.45, T[n + 1], t) : 0; float z = n == 0 ? 2.1f : n == 1 ? 1.5f : n == 2 ? 1.25f : 0.98f; if (n) { float z0 = n == 1 ? 2.1f : n == 2 ? 1.5f : 1.25f; z = z0 * 0.72f + (z - z0 * 0.72f) * u; } Face f; f.happy = (i + (int)(t * 1.2)) % 3 != 0; f.open = n == 0 && t < rl::TWO && std::sin(t * 16) > 0; if (f.open) f.happy = false; jeevanu(c, p, m, z, t, JC[i % 4], 0.12f * (float)std::sin(t * 2 + i), f, pre * 0.9f); }
        tag(c, p, rl::T_SWEET, {0, -0.3f}, SP(V[4] + 0.3, 0.5, t) * (1 - E(rl::TWO - 0.1, rl::TWO + 0.1, t)) * 1.3f, CREAM, INK);
        { V2 o{0, 0.47f}; float a = SP(n ? T[n] : V[4] + 0.2, 0.45, t); ink(c, len(p - o) - 0.078f * a, GRN, 0.004f); text(c, p, rl::T_1 + n, o + V2{0, 0}, a * 0.85f, WHT); }
        break; }
    case 5: {  // sour milk sets
        float so = E(V[5] + 0.3, rl::SET - 0.3, t), se = E(rl::SETS - 0.2, rl::SETS + 1.1, t); c = vgrad(p, hx(0x4d5186), hx(0x8f83ad), 0.8f, -0.4f); fill(c, p.y + 0.38f, hx(0x6a4450)); fill(c, std::fabs(p.y + 0.38f) - 0.003f, INK);
        V2 o{-0.06f, -0.03f}; V2 h{0.37f, 0.33f}; float d = smin(ell(p, o + V2{0, -0.06f}, {0.39f, 0.29f}), rbox(p, o + V2{0, 0.2f}, {0.27f, 0.12f}, 0.015f), 0.03f); ink(c, d, hx(0xc8693a), 0.005f); float in = std::max(std::min(ell(p, o + V2{0, -0.06f}, {0.355f, 0.255f}), sdBox(p - o - V2{0, 0.2f}, V2{0.235f, 0.16f})), p.y - o.y - 0.322f); ink(c, in, hx(0x7a3c22), 0.003f); (void)h;
        float y = o.y + 0.2f + 0.018f * (1 - se) * std::sin(p.x * 16 + (float)t * 5) + 0.004f * se * std::sin(p.x * 30); V3 mk = mix(MILK, hx(0xfff3cf), 0.8f * so); mk = mix(mk, hx(0xfffaf0), se); fill(c, std::max(in + 0.004f, p.y - y), mk); fill(c, std::max(in + 0.004f, std::fabs(p.y - y) - 0.004f), hx(0xd9c9a8), 0.8f);
        if (se > 0) { V2 g{std::fmod(p.x + 3 + 0.03f * std::sin(p.y * 20), 0.12f) - 0.06f, std::fmod(p.y + 3 + 0.03f * std::sin(p.x * 17), 0.1f) - 0.05f}; fill(c, std::max({in + 0.02f, p.y - y + 0.02f, std::fabs(len(g) - 0.043f) - 0.0022f}), hx(0xe3d3b0), 0.75f * se); }
        for (int i = 0; i < 8; i++) { V2 m = o + V2{-0.24f + 0.16f * (i % 4), 0.08f - 0.17f * (i / 4)} + V2{0.03f * (float)std::sin(t * 1.5 + i), 0.02f * (float)std::cos(t * 1.9 + i)} * (1 - 0.85f * se); Face f; f.happy = true; jeevanu(c, p, m, 0.7f, t, JC[i % 4], 0.3f * (float)std::sin(i * 1.7f), f); }
        { V2 g{0.45f, -0.24f}; float H = 0.46f; ink(c, rbox(p, g + V2{0, H * 0.5f}, {0.026f, H * 0.5f}, 0.025f), WHT, 0.0035f); fill(c, std::max(rbox(p, g + V2{0, H * 0.5f}, {0.019f, H * 0.5f - 0.007f}, 0.018f), p.y - g.y - H * (0.08f + 0.84f * so)), mix(hx(0xfff0a0), hx(0xc8d82a), so)); V2 lm = g + V2{0, H + 0.075f}; ink(c, std::min(ell(p, lm, {0.052f, 0.04f}), ell(p, lm, {0.068f, 0.013f})), hx(0xffe033), 0.0035f); tag(c, p, rl::T_SOUR, g + V2{-0.01f, -0.06f}, 1.0f + 0.1f * so, hx(0xe6ee7a), INK); }
        if (se > 0.05f) { V2 b = o + V2{0.12f, 0.2f}; float w = 0.1f * std::exp(-(float)(t - rl::SETS - 1.0) * 1.5f) * (float)std::sin((t - rl::SETS) * 16) * (t > rl::SETS + 0.9 ? 1.f : 0.f); float dn = 0.3f * (1 - E(rl::SETS + 0.5, rl::SETS + 0.9, t)); V2 q = rot(p - b - V2{0, dn}, w); V3 k = c; ink(k, rbox(q, {0, 0.07f}, {0.009f, 0.14f}, 0.008f), GREY, 0.0035f); if (p.y > y || dn > 0.2f) c = mix(c, k, E(rl::SETS + 0.4, rl::SETS + 0.5, t)); }
        tag(c, p, rl::T_SET, {-0.06f, 0.43f}, SP(rl::SETS + 0.9, 0.5, t) * 1.25f, GRN, WHT);
        break; }
    case 6: {  // morning
        kitchen2(c, p, t, false); window2(c, p, {-0.33f, 0.36f}, {0.12f, 0.1f}, false, t); float op = E(V[6] + 0.9, rl::WOW - 0.3, t), da = E(rl::DAHI - 0.2, rl::DAHI + 0.3, t); sunburst(c, p, {0.06f, 0.1f}, (float)t * 0.4f, E(rl::WOW - 0.2, rl::WOW + 0.2, t), 0.75f, hx(0xffe98a));
        Face f; f.happy = true; woman(c, p, {0.36f, -0.56f}, 1.28f, t, DADI, {0.1f, 0.25f}, {-0.1f, 0.24f}, f); table(c, p, -0.2f, false); matka(c, p, {0.04f, -0.2f}, 1.2f, 0.17f * op, MILK, 1.6f);
        if (op > 0.5f) for (int i = 0; i < 3; i++) fill(c, ell(p, {0.0f + 0.04f * i, 0.072f}, {0.018f, 0.005f}), hx(0xe3d9c4));
        Face k; k.open = t > rl::WOW - 0.1 && t < rl::DAHI + 0.5; k.happy = t > rl::DAHI + 0.5; k.look = {0.9f, 0.4f}; float j = 0.05f * std::fabs((float)std::sin(t * 8)) * E(rl::WOW, rl::WOW + 0.2, t); kid(c, p, {-0.3f, -0.5f + j}, 1.25f, t, PINKI, V2{0.1f, 0.22f} + V2{0.03f, 0.13f} * op, V2{-0.1f, 0.15f} + V2{0, 0.18f} * E(rl::WOW, rl::WOW + 0.3, t), k);
        sparkles(c, p, {0.04f, 0.13f}, 0.26f, t, 10, op); tag(c, p, rl::T_DAHI, {0.0f, 0.47f}, SP(rl::DAHI + 0.2, 0.5, t) * (1.2f + 0.1f * da), GRN, WHT);
        break; }
    case 7: {  // the tired little workers
        kitchen2(c, p, t, false); sunburst(c, p, {0, 0}, (float)t * 0.25f, 0.8f, 1.1f, hx(0xfff3c0)); table(c, p, -0.25f, false); bool q2 = t > rl::LIKE - 0.2;
        V2 b{0, -0.1f}; for (int i = 0; i < 5; i++) { float hop = q2 ? 0.02f * std::fabs((float)std::sin(t * 5 + i)) : 0; Face f; f.happy = true; f.open = false; jeevanu(c, p, b + V2{-0.16f + 0.08f * i, 0.055f + 0.035f * (i % 2 ? 1 : 0) + 0.03f * (2 - std::abs(i - 2)) + hop}, 0.72f, t, JC[i % 4], 0.5f * (0.3f * (i - 2)), f); }
        { float d = std::max(ell(p, b + V2{0, 0.02f}, {0.245f, 0.17f}), p.y - b.y - 0.02f); fill(c, ell(p, b + V2{0, 0.025f}, {0.225f, 0.045f}), INK); fill(c, ell(p, b + V2{0, 0.025f}, {0.22f, 0.041f}), WHT); ink(c, std::max(d, -ell(p, b + V2{0, 0.04f}, {0.225f, 0.035f})), hx(0x4f9fd8), 0.0045f); fill(c, std::max(d + 0.01f, std::fabs(p.y - b.y + 0.05f - 0.012f * std::sin(p.x * 50)) - 0.005f), WHT); }
        Face k; k.happy = !q2; k.look = {0, 0}; kid(c, p, {-0.37f, -0.48f}, 1.2f, t, PINKI, {0.11f, 0.3f}, {-0.1f, 0.3f + 0.02f * (float)std::sin(t * 8)}, k); Face f; f.happy = true; woman(c, p, {0.39f, -0.5f}, 1.12f, t, DADI, {0.1f, 0.24f}, {-0.12f, 0.35f}, f);
        for (int i = 0; i < 4; i++) { float u = (float)std::fmod(t * 0.35 + i * 0.25, 1.0); heart(c, p, {-0.18f + 0.12f * i, 0.14f + 0.28f * u}, 0.022f, hx(0xff6f8f), std::sin(u * HP)); }
        break; }
    }
}
static V3 pixel(const St& s, float x, float y) {
    V2 P{x, y}; float z = 1 + 0.07f * s.push; V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c; drawScene(c, p, s); finishLook(c, P, s.t);
    drawUI(c, P, s.t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out52/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
