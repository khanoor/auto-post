// h5 "Aaine Wala Kamra": Riya uncovers the old mirror. She turns away - her reflection does not.
#include "horror.hpp"
#include "timelineh5.hpp"
#include "reelh5.hpp"
using namespace tl;
static void haveli(V3& c, V2 p, double t) {
    nightSky(c, p, t, {-0.34f, 0.5f}, 0.075f, hx(0x140a26), hx(0x5a3a66)); hills(c, p, -0.1f, hx(0x22163a)); ground(c, p, -0.3f, hx(0x2c2140));
    V3 w = hx(0x6a4a62), w2 = hx(0x57395a); for (int k = -1; k <= 1; k += 2) { ink(c, rbox(p, {k * 0.4f, 0.05f}, {0.08f, 0.36f}, 0.004f), w2, 0.004f); ink(c, std::max(len(V2{p.x - k * 0.4f, (p.y - 0.41f) * 0.8f}) - 0.085f, 0.41f - p.y), w, 0.004f); fill(c, sdSeg(p, {k * 0.4f, 0.5f}, {k * 0.4f, 0.57f}) - 0.004f, GOLD); }
    ink(c, rbox(p, {0, 0.02f}, {0.34f, 0.33f}, 0.004f), w, 0.004f); ink(c, rbox(p, {0, 0.36f}, {0.36f, 0.02f}, 0.004f), w2, 0.004f); ink(c, rbox(p, {0, 0.06f}, {0.36f, 0.014f}, 0.004f), w2, 0.004f); ink(c, std::max(len(V2{p.x, (p.y - 0.38f) * 0.85f}) - 0.14f, 0.38f - p.y), w2, 0.004f); fill(c, sdSeg(p, {0, 0.54f}, {0, 0.62f}) - 0.005f, GOLD);
    for (int r = 0; r < 2; r++) for (int k = -2; k <= 2; k++) { V2 o{k * 0.13f, r ? 0.2f : -0.13f}; if (!r && !k) continue; V2 q = p - o; float d = std::min(rbox(q, {0, -0.02f}, {0.04f, 0.07f}, 0.002f), len(V2{q.x, (q.y - 0.045f) * 0.8f}) - 0.04f); bool lit = r && k == 1; ink(c, d - 0.008f, w2, 0.003f); fill(c, d, lit ? hx(0xa8f0d8) * flick(t) : hx(0x170f24)); if (lit) glow(c, p, o, 0.2f, GHOST, 0.4f); }
    float d = std::min(rbox(p, {0, -0.19f}, {0.065f, 0.12f}, 0.002f), len(p - V2{0, -0.07f}) - 0.065f); ink(c, d - 0.014f, w2, 0.004f); fill(c, d, WOOD * 0.7f); fill(c, std::max(d, std::fabs(p.x) - 0.002f), INK); bareTree(c, p, {0.5f, -0.36f}, 0.8f, t, hx(0x150e24));
}
static void chamber(V3& c, V2 p) { room(c, p, hx(0x54405e), hx(0x5a4038)); web(c, p, {-0.56f, 0.72f}, {1, -1}, 0.28f); web(c, p, {0.56f, 0.72f}, {-1, -1}, 0.3f); float d = len(V2{p.x, (p.y + 0.5f) * 3.f}) - 0.42f; if (p.y < -0.42f) { fill(c, d * 0.5f, hx(0x7a2f3c)); fill(c, (std::fabs(d + 0.04f) - 0.01f) * 0.5f, GOLD, 0.8f); } }
// m = centre of the glass; the reflection is a figure standing at rb (feet) with size rs, clipped to the glass
struct Ref { V2 b; float s; V2 rh, lh; Face f; float eye = 0, dark = 0; bool on = true; };
static void mirror(V3& c, V2 p, V2 m, float s, double t, const Ref& r) {
    V2 q = (p - m) * (1 / s); auto oval = [&](float g) { return std::min(rbox(q, {0, -0.05f}, {0.17f + g, 0.25f + g}, 0.02f), len(V2{q.x, (q.y - 0.18f) * 1.15f}) - 0.17f - g) * s; };
    for (int k = -1; k <= 1; k += 2) ink(c, sdSeg(q, {k * 0.15f, -0.3f}, {k * 0.21f, -0.44f}) * s - 0.016f * s, hx(0x7a5a24), 0.003f);
    ink(c, (len(q - V2{0, 0.375f}) - 0.035f) * s, GOLD, 0.003f); fill(c, (len(q - V2{0, 0.375f}) - 0.015f) * s, BLOODR); ink(c, oval(0.032f), hx(0x9a7230), 0.004f); fill(c, std::fabs(oval(0.019f)) - 0.003f * s, GOLD); float a = std::atan2(q.y, q.x); fill(c, std::max(std::fabs(oval(0.019f)) - 0.008f * s, std::fabs(std::fmod(a * 5.1f + 40.f, 1.f) - 0.5f) * 0.05f - 0.006f), GOLD);
    float d = oval(0); if (d > 0.004f) { return; }
    V3 g = vgrad(q, hx(0x9ab0c8), hx(0x4a5878), 0.35f, -0.3f); g = mix(g, hx(0x141a30), r.dark); fill(g, std::fabs(q.y + 0.2f) - 0.002f, INK, 0.3f);
    if (r.on) figure(g, p, r.b, r.s, t, RIYA, r.rh, r.lh, r.f);
    if (r.eye > 0) eyes(g, p, r.b + V2{0, 0.325f} * r.s, 1.17f * r.s, t, GHOST, r.eye);
    g = g * V3{0.86f, 0.95f, 1.0f}; float gl = std::fabs(std::fmod(q.x + q.y * 0.5f + 5.f, 0.3f) - 0.15f); g = mix(g, WHT, 0.1f * (1 - sstep(0.02f, 0.03f, gl))); c = mix(c, g, cov(d)); fill(c, std::fabs(d) - 0.0025f, INK);
}
static void cloth(V3& c, V2 p, V2 m, float s, double t, float off) {  // dust sheet; off 0 = covering, 1 = slid to the floor
    if (off >= 1) { ink(c, std::max(len(V2{p.x - m.x - 0.3f * s, (p.y - m.y + 0.45f * s) * 2.2f}) - 0.11f * s, m.y - 0.47f * s - p.y), hx(0xb8aec0), 0.004f); return; }
    V2 q = (p - m) * (1 / s); q.x -= 0.32f * off * off; q.y += 0.62f * off; float top = 0.4f - 0.3f * off, w = 0.215f + 0.03f * std::sin(q.y * 9 + (float)t) * (0.3f + off) + 0.05f * sstep(0.2f, -0.4f, q.y); float bot = -0.4f + 0.02f * std::sin(q.x * 45);
    float d = std::max({std::fabs(q.x) - w, q.y - top + q.x * q.x * 3.2f, bot - q.y}); ink(c, d * s * 0.8f, hx(0xcfc6d4), 0.004f); for (int k = -2; k <= 2; k++) fill(c, std::max(std::fabs(q.x - 0.075f * k - 0.012f * std::sin(q.y * 8 + k)) - 0.003f, d + 0.02f) * s, hx(0x8a8098), 0.7f);
}
static void draw(V3& c, V2 p, const St& s) {
    double t = s.t; const V2 M{0.13f, 0.02f}; const float MS = 1.05f; const V2 DN{0.07f, 0.11f}, DL{-0.07f, 0.11f}, HI{0.12f, 0.35f};
    V2 wv = V2{0.12f + 0.028f * (float)std::sin(t * 9), 0.36f}; Look RB = RIYA; RB.back = true; Ref r{{0.12f, -0.36f}, 0.86f, DN, DL, Face{}};
    switch (s.sc) {
    case 0: if (t < rl::MIR) { haveli(c, p, t); bats(c, p, t, 0.3); fog(c, p, t, -0.3f, 0.6f, hx(0xb090b8)); } else { chamber(c, p); mirror(c, p, {0, M.y}, MS, t, r); cloth(c, p, {0, M.y}, MS, t, 0); light(c, p, {0, 0}, 0.62f, hx(0x2a2448), V3{0.85f, 0.92f, 1.1f}); } break;
    case 1: { room(c, p, hx(0x6a4a58), hx(0x5a4238)); ink(c, rbox(p, {0.0f, -0.36f}, {0.07f, 0.09f}, 0.004f), WOOD, 0.003f); Look N = DADI; N.top = hx(0xc8d8c0); N.trim = hx(0x9a4a5a); Face a; a.look = {0.8f, -0.4f}; a.open = talk(t, V[1], V[1] + D[1]); Face b; b.look = {-0.7f, 0.7f}; figure(c, p, {-0.24f, -0.46f}, 1.08f, t, N, {0.12f, 0.42f + 0.012f * (float)std::sin(t * 9)}, {-0.06f, 0.24f}, a); figure(c, p, {0.24f, -0.46f}, 1.08f, t, RIYA, {0.04f, 0.14f}, {-0.04f, 0.14f}, b);
        light(c, p, {0, -0.2f}, 0.72f * flick(t), hx(0x38305c), V3{1.2f, 1.05f, 0.85f}); diya(c, p, {0, -0.25f}, 1.2f, t); bubble(c, p, {-0.05f, 0.36f}, {-0.2f, 0.17f}, rl::T_NO, SP(rl::WARN, 0.6, t)); break; }
    case 2: { chamber(c, p); r.on = false; mirror(c, p, M, MS, t, r); cloth(c, p, M, MS, t, 0); float u = E(SC[2], SC[3], t); V2 b{-0.62f + 0.36f * u, -0.5f}, hd{0.11f, 0.22f}; Face f; f.look = {0.9f, 0.4f}; figure(c, p, b, 1.05f, t, RIYA, hd, DL, f, 1); V2 lp = b + hd * 1.05f; light(c, p, lp, 0.6f * flick(t), hx(0x2c2650), V3{1.22f, 1.06f, 0.86f}); diya(c, p, lp + V2{0, 0.035f}, 1, t); break; }
    case 3: { chamber(c, p); float o = E(rl::PULL, rl::PULL + 0.9, t); r.f.look = {-0.3f, 0.2f}; mirror(c, p, M, MS, t, r); cloth(c, p, M, MS, t, o); float h = 1 - E(rl::PULL + 0.6, rl::PULL + 1.1, t); figure(c, p, {-0.24f, -0.52f}, 1.05f, t, RB, DN * (1 - h) + V2{0.18f, 0.3f - 0.12f * o} * h, DL, Face{}); light(c, p, {0.02f, 0}, 0.68f, hx(0x342c5a), V3{1.05f, 1.02f, 1.02f}); if (o > 0) glow(c, p, M, 0.6f, hx(0x8fc0e0), 0.18f * o); break; }
    case 4: { chamber(c, p); bool w = t > rl::WAVE, w2 = t > rl::WAVE + 0.25; r.rh = w2 ? wv : DN; r.f.look = {-0.3f, 0.2f}; r.f.happy = t > rl::WAVE2; mirror(c, p, M, MS, t, r); cloth(c, p, M, MS, t, 1); figure(c, p, {-0.24f, -0.52f}, 1.05f, t, RB, w ? wv : DN, DL, Face{}); light(c, p, {0.02f, 0}, 0.7f, hx(0x342c5a), V3{1.05f, 1.02f, 1.02f}); break; }
    case 5: { chamber(c, p); bool tn = t > rl::TURN; float u = E(rl::TURN, SC[6], t), st = E(rl::STAY, rl::NOTT + 0.4, t); r.f.look = {-0.8f, -0.1f}; r.f.blink = 0.001f; r.dark = 0.45f * st; r.eye = 0; mirror(c, p, M, MS, t, r); cloth(c, p, M, MS, t, 1); Face f; f.happy = true; figure(c, p, {-0.24f - 0.08f * u, -0.52f - 0.02f * u}, 1.05f + 0.08f * u, t, tn ? RIYA : RB, DN, DL, f, tn ? 1.f : 0.f); light(c, p, V2{0.02f + 0.1f * st, 0}, 0.7f - 0.12f * st, hx(0x342c5a), V3{1.02f, 1.02f, 1.04f}); break; }
    case 6: { chamber(c, p); float g = E(rl::GRIN, rl::GRIN + 0.8, t); r.s = 0.86f + 0.42f * s.u; r.b = {0.13f, -0.36f - 0.17f * s.u}; r.f.look = {-0.6f * (1 - s.u), 0}; r.f.blink = 0.001f; r.f.happy = false; r.dark = 0.5f + 0.25f * g; r.rh = DN * (1 - g) + V2{0.115f, 0.3f} * g; r.lh = DL * (1 - g) + V2{-0.115f, 0.3f} * g; r.eye = g; r.f.mw = 0.03f; mirror(c, p, M, MS, t, r); cloth(c, p, M, MS, t, 1); light(c, p, M, 0.55f, hx(0x201a40), V3{0.95f, 1.03f, 1.06f}); break; }
    case 7: { chamber(c, p); r.on = false; r.dark = 0.8f; mirror(c, p, {0, M.y}, MS, t, r);
        float h = E(SC[7] + 0.3, SC[7] + 0.9, t); for (int k = -1; k <= 1; k += 2) { V2 o{k * 0.085f, 0.03f}; fill(c, len(V2{(p.x - o.x), (p.y - o.y)}) - 0.022f, GHOST, 0.4f * h); for (int j = -2; j <= 2; j++) fill(c, sdSeg(p, o, o + rot(V2{0, 0.055f}, -0.32f * j)) - 0.007f, GHOST, 0.4f * h); }
        eyes(c, p, {0, 0.17f}, 1.5f, t, GHOST, S(rl::CMT + 0.4, rl::CMT + 0.6, t)); cloth(c, p, {0, M.y}, MS, t, 1); light(c, p, {0, M.y}, 0.6f, hx(0x2a2450), V3{0.9f, 1.0f, 1.08f}); break; }
    }
    (void)HI;
}
static V3 pixel(const St& s, float x, float y) { float z = 1; V2 o{0, 0}; if (s.sc == 6) { z = 1.15f + 0.45f * s.u; o = {0.16f, 0.06f}; } if (s.sc == 5) { z = 1 + 0.12f * s.u; o = {0.1f, 0}; } return pixelH(s, x, y, draw, rl::TITLE, rl::CAPS, z, o, s.sc == 5 ? (float)((s.t > rl::NOTT + 0.4) * std::max(0.0, 1 - (s.t - rl::NOTT - 0.4) * 3)) * 0.5f : 0); }
int main(int n, char** a) { return runFlat(n, a, "outh5/text.bin", rl::TX, [](int f) { return prepH(f, SC, END); }, pixel); }
