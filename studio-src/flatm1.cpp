// m1 "Lift Ka 13th Floor": a 12-storey building, a button that was never there, and the floor where Kabir is 13 years older.
#include "suspense.hpp"
#include "timelinem1.hpp"
#include "reelm1.hpp"
using namespace tl; using namespace rl;
static const V3 STEEL = hx(0x7d8a9c), GLO = hx(0x5ff0dc);
static void tower(V3& c, V2 p, double t) {
    nightSky(c, p, t, {0.36f, 0.58f}, 0.06f, hx(0x0a1030), hx(0x35466e)); for (int k = 0; k < 9; k++) { float x = -0.6f + 0.15f * k, h = 0.12f + 0.2f * h2(k, 5); fill(c, rbox(p, {x, -0.3f + h * 0.5f}, {0.07f, h * 0.5f + 0.1f}, 0), hx(0x18213f)); }
    float d = rbox(p, {0, 0.1f}, {0.2f, 0.52f}, 0.006f); ink(c, d, hx(0x4a5578), 0.004f); ink(c, rbox(p, {0, 0.635f}, {0.22f, 0.016f}, 0.003f), hx(0x2c3454), 0.003f);
    for (int f = 0; f < 12; f++) for (int k = 0; k < 4; k++) { V2 w{-0.135f + 0.09f * k, -0.33f + 0.08f * f}; if (f == 0 && (k == 1 || k == 2)) continue; bool on = h2(f * 5 + k, 3) > 0.45f; ink(c, rbox(p, w, {0.026f, 0.024f}, 0.002f), on ? hx(0xffd27a) : hx(0x1c2440), 0.0025f); }
    float a = 0.5f + 0.5f * (float)std::sin(t * 3); glow(c, p, {0, 0.71f}, 0.2f, GLO, 0.5f * a); fill(c, std::fabs(rbox(p, {0, 0.695f}, {0.15f, 0.042f}, 0.004f)) - 0.0016f, GLO, 0.45f * a);   // a ghost of a 13th floor
    ink(c, rbox(p, {0, -0.345f}, {0.07f, 0.065f}, 0.003f), hx(0xffe2a0), 0.003f); fill(c, std::fabs(p.x) - 0.002f, INK, p.y < -0.28f && p.y > -0.41f ? 1.f : 0.f); ink(c, rbox(p, {0, -0.255f}, {0.16f, 0.022f}, 0.003f), NAVY, 0.003f); text(c, p, T_BLD, {0, -0.255f}, 0.95f, LAMP); ink(c, p.y + 0.42f, hx(0x232c48), 0.004f);
}
static void panel(V3& c, V2 p, double t, float g, float press) {  // button panel, close up
    c = vgrad(p, STEEL * 0.9f, STEEL * 0.55f, 0.9f, -0.7f); fill(c, std::fabs(std::fmod(p.x * 40 + p.y * 2 + 100.f, 1.f) - 0.5f) - 0.2f, STEEL * 0.8f, 0.08f);
    ink(c, rbox(p, {0, 0.12f}, {0.3f, 0.57f}, 0.03f), hx(0x3a4254), 0.005f); fill(c, std::fabs(rbox(p, {0, 0.12f}, {0.28f, 0.55f}, 0.022f)) - 0.0016f, STEEL);
    for (int k = 0; k < 12; k++) { V2 o{k & 1 ? 0.12f : -0.12f, -0.33f + 0.135f * (k / 2)}; ink(c, len(p - o) - 0.055f, hx(0xc9d0dc), 0.004f); fill(c, std::fabs(len(p - o) - 0.044f) - 0.0018f, hx(0x8792a6)); text(c, p, N1 + k, o, 0.95f, INK); }
    V2 o{0, 0.545f}; float b = 0.7f + 0.3f * (float)std::sin(t * 9); if (g > 0) glow(c, p, o, 0.38f, GLO, 0.75f * g * b); ink(c, len(p - o) - (0.07f - 0.006f * press) * g, mix(hx(0x2a5a60), GLO, g * (0.6f + 0.4f * b)), 0.004f); text(c, p, N13, o, g * (1 - 0.06f * press), INK, g);
    light(c, p, {0, 0.25f}, 1.1f, hx(0x5a6488), V3{1, 1, 1});
}
static void lift(V3& c, V2 p, double t, float dim, float open, int num, bool glo) {  // looking at the doors
    c = vgrad(p, STEEL * 0.75f, STEEL * 0.95f, 0.9f, -0.4f); fill(c, std::fabs(std::fabs(p.x) - 0.42f) - 0.002f, INK, 0.7f); fill(c, std::fabs(p.y + 0.12f) - 0.008f, hx(0xb9c3d2)); ink(c, p.y + 0.42f, hx(0x3c4356), 0.004f);
    ink(c, rbox(p, {0, 0.08f}, {0.315f, 0.5f}, 0.004f), hx(0x4c566a), 0.004f); float in = rbox(p, {0, 0.07f}, {0.29f, 0.49f}, 0.002f);
    for (int k = -1; k <= 1; k += 2) { float x = k * (0.145f + 0.26f * open), d = std::max(in, rbox(p, {x, 0.07f}, {0.145f, 0.49f}, 0.001f)); ink(c, d, vgrad(p, hx(0xaab6c6), hx(0x7a869a), 0.6f, -0.4f), 0.003f); fill(c, std::max(d, std::fabs(p.x - x + k * 0.06f) - 0.012f), WHT, 0.16f); }
    ink(c, rbox(p, {0, 0.655f}, {0.13f, 0.06f}, 0.012f), hx(0x11141f), 0.004f); if (num >= 0) { text(c, p, num, {0, 0.655f}, num == N9 ? 1.7f : 0.8f, glo ? GLO : hx(0xff8a4a)); if (glo) glow(c, p, {0, 0.655f}, 0.3f, GLO, 0.5f); }
    ink(c, rbox(p, {0.375f, 0.0f}, {0.032f, 0.1f}, 0.008f), hx(0x3a4254), 0.003f); for (int k = 0; k < 12; k++) fill(c, len(p - V2{0.363f + 0.024f * (k & 1), -0.07f + 0.022f * (k / 2)}) - 0.0065f, hx(0xc9d0dc)); fill(c, len(p - V2{0.375f, 0.074f}) - 0.011f, GLO); glow(c, p, {0.375f, 0.074f}, 0.12f, GLO, 0.7f);
    light(c, p, {0, 0.25f}, 1.f, hx(0x4c5678), V3{1, 1, 1} * dim);
}
static void hall(V3& c, V2 p, double t) {  // the same lobby, 13 years later
    c = vgrad(p, hx(0x0f2a3c), hx(0x2c6a78), 0.9f, -0.4f); for (int k = -2; k <= 2; k++) { fill(c, rbox(p, {k * 0.27f, 0.1f}, {0.004f, 0.5f}, 0.002f), GLO, 0.35f); }
    for (int k = -1; k <= 1; k += 2) { V2 w{k * 0.36f, 0.12f}; ink(c, rbox(p, w, {0.13f, 0.24f}, 0.02f), hx(0x0c1a34), 0.004f); float d = rbox(p, w, {0.13f, 0.24f}, 0.02f); for (int j = 0; j < 5; j++) { float h = 0.1f + 0.22f * h2(j + 7, k + 4); fill(c, std::max(d, rbox(p, w + V2{-0.1f + 0.05f * j, -0.24f + h * 0.5f}, {0.021f, h * 0.5f}, 0.004f)), hx(0x2b4d86)); fill(c, std::max(d, len(p - w - V2{-0.1f + 0.05f * j, -0.26f + h}) - 0.005f), GLO); }
        float u = (float)std::fmod(t * 0.1 + 0.4 * k + 1, 1.0); V2 car = w + V2{-0.16f + 0.32f * u, 0.1f}; fill(c, std::max(d, rbox(p, car, {0.022f, 0.007f}, 0.006f)), YEL); }
    ink(c, p.y + 0.385f, hx(0x1b4452), 0.003f); ink(c, p.y + 0.42f, hx(0x173743), 0.003f); fill(c, std::fabs(p.y + 0.4f) - 0.0025f, GLO, 0.8f);
    ink(c, rbox(p, {0, 0.66f}, {0.09f, 0.045f}, 0.01f), hx(0x0c1a26), 0.003f); text(c, p, N13, {0, 0.66f}, 0.95f, GLO); glow(c, p, {0, 0.66f}, 0.26f, GLO, 0.45f);
}
static void draw(V3& c, V2 p, const St& s) {
    double t = s.t; float dim = 1; { double k = std::fmod(t * 1.3, 2.1); if (k < 0.07 || (k > 0.18 && k < 0.24)) dim = 0.6f; }
    switch (s.sc) {
    case 0: if (t < LIFT) tower(c, p, t); else panel(c, p, t, E(GLOW - 0.1, GLOW + 0.35, t), 0); break;
    case 1: { lift(c, p, t, dim, 0, B12, false); Face f; f.look = {0.9f, 0.2f}; f.open = t < V[1] + 1.6; figure(c, p, {-0.05f, -0.5f}, 1.2f, t, KABIR, {0.12f, 0.33f}, {-0.07f, 0.11f}, f); bubble(c, p, {-0.2f, 0.27f}, {-0.09f, 0.02f}, T_Q, SP(PS[1][1], 0.6, t)); break; }
    case 2: { float pr = S(PRESS - 0.05, PRESS + 0.05, t); panel(c, p, t, 1, pr); float u = E(SC[2] + 0.1, PRESS, t); float tr = 0.006f * (float)std::sin(t * 31) * (1 - pr); V2 f = V2{0.3f, -0.05f} * (1 - u) + V2{0.03f, 0.49f} * u + V2{tr, 0}; V2 w = f + V2{0.12f, -0.26f}; ink(c, sdSeg(p, w, w + V2{0.45f, -1.3f}) - 0.085f, KABIR.top, 0.005f); ink(c, rbox(rot(p - w - V2{-0.005f, 0.04f}, 0.35f), {0, 0}, {0.085f, 0.09f}, 0.06f), SKIN, 0.004f); ink(c, sdSeg(p, w + V2{-0.05f, 0.08f}, f) - 0.026f, SKIN, 0.004f); ink(c, len(p - w - V2{0.0f, 0.08f}) - 0.055f, SKIN, 0.0f); if (pr > 0) c = c + GLO * (0.25f * (1 - S(PRESS, PRESS + 0.5, t))); break; }
    case 3: { int n = t < F10 ? N9 : t < F11 ? B10 : t < F12 ? B11 : t < F13 ? B12 : B13; bool g = t >= F13; float sh = g ? 0 : 0.004f * (float)std::sin(t * 43); lift(c, p + V2{0, sh}, t, dim, 0, n, g); if (!g) { float u = std::fmod((float)t * 1.6f, 1.f); fill(c, std::max(rbox(p, {0, 0.07f}, {0.012f, 0.49f}, 0), std::fabs(p.y - 0.6f + 1.1f * u) - 0.09f), hx(0xffe9b0), 0.8f); }
        Face f; f.look = {0, 0.95f}; f.open = g; figure(c, p, {-0.02f, -0.5f}, 1.2f, t, KABIR, g ? V2{0.1f, 0.3f} : V2{0.06f, 0.11f}, g ? V2{-0.1f, 0.3f} : V2{-0.06f, 0.11f}, f); break; }
    case 4: { float o = E(OPEN, OPEN + 1.3, t); V3 b; float z = 1 + 0.25f * E(PS[4][1], SC[5], t); V2 q = (p - V2{0, 0.05f}) * (1 / z) + V2{0, 0.05f}; hall(b, q * 1.15f, t); lift(c, q, t, dim, o, B13, true); if (std::max(rbox(q, {0, 0.07f}, {0.29f, 0.49f}, 0.002f), std::fabs(q.x) < 0.26f * o ? -1.f : 1.f) < 0) c = b; glow(c, p, {0, 0}, 0.8f, GLO, 0.22f * o); Look L = KABIR; L.back = true; figure(c, p, {0, -0.52f}, 1.25f, t, L, {0.07f, 0.11f}, {-0.07f, 0.11f}, Face{}); break; }
    case 5: { hall(c, p, t); V2 o{0.12f, 0.2f}; float e = SP(YEAR, 0.6, t); ink(c, rbox(p, o, {0.25f, 0.25f}, 0.012f), BONE, 0.005f); ink(c, rbox(p, o + V2{0, 0.205f}, {0.25f, 0.046f}, 0.012f), RED, 0.004f); text(c, p, T_DEC, o + V2{0, 0.203f}, 1, WHT); for (int k = -1; k <= 1; k += 2) ink(c, rbox(p, o + V2{k * 0.13f, 0.255f}, {0.008f, 0.024f}, 0.006f), IRONC, 0.003f);
        text(c, p, T_YR, o + V2{0, 0.085f}, 0.3f + 0.7f * e, t < YEAR ? BONE : RED); for (int k = 0; k < 28; k++) { V2 g{o.x - 0.18f + 0.06f * (k % 7), o.y - 0.035f - 0.05f * (k / 7)}; fill(c, rbox(p, g, {0.02f, 0.014f}, 0.004f), k == 24 ? TEAL : hx(0xb8ad94)); }
        light(c, p, o, 0.8f, hx(0x6a7a98), V3{1.05f, 1.05f, 1.05f}); Face f; f.look = {0.9f, 0.7f}; f.open = t > YEAR; float u = E(SC[5], SC[5] + 0.9, t); figure(c, p, {-0.55f + 0.27f * u, -0.51f}, 1.15f, t, KABIR, t > YEAR ? V2{0.1f, 0.31f} : V2{0.06f, 0.11f}, t > YEAR ? V2{-0.1f, 0.31f} : V2{-0.06f, 0.11f}, f, u < 0.97f ? 1.2f : 0); break; }
    case 6: { hall(c, p, t); bool tn = t > TURN; Look L = KABIR2; L.back = !tn; Face g; g.look = {-0.7f, -0.4f}; g.open = talk(t, AAO, V[6] + D[6]); float sq = 1 - 0.8f * (float)std::exp(-(t - TURN) * (t - TURN) * 60); V2 q = p; q.x = 0.17f + (p.x - 0.17f) / std::max(0.2f, sq); figure(c, tn || t > TURN - 0.3 ? q : p, {0.17f, -0.51f}, 1.15f, t, L, tn ? V2{0.17f, 0.3f} : V2{0.08f, 0.2f}, {-0.08f, 0.2f}, g); Face f; f.look = {0.8f, 0.6f}; f.open = tn; figure(c, p, {-0.27f, -0.51f}, 1.1f, t, KABIR, {0.06f, 0.11f}, {-0.06f, 0.11f}, f); if (!tn) light(c, p, {-0.25f, -0.2f}, 0.6f, hx(0x4a5a80)); bubble(c, p, {-0.04f, 0.38f}, {0.12f, 0.17f}, T_AAO, SP(AAO, 0.6, t)); break; }
    case 7: { hall(c, p, t); glow(c, p, {0, 0}, 0.7f, GLO, 0.4f * S(SAME, SAME + 0.4, t)); Face f; f.look = {0.8f, 0.5f}; f.open = t > SAME && t < ASK; f.blink = blinkAt(t); if (f.blink == 0) f.blink = 0.001f; Face g = f; g.look = {-0.8f, -0.5f}; g.open = false; if (t > ASK) f.look = g.look = {0, 0}; float w = t > ASK ? 0.03f * (float)std::sin(t * 7) : 0; V2 r{0.05f, 0.1f};
        figure(c, p, {-0.21f, -0.51f}, 1.15f, t, KABIR, r, t > ASK ? V2{-0.12f + w, 0.33f} : V2{-0.06f, 0.11f}, f); figure(c, p, {0.2f, -0.51f}, 1.15f, t, KABIR2, t > ASK ? V2{0.17f + w, 0.5f} : V2{0.08f, 0.2f}, {-0.08f, 0.2f}, g); tag(c, p, T_12, {-0.24f, 0.17f}, SP(SAME, 0.6, t), TEAL, WHT); tag(c, p, T_38, {0.24f, 0.36f}, SP(SAME + 0.3, 0.6, t), TEAL, WHT); break; }
    }
}
static V3 pixel(const St& s, float x, float y) { bool sh = s.sc == 3 && s.t < F13; return pixelH(s, x, y, draw, TITLE, CAPS, 1, {0, 0}, sh ? 0.2f : 0); }
int main(int n, char** a) { return runFlat(n, a, "outm1/text.bin", TX, [](int f) { return prepH(f, SC, END); }, pixel); }
