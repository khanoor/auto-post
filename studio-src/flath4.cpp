// h4 "Aakhri Bus": the night's last bus, one passenger, and a conductor who says "don't look back". The bus stopped running 20 years ago.
#include "horror.hpp"
#include "timelineh4.hpp"
#include "reelh4.hpp"
using namespace tl;
static const V3 BUSR = hx(0xa8393f), SEAT = hx(0x2f5a6e), WALLB = hx(0x6f7a84);
static void road(V3& c, V2 p, double t, float v) {
    nightSky(c, p, t, {0.32f, 0.46f}, 0.07f, hx(0x0a0e24), hx(0x37486e)); hills(c, p, -0.06f, hx(0x18203c));
    for (int k = -1; k < 4; k++) { float x = -0.7f + 0.5f * k + 0.5f * (1 - (float)std::fmod(t * v * 0.35 + 1e-6, 1.0)); bareTree(c, p, {x, -0.22f}, 0.6f + 0.1f * h2(k + (int)(-t * v * 0.35) + 50, 2), t + k, hx(0x101630)); }
    fill(c, p.y + 0.2f, hx(0x202a44)); ink(c, p.y + 0.27f, hx(0x3a3d50), 0.004f); float d = std::fmod(p.x + (float)t * v * 0.9f + 50.f, 0.3f) - 0.15f; fill(c, rbox({d, p.y}, {0, -0.43f}, {0.085f, 0.008f}, 0.003f), hx(0xd8d2b0), 0.85f); fill(c, p.y + 0.56f, hx(0x1a2238));
}
static void bus(V3& c0, V2 p, V2 o, double t, float v, float ghost) {  // faces right
    V3 c = c0; V2 q = p - o; q.y -= 0.004f * (float)std::sin(t * 17) * v;
    if (std::fabs(q.x) < 0.9f) { V2 b[4] = {{0.4f, 0.03f}, {0.4f, 0.07f}, {0.95f, 0.13f}, {0.95f, -0.14f}}; float d = sdPoly(b, 4, q); c = mix(c, hx(0xfff0b0), cov(d) * 0.4f * sstep(0.95f, 0.4f, q.x)); }
    ink(c, rbox(q, {0, 0.17f}, {0.41f, 0.17f}, 0.035f), BUSR, 0.004f); fill(c, std::max(rbox(q, {0, 0.17f}, {0.41f, 0.17f}, 0.035f), std::fabs(q.y - 0.115f) - 0.016f), hx(0xe9d9b0));
    for (int k = 0; k < 6; k++) { V2 w{-0.33f + 0.115f * k, 0.225f}; float d = rbox(q, w, {0.045f, 0.055f}, 0.008f); ink(c, d, mix(hx(0x2a3040), hx(0xffd98a), k == 5 ? 0.6f : flick(t + k)), 0.003f); if (k == 2) { fill(c, std::max(d, len(q - w + V2{0, 0.012f}) - 0.024f), hx(0x2a2028)); fill(c, std::max(d, rbox(q, w + V2{0, -0.05f}, {0.034f, 0.022f}, 0.015f)), hx(0x2a2028)); } }
    ink(c, rbox(q, {0.355f, 0.19f}, {0.035f, 0.095f}, 0.008f), hx(0x9ab8c8), 0.003f); ink(c, rbox(q, {0.0f, 0.315f}, {0.13f, 0.024f}, 0.005f), hx(0x15162a), 0.003f); text(c, p, rl::T_BUS, o + V2{0, 0.315f}, 0.95f, LAMP);
    ink(c, len(q - V2{0.4f, 0.05f}) - 0.02f, hx(0xfff3c0), 0.003f); glow(c, p, o + V2{0.4f, 0.05f}, 0.14f, LAMP, 0.7f);
    for (int k = -1; k <= 1; k += 2) { V2 w{k * 0.25f, 0.0f}; ink(c, len(q - w) - 0.062f, hx(0x1c1e2a), 0.004f); ink(c, len(q - w) - 0.03f, hx(0x9aa0ae), 0.002f); V2 r = rot(q - w, (float)t * v * 9); fill(c, std::max(std::min(std::fabs(r.x), std::fabs(r.y)) - 0.004f, len(r) - 0.028f), INK); }
    c0 = mix(c, c0, ghost);
}
static void seat(V3& c, V2 p, V2 o, float s) { ink(c, rbox(p, o + V2{0, 0.1f} * s, V2{0.1f, 0.13f} * s, 0.035f * s), SEAT, 0.0035f); ink(c, rbox(p, o + V2{0, 0.2f} * s, V2{0.075f, 0.03f} * s, 0.02f * s), BONE * 0.8f, 0.003f); ink(c, rbox(p, o + V2{0, -0.05f} * s, V2{0.105f, 0.04f} * s, 0.02f * s), SEAT * 0.75f, 0.003f); }
// inside the bus: front = 1 looks at the windscreen, 0 looks at the back row
static void cabin(V3& c, V2 p, double t, bool front, float eyesA) {
    c = WALLB * 0.75f; V2 h{0.23f, 0.24f}, o{0, 0.12f}; V2 q = p - o; float ax = std::fabs(q.x) / h.x, ay = std::fabs(q.y) / h.y;
    if (ax > ay) { c = WALLB; float dep = 1 / std::max(ax, 1.f), yy = q.y / ax / h.y; if (yy > -0.15f && yy < 0.6f) { float w = std::fmod(dep * 5 + 10.f, 1.f); if (w > 0.12f) { c = mix(hx(0x0c1226), hx(0x2c3c60), sstep(0.6f, -0.2f, yy)); float s = noise(V2{dep * 26 + (float)t * (front ? 5 : -5), yy * 3}); c = mix(c, hx(0x070a18), sstep(0.55f, 0.6f, s)); } } }
    else if (q.y > 0) { c = WALLB * 1.1f; if (std::fabs(q.x / ay) < 0.05f && std::fmod(1 / ay * 5 + 10.f, 1.f) > 0.4f) c = hx(0xfff0c0) * flick(t); }
    else { c = hx(0x4a4048); if (std::fabs(q.x / ay) > 0.085f && std::fabs(q.x / ay) < 0.09f) c = hx(0xc8a850); }
    fill(c, std::fabs(std::max(std::fabs(q.x) - h.x, std::fabs(q.y) - h.y)) - 0.002f, INK);
    if (std::max(ax, ay) < 1) {
        c = WALLB * 0.65f; float d = rbox(q, {0, 0.07f}, {0.2f, 0.12f}, 0.02f);
        if (front) {
            V3 k = vgrad(q, hx(0x0b1028), hx(0x33456c), 0.2f, 0); float ry = 0.05f - q.y; if (ry > 0) { k = hx(0x2a2d3c); if (std::fabs(q.x) > ry * 1.6f + 0.01f) k = hx(0x141b2c); if (std::fabs(q.x) < ry * 0.07f && std::fmod(0.05f / (ry + 0.004f) + (float)t * 5, 1.f) < 0.5f) k = hx(0xe0d8b0); } k = k + hx(0x6a6040) * (0.5f * (1 - sstep(0.f, 0.15f, len(q - V2{0, 0.0f}))));
            c = mix(c, k, cov(d)); ink(c, rbox(q, {0, -0.09f}, {0.22f, 0.035f}, 0.01f), hx(0x3a3440), 0.003f);
            V2 w{0.09f, -0.03f}, r = rot(q - w, 0.8f * (float)std::sin(t * 1.3)); fill(c, std::fabs(len(r) - 0.055f) - 0.0065f, hx(0x15151f)); fill(c, std::max(std::fabs(r.y) - 0.005f, len(r) - 0.055f), hx(0x15151f)); fill(c, std::max(std::max(std::fabs(r.x) - 0.005f, r.y), len(r) - 0.055f), hx(0x15151f)); fill(c, len(r) - 0.013f, BLOODR);
            ink(c, rbox(q, {0.09f, -0.17f}, {0.055f, 0.07f}, 0.02f), SEAT * 0.8f, 0.003f);
        } else { ink(c, d, hx(0x101a34), 0.003f); if (d < 0) stars(c, q, {(float)t * 0.02f, 0}, 0.6f); for (int k = -1; k <= 1; k++) seat(c, p, o + V2{k * 0.14f, -0.17f}, 0.62f); }
    }
    for (int r = 0; r < 3; r++) { float s = 0.72f + 0.36f * r; for (int k = -1; k <= 1; k += 2) if (!(front && r == 0 && k == 1)) seat(c, p, V2{k * (0.2f + 0.115f * r), -0.12f - 0.1f * r}, s); }
    if (eyesA > 0) { eyes(c, p, {-0.14f, 0.05f}, 0.75f, t, GHOST, eyesA); eyes(c, p, {0.15f, 0.06f}, 0.7f, t + 1, GHOST, eyesA); }
}
static void draw(V3& c, V2 p, const St& s) {
    double t = s.t; float dim = 1; { double k = std::fmod(t * 1.7, 2.3); if (k < 0.08 || (k > 0.2 && k < 0.26)) dim = 0.55f; }
    switch (s.sc) {
    case 0:
        if (t < rl::INS) { road(c, p, t, 1); bus(c, p, {-0.75f + 0.75f * E(0, 2.4, t), -0.32f}, t, 1, 0); fog(c, p, t, -0.36f, 0.5f); }
        else { cabin(c, p, t, false, 0); Face f; f.look = {(float)std::sin(t * 1.5) * 0.8f, 0.1f}; figure(c, p, {0, -0.56f}, 1.15f, t, AARAV, {0.05f, 0.1f}, {-0.05f, 0.1f}, f); ink(c, rbox(p, {0, -0.62f}, {0.24f, 0.15f}, 0.04f), SEAT, 0.004f); light(c, p, {0, 0.1f}, 0.9f, hx(0x3a4060), V3{1, 1, 0.92f} * dim); }
        break;
    case 1: { cabin(c, p, t, false, 0); Face a; a.look = {-0.8f, 0.7f}; Face k; k.look = {0.7f, -0.6f}; k.open = talk(t, V[1] + 1.8, V[1] + D[1]); figure(c, p, {-0.24f, -0.5f}, 1.12f, t, KHAKI, {0.15f, 0.3f}, {-0.08f, 0.2f}, k); figure(c, p, {0.2f, -0.56f}, 1.12f, t, AARAV, {0.05f, 0.1f}, {-0.1f, 0.2f}, a);
        V2 tk{-0.05f, -0.155f}; ink(c, rbox(rot(p - tk, 0.2f), {0, 0}, {0.034f, 0.02f}, 0.003f), PAPER, 0.003f); for (int j = 0; j < 2; j++) fill(c, rbox(rot(p - tk, 0.2f), {0, 0.006f - 0.012f * j}, {0.024f, 0.002f}, 0.001f), BLOODR);
        ink(c, rbox(p, {0.22f, -0.62f}, {0.24f, 0.15f}, 0.04f), SEAT, 0.004f); light(c, p, {0, 0.05f}, 0.85f, hx(0x3a4060), V3{1, 1, 0.92f} * dim); bubble(c, p, {0.08f, 0.31f}, {-0.14f, 0.13f}, rl::T_NO, SP(rl::WARN, 0.6, t)); break; }
    case 2: { road(c, p, t, 1); bus(c, p, {0, -0.32f}, t, 1, 0); float fl = (float)((t > SC[2] + 0.4 && t < SC[2] + 0.5) || (t > SC[2] + 0.62 && t < SC[2] + 0.7)); c = c + V3{0.25f, 0.27f, 0.34f} * fl; fog(c, p, t, -0.36f, 0.55f); break; }
    case 3: { float e = S(rl::LAUGH - 0.4, rl::LAUGH, t); cabin(c, p, t, false, 0); light(c, p, {0, -0.35f}, 0.75f, mix(hx(0x3a4060), hx(0x14162c), e), V3{0.95f, 0.95f, 0.9f} * dim); if (e > 0) { eyes(c, p, {-0.14f, 0.05f}, 0.8f, t, GHOST, e); } for (int k = 0; k < 3; k++) { float u = (float)(t - rl::LAUGH - 0.8) - 0.15f * k; if (k == 0) text(c, p, rl::T_HA, {0.08f, 0.24f + 0.06f * std::max(0.f, u)}, SP(rl::LAUGH + 0.8, 0.5, t), GHOST); }
        Face f; f.look = {t > rl::LAUGH ? -0.9f : 0.2f, 0}; f.open = t > rl::LAUGH + 0.9; float sh = t > rl::LAUGH ? 0.003f * (float)std::sin(t * 50) : 0; figure(c, p, {sh, -0.56f}, 1.15f, t, AARAV, {0.05f, 0.1f}, {-0.05f, 0.1f}, f); ink(c, rbox(p, {0, -0.62f}, {0.24f, 0.15f}, 0.04f), SEAT * 0.8f, 0.004f); break; }
    case 4: { bool tn = t > rl::TURN; cabin(c, p, t, false, 0); Look L = AARAV; L.back = tn; Face f; f.look = {-1, 0}; f.sad = true; figure(c, p, {0, -0.58f}, 1.15f, t, L, {0.05f, 0.1f}, {-0.05f, 0.1f}, f); ink(c, rbox(p, {0, -0.64f}, {0.24f, 0.15f}, 0.04f), SEAT, 0.004f); float on = E(rl::EMPTY - 0.2, rl::EMPTY + 0.2, t); light(c, p, {0, 0.1f}, 0.8f, mix(hx(0x181a34), hx(0x4a5070), on), V3{1, 1, 0.92f} * (dim * (0.6f + 0.4f * on))); break; }
    case 5: { cabin(c, p, t, true, 0); Look L = AARAV; L.back = true; figure(c, p, {-0.02f, -0.56f}, 1.1f, t, L, t > rl::NODRV ? V2{0.12f, 0.36f} : V2{0.06f, 0.1f}, t > rl::NODRV ? V2{-0.12f, 0.36f} : V2{-0.06f, 0.1f}, Face{}); V2 h{-0.33f, -0.03f}; ink(c, std::max(len(V2{p.x - h.x, (p.y - h.y) * 1.25f}) - 0.055f, h.y - p.y), hx(0x8a7448), 0.003f); ink(c, rbox(p, h, {0.062f, 0.008f}, 0.006f), hx(0x23263a), 0.003f); fill(c, len(p - h - V2{0, 0.022f}) - 0.008f, GOLD); light(c, p, {0.04f, 0.1f}, 0.75f, hx(0x2c3050), V3{1, 1, 0.94f} * dim); break; }
    case 6: { road(c, p, SC[6], 0); float gone = E(rl::TWENTY + 0.3, rl::TWENTY + 1.8, t); bus(c, p, {0.24f, -0.24f}, t, 0, 0.15f + 0.85f * gone); if (gone > 0 && gone < 1) for (int i = 0; i < 20; i++) glow(c, p, {-0.15f + 0.75f * (float)rnd(i, 1), -0.25f + 0.4f * (float)rnd(i, 2) + 0.2f * gone}, 0.04f, GHOST, 1.2f * (1 - gone));
        float u = E(SC[6], SC[6] + 1.4, t); Face f; f.look = {t > rl::OLD ? 0.9f : -0.8f, 0.4f}; f.open = t < rl::OLD || t > rl::TWENTY + 0.8; figure(c, p, {0.12f - 0.34f * u, -0.51f}, 0.98f, t, AARAV, {0.09f, 0.13f}, {-0.09f, 0.13f}, f, u < 0.98f ? 1.4f : 0.f); Look W = UNCLE; W.top = hx(0x6a5a48); W.bot = hx(0x4a4450); W.hs = CAP; Face g; g.look = {-0.9f, -0.3f}; g.open = talk(t, rl::OLD, V[6] + D[6]); V2 b{0.24f, -0.51f}, hd{0.12f, 0.27f}; figure(c, p, b, 1.0f, t, W, hd, {-0.12f, 0.36f}, g);
        light(c, p, {0.1f, -0.15f}, 0.8f, hx(0x5a6498)); lantern(c, p, b + hd, 1.1f, t); tag(c, p, rl::T_20, {0, 0.36f}, SP(rl::TWENTY + 0.7, 0.6, t), BONE, BLOODR); fog(c, p, t, -0.38f, 0.5f); break; }
    case 7: {
        c = vgrad(p, hx(0x101430), hx(0x33406a), 0.8f, -0.6f); for (int k = 0; k < 10; k++) glow(c, p, {-0.5f + (float)rnd(k, 1), -0.3f + (float)rnd(k, 2)}, 0.13f, LAMP, 0.16f);
        V2 o{0, 0.1f + 0.008f * (float)std::sin(t * 2)}; V2 q = rot(p - o, -0.08f + 0.004f * (float)std::sin(t * 23)); ink(c, sdSeg(p, {0.32f, -1.2f}, {0.12f, -0.34f}) - 0.1f, AARAV.top, 0.004f); ink(c, rbox(p, {0.09f, -0.24f}, {0.12f, 0.1f}, 0.07f), SKIN, 0.004f);
        float d = rbox(q, {0, 0}, {0.34f, 0.2f}, 0.01f); d = std::max({d, 0.03f - len(q - V2{-0.34f, 0}), 0.03f - len(q - V2{0.34f, 0})}); ink(c, d, mix(PAPER, hx(0xc8a870), sstep(0.4f, 0.7f, fbm(q * 7.f, 3))), 0.004f); fill(c, std::fabs(rbox(q, {0, 0}, {0.29f, 0.165f}, 0.006f)) - 0.002f, BLOODR);
        V2 q2 = q; text(c, q2, rl::T_TK1, {0, 0.105f}, 1.1f, BLOODR); text(c, q2, rl::T_TK2, {0, 0.02f}, 1, INK); text(c, q2, rl::T_TK3, {0, -0.085f}, 1.1f * SP(SC[7] + 0.9, 0.6, t), INK);
        ink(c, sdSeg(p, {0.03f, -0.2f}, {0.0f, -0.09f}) - 0.032f, SKIN, 0.003f); light(c, p, o, 0.75f * flick(t), hx(0x5a5a80)); eyes(c, p, {-0.25f, 0.5f}, 1.2f, t, GHOST, S(rl::ASK + 1.2, rl::ASK + 1.5, t)); break; }
    }
}
static V3 pixel(const St& s, float x, float y) { float z = 1; V2 o{0, 0}; if (s.sc == 5) { z = 1 + 0.12f * s.u; o = {0.08f, 0.1f}; } bool in = s.sc == 3 || s.sc == 4 || s.sc == 5 || s.sc == 1; return pixelH(s, x, y, draw, rl::TITLE, rl::CAPS, z, o, in ? 0.12f : 0); }
int main(int n, char** a) { return runFlat(n, a, "outh4/text.bin", rl::TX, [](int f) { return prepH(f, SC, END); }, pixel); }
