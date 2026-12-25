// h1 "Aakhri Ghar Ka Darwaza": a door that opens by itself at midnight, and a hundred-year-old picture of Meera inside.
#include "horror.hpp"
#include "timelineh1.hpp"
#include "reelh1.hpp"
using namespace tl;
static void yard(V3& c, V2 p, double t, float door, float win, float hs = 0.88f) {
    nightSky(c, p, t, {0.33f, 0.4f}, 0.085f);
    hills(c, p, -0.12f, hx(0x1b2148)); bareTree(c, p, {-0.46f, -0.32f}, 0.95f, t); bareTree(c, p, {0.52f, -0.34f}, 0.7f, t + 2);
    ground(c, p, -0.3f, hx(0x262f52)); house(c, p, {0, -0.3f}, hs, t, door, win);
    float w = 0.07f + 0.25f * std::max(0.f, -0.31f - p.y); fill(c, std::max(std::fabs(p.x + 0.03f * std::sin(p.y * 9)) - w, p.y + 0.31f), hx(0x4a4f74), 0.8f);
    for (int k = -4; k <= 4; k++) if (std::abs(k) > 1) { float x = k * 0.135f; V2 v[5] = {{x - 0.018f, -0.5f}, {x + 0.018f, -0.5f}, {x + 0.018f, -0.35f}, {x, -0.325f}, {x - 0.018f, -0.35f}}; ink(c, sdPoly(v, 5, rot(p - V2{x, -0.5f}, 0.06f * std::sin(k * 9.f)) + V2{x, -0.5f}), hx(0x3b3250), 0.003f); }
    if (std::fabs(p.x) > 0.23f) fill(c, std::fabs(p.y + 0.41f) - 0.008f, hx(0x3b3250));
}
static void portrait(V3& c, V2 p, V2 o, float s, double t, bool plate, float alive, float dim = 1) {
    V2 h = V2{0.13f, 0.17f} * s;
    ink(c, rbox(p, o, h + V2{0.025f, 0.025f} * s, 0.008f), hx(0x9a7230), 0.004f); ink(c, rbox(p, o, h + V2{0.008f, 0.008f} * s, 0.004f), hx(0x5a3f1c), 0.002f);
    float d = rbox(p, o, h, 0.002f);
    if (d < 0.004f) {
        V3 in = mix(hx(0xb59a6a), hx(0x6a5230), sstep(0.02f, 0.2f * s, len(p - o)));
        Face f; f.look = {alive * 0.9f * (float)std::sin(t * 1.4), 0}; f.happy = false;
        figure(in, p, o + V2{0, -0.36f} * s, 1.25f * s, t * 0.01, MEERA, {0.07f, 0.1f}, {-0.07f, 0.1f}, f);
        float g = in.x * 0.35f + in.y * 0.5f + in.z * 0.15f; in = V3{g * 1.08f + 0.05f, g * 0.88f + 0.03f, g * 0.6f} * dim;
        c = mix(c, in, cov(d));
    }
    if (plate) { ink(c, rbox(p, o + V2{0, -0.245f * s}, {tw(rl::T_100) * 0.5f + 0.02f, 0.026f}, 0.004f), GOLD, 0.003f); text(c, p, rl::T_100, o + V2{0, -0.245f * s}, 1, INK); }
}
static void inside(V3& c, V2 p) {
    room(c, p, hx(0x4a4468), hx(0x5a4238)); web(c, p, {-0.56f, 0.72f}, {1, -1}, 0.3f); web(c, p, {0.56f, 0.72f}, {-1, -1}, 0.24f);
    ink(c, rbox(p, {0.44f, -0.28f}, {0.09f, 0.012f}, 0.003f), WOOD, 0.003f); for (int k = -1; k <= 1; k += 2) ink(c, rbox(p, {0.44f + k * 0.075f, -0.37f}, {0.01f, 0.09f}, 0.003f), WOOD, 0.003f); ink(c, rbox(p, {0.515f, -0.16f}, {0.01f, 0.13f}, 0.003f), WOOD, 0.003f);
}
static void draw(V3& c, V2 p, const St& s) {
    double t = s.t;
    switch (s.sc) {
    case 0: yard(c, p, t, E(rl::OPEN, rl::OPEN + 1.3, t), 0.12f); bats(c, p, t, 0.6); fog(c, p, t, -0.3f, 0.55f); break;
    case 1: {
        nightSky(c, p, t, {0.33f, 0.4f}, 0.07f); hills(c, p, -0.1f, hx(0x1b2148)); house(c, p, {0.02f, -0.09f}, 0.42f, t, 0, 0.5f); ground(c, p, -0.26f, hx(0x2a3358)); fog(c, p, t, -0.16f, 0.6f);
        Face a; a.look = {0.6f, 0}; a.open = talk(t, V[1], V[1] + D[1]); Face b; b.sad = true; b.look = {-0.4f, 0.2f};
        figure(c, p, {-0.25f, -0.46f}, 1.0f, t, UNCLE, {0.13f, 0.42f + 0.012f * (float)std::sin(t * 9)}, {-0.09f, 0.2f}, a);
        figure(c, p, {0.25f, -0.46f}, 0.94f, t, DADI, {0.03f, 0.27f}, {-0.02f, 0.27f}, b);
        light(c, p, {0, -0.15f}, 0.75f, hx(0x6a70a8)); bubble(c, p, {-0.12f, 0.3f}, {-0.2f, 0.12f}, rl::T_NO, SP(rl::WARN, 0.6, t)); break; }
    case 2: {
        yard(c, p, t, 0, 0.1f); float u = E(SC[2], SC[3] + 0.3, t), sz = 1.15f - 0.45f * u; V2 b{-0.01f, -0.52f + 0.16f * u}; Look L = MEERA; L.back = true;
        V2 hd{0.12f, 0.2f}; figure(c, p, b, sz, t, L, hd, {-0.07f, 0.11f}, Face{}, 1);
        V2 lp = b + hd * sz; light(c, p, lp + V2{0, -0.08f} * sz, 0.62f, hx(0x7078b8)); lantern(c, p, lp, sz, t); fog(c, p, t, -0.34f, 0.5f); break; }
    case 3:
        if (t < rl::OPEN2) {
            nightSky(c, p, t, {0.4f, 0.55f}, 0.06f); ink(c, rbox(p, {0, -0.5f}, {0.36f, 0.98f}, 0.01f), hx(0x3f3a5c), 0.004f); for (int k = 0; k < 14; k++) fill(c, std::max(std::fabs(p.y - 0.42f + 0.09f * k) - 0.0015f, std::fabs(p.x) - 0.36f), INK, 0.4f);
            V2 r[3] = {{-0.42f, 0.48f}, {0.42f, 0.48f}, {0, 0.72f}}; ink(c, sdPoly(r, 3, p), hx(0x23203c), 0.004f);
            float m = 0.96f + 0.04f * E(SC[3], rl::BELL, t); glow(c, p, {0, 0.12f}, 0.5f, LAMP, 0.3f); dial(c, p, {0, 0.12f}, 0.27f, 0.9967f + (m - 0.96f) * 0.08f, m, hx(0x8a6a34), hx(0xf3e6bf));
        } else { yard(c, p, t, E(rl::OPEN2 + 0.6, rl::OPEN2 + 2.4, t), 0.1f); Look L = MEERA; L.back = true; V2 b{0.12f, -0.4f}; figure(c, p, b, 0.42f, t, L, {0.12f, 0.2f}, {-0.07f, 0.11f}, Face{}); light(c, p, b + V2{0.05f, 0.05f}, 0.45f, hx(0x7a82c0)); lantern(c, p, b + V2{0.12f, 0.2f} * 0.42f, 0.42f, t); fog(c, p, t, -0.32f, 0.4f); }
        break;
    case 4: {
        inside(c, p); portrait(c, p, {0.16f, 0.22f}, 0.9f, t, false, 0, 0.1f); Face f; f.look = {(float)std::sin(t * 1.6), 0.5f}; f.sad = false;
        V2 b{-0.24f, -0.46f}, hd{0.12f, 0.24f}; figure(c, p, b, 1.12f, t, MEERA, hd, {-0.07f, 0.11f}, f);
        V2 lp = b + hd * 1.12f; float r = 0.42f + 0.22f * E(rl::PIC, rl::PIC + 1.2, t); light(c, p, lp, r * flick(t), hx(0x1f2040), V3{1.25f, 1.08f, 0.85f}); lantern(c, p, lp, 1.1f, t); eyes(c, p, {0.42f, 0.0f}, 0.9f, t, GHOST, t < rl::PIC ? 0.8f : 0); break; }
    case 5: {
        inside(c, p); float up = E(V[5] + 0.3, V[5] + 1.7, t); portrait(c, p, {0.08f, 0.24f}, 1.25f, t, false, t > rl::ME ? 1.f : 0.f, 0.1f + 0.9f * E(rl::ME - 0.1, rl::ME + 0.9, t)); Face f; f.look = {0.9f, 0.9f}; f.open = t > rl::ME + 0.7;
        V2 b{-0.3f, -0.47f}, hd{0.1f + 0.03f * up, 0.16f + 0.2f * up}; figure(c, p, b, 1.1f, t, MEERA, hd, {-0.07f, 0.11f}, f);
        V2 lp = b + hd * 1.1f; light(c, p, lp + V2{0.12f, 0.12f} * up, (0.34f + 0.4f * up) * flick(t), hx(0x1a1b38), V3{1.28f, 1.1f, 0.86f}); lantern(c, p, lp, 1.1f, t); break; }
    case 6:
        if (t < rl::SHUT) { inside(c, p); portrait(c, p, {0, 0.12f}, 1.5f, t, true, 1); light(c, p, {-0.1f, 0}, 0.62f * flick(t), hx(0x1a1b38), V3{1.28f, 1.1f, 0.86f}); }
        else {
            inside(c, p); float o = 1 - E(rl::SLAMT - 0.22, rl::SLAMT, t), dd = rbox(p, {0.05f, -0.05f}, {0.17f, 0.36f}, 0.004f); ink(c, dd - 0.02f, WOODD, 0.004f);
            V3 out = vgrad(p, hx(0x1b2458), hx(0x6a7ab8), 0.4f, -0.4f); fill(c, dd, out); float w = 0.34f * (1 - 0.8f * o), l = std::max(dd, p.x - (-0.12f + w)); ink(c, l, WOOD, 0.003f); for (int k = 1; k < 4; k++) fill(c, std::max(l, std::fabs(p.x + 0.12f - w * k / 4) - 0.002f), WOODD);
            fill(c, len(p - V2{-0.12f + w * 0.88f, -0.07f}) - 0.012f, GOLD);
            Look L = MEERA; L.back = true; V2 b{-0.22f, -0.52f}; figure(c, p, b, 1.05f, t, L, {0.12f, 0.2f}, {-0.09f, 0.14f}, Face{}); V2 lp = b + V2{0.12f, 0.2f} * 1.05f;
            float dk = 1 - E(rl::SLAMT, rl::SLAMT + 0.5, t); light(c, p, lp + V2{0.1f, 0.05f}, 0.46f + 0.3f * dk, mix(hx(0x3a3d68), hx(0x50558a), dk)); lantern(c, p, lp, 1.05f, t); eyes(c, p, {0.42f, 0.25f}, 1.0f, t, GHOST, S(rl::SLAMT + 0.6, rl::SLAMT + 0.9, t));
        }
        break;
    case 7: {
        yard(c, p, t, E(SC[7] + 2.6, SC[7] + 3.9, t), 0.75f); V2 w{0.015f, 0.215f}; Look L = MEERA; V3 k = c; figure(k, p, w + V2{-0.01f, -0.16f}, 0.42f, t, L, {0.09f, 0.33f + 0.02f * (float)std::sin(t * 7)}, {-0.07f, 0.1f}, Face{});
        c = mix(c, k * V3{0.35f, 0.3f, 0.4f}, cov(rbox(p, V2{-0.018f, 0.228f}, {0.045f, 0.056f}, 0.002f))); bats(c, p, t, SC[7] + 0.3); fog(c, p, t, -0.3f, 0.6f); break; }
    }
}
static V3 pixel(const St& s, float x, float y) {
    float z = 1; V2 o{0, 0}; if (s.sc == 3 && s.t > rl::OPEN2) { z = 1.75f; o = {0.03f, -0.26f}; } if (s.sc == 6 && s.t < rl::SHUT) z = 1.0f + 0.12f * s.u;
    return pixelH(s, x, y, draw, rl::TITLE, rl::CAPS, z, o, s.sc == 6 ? (float)((s.t > rl::SLAMT) * std::max(0.0, 1 - (s.t - rl::SLAMT) * 2.5)) : s.sc == 5 ? (float)((s.t > rl::ME + 1) * std::max(0.0, 1 - (s.t - rl::ME - 1) * 3)) * 0.6f : 0);
}
int main(int n, char** a) { return runFlat(n, a, "outh1/text.bin", rl::TX, [](int f) { return prepH(f, SC, END); }, pixel); }
