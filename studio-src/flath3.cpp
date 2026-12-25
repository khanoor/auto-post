// h3 "Peepal Ke Neeche Wali Dadi": an old lady under the peepal asks everyone the time; her watch stopped fifty years ago.
#include "horror.hpp"
#include "timelineh3.hpp"
#include "reelh3.hpp"
using namespace tl;
static void peepal(V3& c, V2 p, double t) {
    nightSky(c, p, t, {-0.36f, 0.5f}, 0.075f, hx(0x130c2c), hx(0x5a4a80)); hills(c, p, -0.12f, hx(0x231c44)); ground(c, p, -0.3f, hx(0x2e2c50));
    float sw = 0.006f * (float)std::sin(t * 0.8), tr = std::fabs(p.x - 0.12f - 0.02f * std::sin(p.y * 9)) - 0.085f - 0.05f * sstep(-0.1f, -0.36f, p.y) - 0.05f * sstep(0.12f, 0.4f, p.y); ink(c, std::max({tr, p.y - 0.5f, -p.y - 0.36f}), hx(0x4a3648), 0.004f);
    for (int k = 0; k < 5; k++) fill(c, std::max({std::fabs(p.x - 0.06f - 0.03f * k - 0.012f * std::sin(p.y * 14 + k)) - 0.0018f, p.y - 0.4f, -p.y - 0.33f}), hx(0x2a1d2e), 0.8f);
    for (int k = 0; k < 9; k++) { float x = -0.3f + 0.1f * k, l = 0.12f + 0.14f * h2(k, 5); if (k == 4) continue; fill(c, sdSeg(p, {x, 0.3f}, {x + sw * 3 + 0.01f * std::sin(k * 3.f), 0.26f - l}) - 0.003f, hx(0x3a2a3c)); }
    static const float B[7][3] = {{-0.3f, 0.4f, 0.15f}, {-0.1f, 0.52f, 0.2f}, {0.14f, 0.58f, 0.22f}, {0.38f, 0.48f, 0.19f}, {0.54f, 0.36f, 0.14f}, {0.04f, 0.38f, 0.14f}, {0.28f, 0.34f, 0.14f}};
    float d = 9, d2 = 9; for (auto& b : B) { float r = b[2] + 0.012f * std::sin(std::atan2(p.y - b[1], p.x - b[0]) * 11 + b[0] * 20); d = std::min(d, len(p - V2{b[0] + sw, b[1]}) - r); d2 = std::min(d2, len(p - V2{b[0] + sw - 0.02f, b[1] + 0.035f}) - r * 0.72f); }
    ink(c, d, hx(0x1f3a3c), 0.004f); fill(c, d2, hx(0x2c5250), 0.7f);
    if (d < 0) { V2 g{std::floor(p.x / 0.07f), std::floor(p.y / 0.07f)}; V2 o{(g.x + 0.3f + 0.4f * h2((int)g.x, (int)g.y)) * 0.07f, (g.y + 0.5f) * 0.07f}; V2 q = p - o; fill(c, std::max(sdDrop(V2{q.x, -q.y}, {0, 0}, 0.009f), d), hx(0x4a8070), 0.6f); }
    ink(c, rbox(p, {0.12f, -0.36f}, {0.32f, 0.05f}, 0.012f), hx(0x6a6484), 0.004f); for (int k = -3; k <= 3; k++) fill(c, std::max(std::fabs(p.x - 0.12f - 0.09f * k) - 0.0015f, std::fabs(p.y + 0.36f) - 0.05f), INK, 0.5f);
}
static void gran(V3& c, V2 p, double t, V2 b, float s, Face f, V2 rh, V2 lh, float gh) {
    figure(c, p, b, s, t, DADI, rh, lh, f); if (gh > 0) glow(c, p, b + V2{0, 0.35f} * s, 0.4f * s, GHOST, 0.3f * gh);
}
static void watch(V3& c, V2 p, V2 o, float r, double t, double run, bool lit) {
    for (int k = 0; k < 9; k++) { V2 e = o + V2{0.02f * k * r * 6 * (1 - 0.05f * k), r * 1.28f + 0.022f * r * 5 * std::sin(k * 0.6f) * 1.6f}; ink(c, (std::fabs(len(p - e) - 0.045f * r * 1.6f) - 0.018f * r), GOLD, 0.002f); }
    ink(c, rbox(p, o + V2{0, r * 1.1f}, {0.1f * r, 0.12f * r}, 0.03f * r), GOLD, 0.003f); if (lit) glow(c, p, o, r * 2.4f, GHOST, 0.4f * flick(t));
    double sec = run > 0 ? std::floor(run * 2) / 2 + 0.5 * SP(std::floor(run * 2) / 2, 0.35, run) : 0; dial(c, p, o, r, 0.33f + (float)sec * 0.02f, 0.62f + (float)sec * 0.04f, GOLD, lit ? hx(0xe6fff2) : hx(0xe9d9b0), true);
}
static void draw(V3& c, V2 p, const St& s) {
    double t = s.t; const V2 G{0.12f, -0.38f};
    switch (s.sc) {
    case 0: { peepal(c, p, t); Face f; f.look = {-0.4f, 0}; float a = E(rl::GRAN, rl::GRAN + 1.5, t); V3 k = c; gran(k, p, t, G, 0.72f, f, {0.04f, 0.24f}, {-0.04f, 0.24f}, a); c = mix(c, k, a); bats(c, p, t, 0.5); fog(c, p, t, -0.3f, 0.6f, hx(0xa89ad0)); break; }
    case 1: { peepal(c, p, t); Face f; f.look = {0, 0.1f}; f.open = talk(t, rl::ASKT, rl::ASKT + 1.2); gran(c, p, t, {0.12f, -0.4f}, 0.9f, f, {0.12f, 0.36f}, {-0.05f, 0.23f}, 0.8f); light(c, p, {0.1f, -0.1f}, 0.6f, hx(0x6a64a0), V3{1, 1.03f, 1.02f}); bubble(c, p, {-0.2f, 0.27f}, {0.03f, 0.1f}, rl::T_Q, SP(rl::ASKT, 0.6, t)); fog(c, p, t, -0.32f, 0.55f, hx(0xa89ad0)); break; }
    case 2: { peepal(c, p, t); Face g; g.look = {-0.9f, 0}; gran(c, p, t, G, 0.72f, g, {0.04f, 0.24f}, {-0.04f, 0.24f}, 0.8f); const Look* L[3] = {&UNCLE, &CHHOTU, &KHAKI}; for (int k = 0; k < 3; k++) { float u = (float)(t - SC[2]) * 0.42f; Face f; f.open = true; f.look = {-0.8f, 0}; figure(c, p, {0.16f - u + 0.24f * k, -0.49f - 0.015f * k}, 0.86f, t * 1.7 + k, *L[k], {0.12f, L[k]->adult ? 0.55f : 0.36f}, {-0.12f, L[k]->adult ? 0.55f : 0.36f}, f, 1.4f); } fog(c, p, t, -0.34f, 0.5f, hx(0xa89ad0)); break; }
    case 3: { peepal(c, p, t); Face g; g.look = {-0.8f, -0.2f}; gran(c, p, t, {0.22f, -0.38f}, 0.84f, g, {0.04f, 0.24f}, {-0.04f, 0.24f}, 0.8f); float u = E(SC[3], SC[3] + 1.4, t); Face f; f.look = {0.9f, 0.4f}; f.open = talk(t, rl::TELL + 0.9, V[3] + D[3]); figure(c, p, {-0.55f + 0.29f * u, -0.48f}, 1.02f, t, RAJU, {0.08f, 0.13f}, {-0.07f, 0.11f}, f, u < 0.98f ? 1.f : 0.f); light(c, p, {0, -0.1f}, 0.66f, hx(0x6a64a0)); bubble(c, p, {-0.2f, 0.2f}, {-0.24f, -0.01f}, rl::T_12, SP(rl::TELL + 0.8, 0.6, t)); fog(c, p, t, -0.34f, 0.5f, hx(0xa89ad0)); break; }
    case 4: case 5: {
        c = vgrad(p, hx(0x1c1438), hx(0x4a3c70), 0.8f, -0.6f); for (int k = 0; k < 12; k++) glow(c, p, {-0.5f + 1.0f * (float)rnd(k, 1), -0.4f + 1.0f * (float)rnd(k, 2)}, 0.12f, hx(0x8a7ad0), 0.18f);
        double run = std::max(0.0, t - rl::RUNS); V2 o{0, 0.1f + 0.01f * (float)std::sin(t * 1.5)};
        ink(c, std::min(sdSeg(p, {0.3f, -1.2f}, {0.04f, -0.3f}) - 0.1f, 9.f), hx(0xe9e6ee), 0.004f); ink(c, rbox(p, {0.02f, -0.24f}, {0.13f, 0.09f}, 0.07f), SKIN, 0.004f); watch(c, p, o, 0.27f, t, run, t > rl::RUNS);
        for (int k = 0; k < 4; k++) ink(c, sdSeg(p, {-0.09f + 0.07f * k, -0.22f}, {-0.09f + 0.065f * k, -0.145f + 0.012f * (k == 1 || k == 2)}) - 0.026f, SKIN, 0.003f);
        tag(c, p, rl::T_50, {0, 0.52f}, SP(rl::STOP + 0.4, 0.6, t) * (1 - E(SC[5], SC[5] + 0.3, t)), BONE, INK);
        for (int k = 0; k < 3; k++) { float u = SP(rl::TIKS + 0.5 * k, 0.5, t); text(c, p, rl::T_TIK, {-0.3f + 0.3f * k, 0.52f + 0.03f * (k == 1)}, u, GHOST); }
        break; }
    case 6: { peepal(c, p, t); float v = E(rl::MINE + 0.3, SC[7] - 0.1, t); Face g; g.happy = t < rl::MINE || t > rl::MINE + 1.2; g.open = talk(t, rl::MINE, rl::MINE + 1.2); V3 k = c; gran(k, p, t, {0.12f, -0.38f + 0.05f * v}, 0.92f, g, {0.1f, 0.34f}, {-0.05f, 0.24f}, 1); watch(k, p, {0.24f, -0.06f + 0.0f}, 0.045f, t, t, true); c = mix(c, k, 1 - 0.55f * v); light(c, p, {0.1f, -0.1f}, 0.62f, hx(0x6a64a0), V3{1, 1.05f, 1.03f});
        for (int i = 0; i < 26; i++) { float u = (float)std::fmod(rnd(i, 1) + t * 0.35, 1.0); glow(c, p, {0.12f + 0.24f * ((float)rnd(i, 2) - 0.5f), -0.35f + 0.75f * u}, 0.028f, GHOST, 1.2f * v * (1 - u)); } bubble(c, p, {-0.18f, 0.25f}, {0.03f, 0.1f}, rl::T_MY, SP(rl::MINE, 0.6, t)); fog(c, p, t, -0.32f, 0.55f, hx(0xa89ad0)); break; }
    case 7: {
        bool gone = t > rl::BLINK + 0.22; peepal(c, p, t); if (!gone) { Face g; g.happy = true; V3 k = c; gran(k, p, t, G, 0.84f, g, {0.04f, 0.24f}, {-0.04f, 0.24f}, 1); c = mix(c, k, 0.6f); } else watch(c, p, {0.12f, -0.25f}, 0.062f, t, t, true);
        Face f; f.look = {0.9f, 0.1f}; f.open = gone; f.blink = std::fabs(t - rl::BLINK - 0.2) < 0.3 ? 1.f : 0.001f; figure(c, p, {-0.26f, -0.48f}, 1.02f, t, RAJU, gone ? V2{0.11f, 0.33f} : V2{0.07f, 0.11f}, gone ? V2{-0.11f, 0.33f} : V2{-0.07f, 0.11f}, f); light(c, p, {0, -0.15f}, 0.62f, hx(0x6a64a0));
        float lid = E(rl::BLINK - 0.05, rl::BLINK + 0.18, t) * (1 - E(rl::BLINK + 0.28, rl::BLINK + 0.55, t)); if (lid > 0) { float e = 1.15f * (1 - lid) - 0.25f * p.x * p.x; fill(c, e - std::fabs(p.y), V3{0, 0, 0}); } fog(c, p, t, -0.34f, 0.5f, hx(0xa89ad0)); break; }
    case 8: peepal(c, p, t); watch(c, p, {0.12f, -0.2f}, 0.11f, t, t, true); light(c, p, {0.12f, -0.15f}, 0.6f, hx(0x5a5490), V3{1, 1.06f, 1.03f}); eyes(c, p, {-0.1f, 0.42f}, 1.0f, t, GHOST, S(rl::CMT + 0.4, rl::CMT + 0.8, t)); eyes(c, p, {0.33f, 0.5f}, 0.8f, t + 1, GHOST, S(rl::CMT + 0.8, rl::CMT + 1.2, t)); fog(c, p, t, -0.32f, 0.6f, hx(0xa89ad0)); break;
    }
}
static V3 pixel(const St& s, float x, float y) {
    float z = 1; V2 o{0, 0}; if (s.sc == 1) { z = 1.1f; o = {0.05f, -0.05f}; } if (s.sc == 8) { z = 1 + 0.2f * s.u; o = {0.1f, 0}; }
    return pixelH(s, x, y, draw, rl::TITLE, rl::CAPS, z, o);
}
int main(int n, char** a) { return runFlat(n, a, "outh3/text.bin", rl::TX, [](int f) { return prepH(f, SC, END); }, pixel); }
