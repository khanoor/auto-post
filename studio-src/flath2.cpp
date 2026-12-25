// h2 "Kuen Ki Awaaz": the old well calls children by name. Chhotu answers - and the next night the well has his voice.
#include "horror.hpp"
#include "timelineh2.hpp"
#include "reelh2.hpp"
using namespace tl;
static void well(V3& c, V2 p, V2 o, float s, double t, float g) {
    V2 q = (p - o) * (1 / s); if (std::fabs(q.x) > 0.42f || q.y < -0.05f || q.y > 0.75f) return;
    for (int k = -1; k <= 1; k += 2) ink(c, rbox(q, {k * 0.23f, 0.34f}, {0.018f, 0.24f}, 0.004f) * s, WOODD, 0.003f);
    ink(c, rbox(q, {0, 0.5f}, {0.25f, 0.014f}, 0.01f) * s, WOOD, 0.003f); ink(c, (len(V2{q.x, (q.y - 0.5f)}) - 0.036f) * s, WOODD, 0.003f);
    V2 r[4] = {{-0.34f, 0.56f}, {0.34f, 0.56f}, {0.17f, 0.7f}, {-0.17f, 0.7f}}; ink(c, sdPoly(r, 4, q) * s, hx(0x3a2a3c), 0.004f);
    float e = (len(V2{q.x, (q.y - 0.21f) * 3.2f}) - 0.25f) * 0.6f; ink(c, e * s, STONE, 0.004f);
    float in = (len(V2{q.x, (q.y - 0.21f) * 3.2f}) - 0.205f) * 0.6f; ink(c, in * s, hx(0x04060f), 0.003f); fill(c, in * s, GHOST, 0.45f * g * sstep(0.27f, 0.15f, q.y));
    fill(c, (std::fabs(q.x) - 0.0035f) * s + (q.y > 0.47f || q.y < 0.2f), hx(0xb09a6a));
    float w = std::max({std::fabs(q.x) - 0.25f, q.y - 0.21f + 0.078f * std::sqrt(std::max(0.f, 1 - q.x * q.x * 16)), -q.y - 0.02f * std::sqrt(std::max(0.f, 1 - q.x * q.x * 16))});
    ink(c, w * s, STONE * 0.85f, 0.004f);
    float row = std::floor(q.y / 0.045f), bx = std::fmod(q.x + 1 + (((int)row & 1) ? 0.04f : 0.f), 0.08f) - 0.04f, by = q.y - (row + 0.5f) * 0.045f;
    if (w < -0.004f) { fill(c, (0.0205f - std::fabs(by)) * s, INK, 0.6f); fill(c, (std::fabs(std::fabs(bx) - 0.04f) - 0.0018f) * s, INK, 0.6f); fill(c, (fbm(q * 9.f, 2) < 0.42f ? -1.f : 1.f), hx(0x3f6a4a), 0.4f); }
    if (g > 0) glow(c, p, o + V2{0, 0.26f} * s, 0.4f * s, GHOST, 0.4f * g);
}
static void scene(V3& c, V2 p, double t, float g, V2 mo = {-0.32f, 0.42f}) {
    nightSky(c, p, t, mo, 0.08f, hx(0x081226), hx(0x2f5a6c)); hills(c, p, -0.1f, hx(0x142a3a)); bareTree(c, p, {0.48f, -0.3f}, 0.95f, t, hx(0x0c1826)); ground(c, p, -0.24f, hx(0x22404a));
    for (int i = -7; i <= 7; i++) { float x = i * 0.08f + 0.02f * std::sin(i * 7.f), y = -0.42f - 0.05f * h2(i, 3); for (int k = -1; k <= 1; k++) fill(c, sdSeg(p, {x, y}, {x + k * 0.014f + 0.004f * (float)std::sin(t * 2 + i), y + 0.045f}) - 0.0025f, hx(0x3f7060)); }
    (void)g;
}
static void rings(V3& c, V2 p, V2 o, double t, float a) { if (a <= 0 || p.y < o.y) return; for (int k = 0; k < 4; k++) { float u = (float)std::fmod(t * 0.55 + k * 0.25, 1.0); fill(c, std::fabs(len(V2{p.x - o.x, (p.y - o.y) * 1.2f}) - 0.1f - 0.34f * u) - 0.003f, GHOST, a * (1 - u) * 0.7f); } }
static void rise(V3& c, V2 p, int id, V2 o, double t0, double t, float s = 1) { float u = (float)(t - t0) / 2.6f; if (u <= 0 || u >= 1) return; text(c, p, id, o + V2{0.03f * (float)std::sin(t * 3 + id), 0.42f * u}, s * (0.7f + 0.4f * u), GHOST, std::min(1.f, u * 5) * (1 - u * u)); }
static void bed(V3& c, V2 p, double t, Face f, float open, float gl) {
    room(c, p, hx(0x3c4a70), hx(0x4a3a44)); V2 w{-0.3f, 0.3f}; float d = rbox(p, w, {0.13f, 0.17f}, 0.004f); ink(c, d - 0.014f, WOOD, 0.003f);
    V3 k = hx(0x14244a); ink(k, len(p - w - V2{0.03f, 0.06f}) - 0.04f, hx(0xf3ecc8), 0.002f); fill(k, p.y - 0.2f - 0.02f * std::sin(p.x * 30), hx(0x0e1830)); c = mix(c, k, cov(d)); fill(c, std::max(d, std::min(std::fabs(p.x - w.x), std::fabs(p.y - w.y)) - 0.005f), WOOD);
    ink(c, rbox(p, {0.1f, -0.1f}, {0.3f, 0.2f}, 0.03f), WOODD, 0.004f); ink(c, rbox(p, {0.1f, -0.08f}, {0.17f, 0.085f}, 0.05f), BONE, 0.003f);
    figure(c, p, {0.1f, -0.52f}, 1.32f, t * 0.4, CHHOTU, {0.05f, 0.1f}, {-0.05f, 0.1f}, f);
    float bl = rbox(p, {0.1f, -0.34f}, {0.3f, 0.15f + 0.004f * (float)std::sin(t * 1.6)}, 0.04f); ink(c, bl, hx(0x9a4a5a), 0.004f); for (int i = 0; i < 5; i++) for (int j = 0; j < 2; j++) fill(c, std::max(bl, len(p - V2{-0.12f + 0.11f * i, -0.27f - 0.11f * j}) - 0.018f), hx(0xe0b04a), 0.8f);
    ink(c, rbox(p, {0.1f, -0.22f}, {0.3f, 0.024f}, 0.02f), BONE, 0.003f);
    light(c, p, {-0.1f, 0.05f}, 0.8f, hx(0x4a5490), V3{0.85f, 0.92f, 1.1f});
    if (gl > 0) eyes(c, p, {0.1f, -0.088f}, 1.55f, t, GHOST, gl);
    (void)open;
}
static void draw(V3& c, V2 p, const St& s) {
    double t = s.t; V2 wo{0, -0.4f};
    switch (s.sc) {
    case 0: { float g = E(rl::VOICE, rl::VOICE + 1.5, t); scene(c, p, t, g); well(c, p, wo, 1, t, g); rings(c, p, {0, -0.16f}, t, g); bats(c, p, t, 0.4); fog(c, p, t, -0.3f, 0.6f); break; }
    case 1: scene(c, p, t, 1); well(c, p, wo, 1, t, 1); rings(c, p, {0, -0.16f}, t, 0.7f); rise(c, p, rl::N1, {-0.2f, 0.02f}, SC[1] - 0.3, t); rise(c, p, rl::N2, {0.2f, 0.06f}, SC[1] + 0.5, t); rise(c, p, rl::N3, {-0.04f, 0.1f}, SC[1] + 1.2, t); fog(c, p, t, -0.3f, 0.6f); break;
    case 2: {
        room(c, p, hx(0x5a4a68), hx(0x5a4238)); ink(c, rbox(p, {0.0f, -0.36f}, {0.07f, 0.09f}, 0.004f), WOOD, 0.003f); Face a; a.look = {0.8f, -0.4f}; a.open = talk(t, V[2], V[2] + D[2]); Face b; b.look = {-0.7f, 0.7f};
        figure(c, p, {-0.24f, -0.46f}, 1.08f, t, DADI, {0.12f, 0.42f + 0.012f * (float)std::sin(t * 9)}, {-0.06f, 0.24f}, a); figure(c, p, {0.24f, -0.46f}, 1.08f, t, CHHOTU, {0.06f, 0.1f}, {-0.06f, 0.1f}, b);
        light(c, p, {0, -0.2f}, 0.72f * flick(t), hx(0x34345c), V3{1.2f, 1.05f, 0.85f}); diya(c, p, {0, -0.25f}, 1.2f, t); bubble(c, p, {-0.05f, 0.34f}, {-0.2f, 0.17f}, rl::T_NO, SP(rl::WARN, 0.6, t)); break; }
    case 3: { Face f; bool aw = t > rl::CALLT + 0.3; f.blink = aw ? 0.001f : 1; f.look = {-0.9f, 0.6f}; f.open = aw; bed(c, p, t, f, 0, 0); rise(c, p, rl::N4, {-0.25f, 0.1f}, rl::CALLT, t, 1.1f); rings(c, p, {-0.3f, 0.2f}, t, 0.5f * S(rl::CALLT, rl::CALLT + 0.5, t)); break; }
    case 4: {
        scene(c, p, t, 1); well(c, p, {0.14f, -0.4f}, 1, t, 0.5f + 0.5f * E(rl::SAID, rl::YES, t)); float u = E(SC[4], SC[4] + 2, t); Face f; f.look = {0.9f, -0.3f}; f.open = talk(t, rl::YES, rl::YES + 1.2);
        V2 b{-0.55f + 0.27f * u, -0.47f}; figure(c, p, b, 1.0f, t, CHHOTU, t > rl::YES - 0.1 ? V2{0.1f, 0.3f} : V2{0.09f, 0.12f}, {-0.07f, 0.11f}, f, u < 0.98f ? 1.f : 0.f); light(c, p, {0.0f, -0.1f}, 0.7f, hx(0x7a90b0), V3{1, 1.08f, 1.05f});
        bubble(c, p, {-0.1f, 0.3f}, {-0.23f, 0.0f}, rl::T_YES, SP(rl::YES, 0.5, t)); fog(c, p, t, -0.33f, 0.55f); break; }
    case 5: {
        bool hm = t > rl::HOME; scene(c, p, t, 0); if (!hm) { well(c, p, {0.14f, -0.4f}, 1, t, 0); Face f; f.look = {0.8f, -0.4f}; figure(c, p, {-0.28f, -0.47f}, 1.0f, t, CHHOTU, {0.06f, 0.1f}, {-0.06f, 0.1f}, f); }
        else { house(c, p, {0.3f, -0.28f}, 0.6f, t, 0, 0.8f, hx(0x5a5078)); float u = (float)((t - rl::HOME) / (SC[6] - rl::HOME)); Face f; f.happy = true; V2 b{-0.4f + 0.42f * u, -0.47f}; figure(c, p, b, 1.0f, t, CHHOTU, {0.07f, 0.12f}, {-0.07f, 0.12f}, f, 1); eyes(c, p, b + V2{0, 0.325f}, 1.2f, t, GHOST, S(SC[6] - 0.75, SC[6] - 0.5, t)); }
        fog(c, p, t, -0.32f, 0.5f); break; }
    case 6: { float g = E(PH[6][1], PH[6][2], t); scene(c, p, t, g, {0.3f, 0.45f}); well(c, p, wo, 1.05f, t, g); rings(c, p, {0, -0.16f}, t, g); rise(c, p, rl::N5, {0, 0.02f}, rl::HIS + 0.2, t, 1.0f); float h = E(rl::HIS + 1.3, rl::HIS + 2.0, t);
        if (h > 0) { V2 w{0, -0.18f}; if (p.y > w.y - 0.03f) eyes(c, p, {0, -0.215f + 0.06f * h}, 1.3f, t, GHOST, h); } fog(c, p, t, -0.3f, 0.65f); break; }
    case 7: { Face f; float o = E(rl::ASK, rl::ASK + 0.3, t), g = E(rl::ASK + 0.9, rl::ASK + 1.3, t); f.blink = std::max(0.001f, 1 - o); f.happy = false; bed(c, p, t, f, o, g); break; }
    }
}
static V3 pixel(const St& s, float x, float y) {
    float z = 1; V2 o{0, 0}; if (s.sc == 7) { z = 1.15f + 0.5f * s.u; o = {0.12f, -0.02f}; } if (s.sc == 6) { z = 1 + 0.15f * s.u; o = {0, -0.1f}; }
    return pixelH(s, x, y, draw, rl::TITLE, rl::CAPS, z, o, s.sc == 6 ? (float)((s.t > rl::HIS + 1.6) * std::max(0.0, 1 - (s.t - rl::HIS - 1.6) * 3)) * 0.6f : 0);
}
int main(int n, char** a) { return runFlat(n, a, "outh2/text.bin", rl::TX, [](int f) { return prepH(f, SC, END); }, pixel); }
