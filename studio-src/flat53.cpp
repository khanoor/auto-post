// s53 "Girgit rang kaise badalta hai?" - story reel. Rangu the chameleon keeps changing colour in hide and seek. His secret: tiny crystals in the skin that
// bounce light; close together they look green, further apart yellow or red. And the colour shows his mood, so being happy gives him away.
#include "story2.hpp"
#include "timeline53.hpp"
#include "reel53.hpp"
using namespace tl;
static St prep(int f) { return prepStory(f, SC, END); }
static const V3 CG = hx(0x5fc24a), CY = hx(0xffc928), CR = hx(0xf0564a), CB = hx(0x4a9af0);
static void perch(V3& c, V2 p, double t, V2 a, V2 b, float w) { branch(c, p, a, b, w); for (int i = 0; i < 8; i++) { V2 o = a + (b - a) * (0.05f + 0.13f * i); float sw = 0.06f * (float)std::sin(t * 1.3 + i); leafS(c, p, o + V2{0, i % 2 ? w : -w}, (i % 2 ? 1.2f : -1.1f) + sw, 0.075f, i % 3 ? hx(0x3f9a46) : hx(0x57b04e)); } }
static V3 cyc(double t) { V3 k[4] = {CG, CY, CR, CB}; double u = t * 0.8; int i = (int)u; float f = (float)(u - i); return mix(k[i % 4], k[(i + 1) % 4], sstep(0.5f, 1.f, f)); }
static void crystals(V3& c, V2 p, V2 o, V2 h, float gap, double t, V3 tint, float lit) {  // rows of tiny crystals in a skin panel
    float d = rbox(p, o, h, 0.03f); if (d > 0.02f) return; V3 k = mix(vgrad(p - o, hx(0xf6e3c6), hx(0xe2bf97), h.y, -h.y), tint, 0.25f); V2 q = p - o; int r0 = (int)std::lround(q.y / (gap * 0.87f));
    for (int r = r0 - 1; r <= r0 + 1; r++) { float off = (r & 1) ? gap * 0.5f : 0; int i0 = (int)std::lround((q.x - off) / gap); for (int i = i0 - 1; i <= i0 + 1; i++) { V2 m{i * gap + off, r * gap * 0.87f}; m = m + V2{0.0025f * (float)std::sin(t * 3 + i * 2 + r), 0.0025f * (float)std::cos(t * 2.6 + r * 3 + i)}; V2 g = q - m; float e = std::max(std::fabs(g.x) * 0.866f + std::fabs(g.y) * 0.5f, std::fabs(g.y)) - 0.0235f; ink(k, e, mix(hx(0xcfeefc), tint, 0.45f * lit), 0.003f); fill(k, std::max(e + 0.004f, std::fabs(g.x + g.y * 0.6f + 0.008f) - 0.0035f), WHT, 0.8f); } }
    ink(c, d, k, 0.0045f);
}
static void beamR(V3& c, V2 p, V2 a, V2 b, float w, V3 col, float u, double t) { if (u <= 0) return; V2 e = a + (b - a) * std::min(u, 1.f); float d = sdSeg(p, a, e) - w; fill(c, d - 0.01f, col, 0.3f); fill(c, d, col); V2 n = b - a; float L = len(n); float x = dot(p - a, n * (1 / L)); fill(c, std::max(d + w * 0.45f, std::fabs(std::fmod(x - (float)t * 0.25f + 9.f, 0.07f) - 0.035f) - 0.014f), WHT, 0.6f); if (u >= 1) arrow(c, p, b - n * (0.02f / L), b + n * (0.05f / L), w * 1.1f, col); }
static void bush(V3& c, V2 p, V2 o, float s, double t, int n) { for (int i = 0; i < n; i++) { float a = 0.25f + 2.65f * i / (n - 1); leafS(c, p, o + V2{(float)(rnd(i, 3) - 0.5) * 0.24f * s, 0}, a + 0.04f * (float)std::sin(t * 1.4 + i), (0.2f + 0.08f * (float)rnd(i, 5)) * s, i % 3 == 0 ? CG : i % 3 == 1 ? hx(0x4bab45) : hx(0x3a9440)); } }
static void paint(V3& c, V2 p, V2 o, float s, float a) { if (a <= 0.02f) return; V2 q = (p - o) * (1 / (s * a)); float z = s * a; fill(c, (std::fabs(len(q - V2{0, 0.06f}) - 0.075f) - 0.004f) * z, INK); ink(c, trap(q, -0.09f, 0.062f, 0.06f, 0.078f) * z, GREY, 0.0035f); ink(c, ell(q, {0, 0.066f}, {0.088f, 0.02f}) * z, CR, 0.003f); ink(c, std::min(rbox(q, {-0.05f, 0.03f}, {0.016f, 0.04f}, 0.014f), rbox(q, {-0.01f, 0.045f}, {0.014f, 0.022f}, 0.013f)) * z, CR, 0.0f); V2 b = rot(q - V2{0.05f, 0.1f}, 0.45f); ink(c, rbox(b, {0, 0.1f}, {0.009f, 0.075f}, 0.008f) * z, WOOD, 0.003f); ink(c, rbox(b, {0, 0.015f}, {0.02f, 0.025f}, 0.005f) * z, CY, 0.003f); }
static void drawScene(V3& c, V2 p, const St& s) {
    double t = s.t; const float HP = (float)PI;
    switch (s.sc) {
    case 0: {
        jungle(c, p, t); V3 col = mix(mix(CG, CY, E(rl::YELL, rl::YELL + 0.35, t)), CR, E(rl::REDT, rl::REDT + 0.35, t)); col = mix(hx(0x9a8a5a), col, E(rl::GREEN + 0.4, rl::GREEN + 0.9, t));
        { Face m; m.happy = true; bandar(c, p, {0.36f, -0.44f}, 0.9f, t, m, {0.036f, 0.355f}, {-0.036f, 0.355f}); }
        float run = E(0.3, 1.8, t); Face k; k.look = {-0.9f, 0}; k.open = run < 1; chinki(c, p, {0.1f - 0.52f * run, -0.47f + 0.02f * std::fabs((float)std::sin(t * 14)) * (run < 1)}, 0.9f, t, k, {0.06f, 0.06f}, {-0.06f, 0.06f}, -1); ink(c, std::min({len(p - V2{-0.52f, -0.46f}) - 0.09f, len(p - V2{-0.42f, -0.5f}) - 0.07f, len(p - V2{-0.34f, -0.52f}) - 0.06f}), hx(0x4fa84a), 0.004f);
        perch(c, p, t, {-0.62f, -0.02f}, {0.3f, 0.02f}, 0.028f); float pu = 1 + 0.05f * (float)(std::exp(-sq((float)(t - rl::YELL - 0.3)) * 20) + std::exp(-sq((float)(t - rl::REDT - 0.3)) * 20)); Face f; f.look = {0.8f, -0.5f}; f.happy = t > rl::REDT + 0.5; rangu(c, p, {-0.13f, 0.045f}, 1.25f * pu, t, col, f); tag(c, p, rl::T_COUNT, {0.41f, 0.06f}, SP(0.5, 0.5, t) * (1 - E(rl::GREEN, rl::GREEN + 0.2, t)) * 1.1f, CREAM, INK);
        break; }
    case 1: {  // friends complain
        jungle(c, p, t); perch(c, p, t, {-0.62f, 0.06f}, {0.62f, 0.1f}, 0.028f); Face f; f.look = {-0.2f, -0.9f}; f.happy = s.lt < 1.1f; rangu(c, p, {-0.02f, 0.13f}, 1.15f, t, cyc(t), f);
        Face m; m.open = talk(t, rl::CHEAT, rl::HOW); m.sad = !m.open; m.look = {0.6f, 0.9f}; bandar(c, p, {-0.33f, -0.46f}, 1.08f, t, m, {0.14f, 0.3f + 0.03f * (float)std::sin(t * 12)}, {-0.1f, 0.14f}); Face g; g.sad = t < rl::HOW; g.look = {-0.6f, 0.9f}; mendhak(c, p, {0.34f, -0.45f}, 1.15f, t, g); Face k; k.look = {0, 1}; k.open = talk(t, rl::HOW, V[1] + D[1]); chinki(c, p, {0.05f, -0.48f}, 1.0f, t, k, {0.07f, 0.16f}, {-0.06f, 0.06f});
        say(c, p, rl::T_CHEAT, {-0.27f, 0.03f}, {-0.33f, -0.05f}, SP(rl::CHEAT, 0.5, t) * (1 - E(rl::HOW - 0.2, rl::HOW, t)) * 1.1f, hx(0xffd9d2)); say(c, p, rl::T_HOW, {0.13f, -0.13f}, {0.06f, -0.24f}, SP(rl::HOW, 0.5, t) * 1.1f);
        break; }
    case 2: {  // no paint: it is the skin
        jungle(c, p, t); float z = E(rl::SKINT - 0.2, rl::SKINT + 0.3, t); perch(c, p, t, {-0.62f, -0.27f}, {0.62f, -0.24f}, 0.032f); Face f; f.look = {0.5f, z > 0.5f ? -0.3f : 0.5f}; f.open = talk(t, V[2] + 0.8, rl::SKINT - 0.3) || talk(t, rl::SKINT, V[2] + D[2]); rangu(c, p, {-0.06f, -0.215f}, 1.75f, t, CG, f);
        float a = SP(rl::NOPA + 0.1, 0.5, t) * (1 - E(rl::SKINT - 0.3, rl::SKINT - 0.05, t)); paint(c, p, {-0.3f, 0.32f}, 1.15f, a); cross(c, p, {-0.3f, 0.34f}, 0.15f, SP(rl::NOPA + 0.6, 0.45, t) * a); tag(c, p, rl::T_PAINT, {0.1f, 0.4f}, SP(rl::NOPA + 0.6, 0.45, t) * a * 1.15f, RED, WHT);
        float l = SP(rl::SKINT, 0.6, t); if (l > 0.02f) { V2 o{-0.26f, 0.3f}; float r = 0.17f * l, d = len(p - o) - r; fill(c, std::min(sdSeg(p, {-0.14f, 0.02f}, o + V2{-0.13f, -0.11f} * l), sdSeg(p, {-0.1f, 0.02f}, o + V2{0.16f, -0.06f} * l)) - 0.003f, CREAM); ink(c, d - 0.013f, CREAM, 0.004f); if (d < 0.01f) { V3 k = CG; V2 g{std::fmod(p.x + 3, 0.05f) - 0.025f, std::fmod(p.y + 3 + 0.025f * (int)((p.x + 3) / 0.05f), 0.05f) - 0.025f}; fill(k, len(g) - 0.019f, mix(CG, WHT, 0.35f)); float sh = (float)std::fmod(t * 0.7, 1.4) - 0.7f; fill(k, std::fabs(p.x - o.x + p.y - o.y - sh) - 0.03f, WHT, 0.35f); ink(c, d, k, 0.003f); } tag(c, p, rl::T_SKIN, {0.12f, 0.36f}, SP(rl::SKINT + 0.35, 0.5, t) * 1.3f, GRN, WHT); }
        break; }
    case 3: case 4: {  // crystals in the skin bounce light
        bool s4 = s.sc == 4; float far = s4 ? E(rl::FAR, rl::FAR + 0.8, t) : 0, rd = s4 ? E(rl::YR + 0.55, rl::YR + 1.0, t) : 0; V3 col = mix(mix(CG, CY, far), CR, rd); float gap = 0.064f + 0.034f * far + 0.016f * rd;
        c = vgrad(p, hx(0xbfe8d2), hx(0xeef8cf), 0.8f, -0.4f); sunburst(c, p, {0, -0.1f}, (float)t * 0.15f, 0.35f, 1.0f, WHT); float in = s4 ? 1.f : SP(V[3], 0.6, t);
        V2 o{0, s4 ? 0.0f : -0.16f}; crystals(c, p, o, V2{0.44f, s4 ? 0.14f : 0.2f} * in, gap, t, col, s4 ? 1.f : E(rl::RAY + 0.5, rl::RAY + 1.0, t));
        float ty = o.y + (s4 ? 0.1f : 0.1f); double r0 = s4 ? SC[4] - 1 : rl::RAY - 0.1; V2 hit{0.0f, ty}; float u1 = E(r0, r0 + 0.6, t), u2 = E(s4 ? r0 : rl::MAKE - 0.5, s4 ? r0 + 0.1 : rl::MAKE, t); for (int k = 0; k < 2; k++) { V2 h2_ = hit + V2{-0.06f + 0.12f * k, 0}; beamR(c, p, h2_ + V2{-0.3f, 0.34f}, h2_, 0.011f, hx(0xfff6c8), u1, t); beamR(c, p, h2_, h2_ + V2{0.27f, 0.3f}, 0.011f, col, u2, t); }
        glow(c, p, hit, 0.14f, WHT, 0.8f * u1);
        if (!s4) { sun(c, p, {-0.43f, 0.35f}, 0.07f, t); tag(c, p, rl::T_LIGHT, {-0.32f, 0.03f + 0.12f}, SP(rl::RAY + 0.2, 0.5, t) * 1.15f, CREAM, INK); tag(c, p, rl::T_CRYS, {0.0f, -0.41f}, SP(rl::CRY - 0.5, 0.5, t) * 1.25f, CREAM, INK); }
        else { Face f; f.happy = far < 0.1f; f.look = {0.2f, 0.9f}; perch(c, p, t, {-0.5f, -0.46f}, {0.5f, -0.45f}, 0.02f); rangu(c, p, {0.0f, -0.435f}, 0.95f, t, col, f); tag(c, p, far > 0.5f ? rl::T_FAR : rl::T_NEAR, {-0.37f, -0.22f}, SP(far > 0.5f ? rl::FAR + 0.4 : V[4] + 0.3, 0.5, t) * 1.25f, far > 0.5f ? SAFF : GRN, far > 0.5f ? INK : WHT); }
        break; }
    case 5: {  // mood colours
        float g = E(rl::M0 - 0.25, rl::M0, t); if (g < 1) { jungle(c, p, t); bush(c, p, {0.3f, -0.4f}, 1.7f, t, 11); bush(c, p, {-0.35f, -0.42f}, 1.4f, t + 2, 9); perch(c, p, t, {-0.62f, -0.16f}, {0.62f, -0.14f}, 0.028f); Face f; f.look = {0.6f, 0.2f}; f.open = talk(t, V[5], rl::M0 - 0.3); rangu(c, p, {0, -0.115f}, 1.45f, t, CG, f); bush(c, p, {0.18f, -0.46f}, 1.2f, t + 1, 9); }
        if (g > 0) { int ix = p.x > 0, iy = p.y < 0.04f; int i = iy * 2 + ix; static const V3 BG[4] = {hx(0xffc2ae), hx(0xd9d2ee), hx(0xb9def5), hx(0xffe3a0)}, CL[4] = {hx(0xd8362e), hx(0xe6dcae), hx(0x5a5238), hx(0xbfeab0)}; const double T[4] = {rl::M0, rl::M1, rl::M2, rl::M3}; V2 o{ix ? 0.28f : -0.28f, iy ? -0.2f : 0.28f}; V3 k = BG[i]; float on = SP(T[i], 0.5, t); if (on < 0.02f) k = k * 0.72f; V2 q = p - o;
            if (on > 0.02f) { sunburst(k, q, {0, 0}, (float)t * 0.2f, 0.5f, 0.4f, WHT); if (i == 2) for (int j = 0; j < 7; j++) { V2 m{-0.24f + 0.08f * j, 0.2f - (float)std::fmod(t * 0.13 + rnd(j, 2), 0.4)}; for (int z = 0; z < 3; z++) { V2 d{std::cos(z * 1.047f) * 0.014f, std::sin(z * 1.047f) * 0.014f}; fill(k, sdSeg(q, m - d, m + d) - 0.0028f, WHT); } } if (i == 3) sun(k, q, {0.19f, 0.13f}, 0.035f, t);
                Face f; f.sad = i < 3; f.look = i == 1 ? V2{(float)std::sin(t * 9), 0.3f} : V2{0.3f, 0}; if (i == 3) { f.open = true; } V2 sh{(i == 1 || i == 2) ? 0.005f * (float)std::sin(t * 45) : 0.f, 0}; ink(k, sdSeg(q, {-0.26f, -0.105f}, {0.26f, -0.105f}) - 0.012f, WOOD, 0.003f); rangu(k, q, V2{0.02f, -0.09f} + sh, 0.86f * on, t, CL[i], f); if (i == 0) for (int j = 0; j < 2; j++) { float u = (float)std::fmod(t * 1.3 + j * 0.5, 1.0); fill(k, len(q - V2{0.13f + 0.05f * j, 0.12f + 0.06f * u}) - 0.014f - 0.01f * u, WHT, 0.9f * (1 - u)); } if (i == 3) ink(k, sdDrop(q, {0.1f, 0.07f - 0.05f * (float)std::fmod(t, 1.0)}, 0.01f), hx(0x7cc8ff), 0.0025f); tag(k, q, rl::T_ANG + i, {-0.09f, 0.175f}, on * 1.1f, i == 0 ? RED : CREAM, i == 0 ? WHT : INK); }
            fill(k, std::min(std::fabs(p.x), std::fabs(p.y - 0.04f)) - 0.005f, INK); c = mix(c, k, g); }
        break; }
    case 6: {  // too happy to hide
        jungle(c, p, t); float y = E(rl::GLOW - 0.1, rl::GLOW + 0.5, t), ca = E(rl::CATCH - 0.1, rl::CATCH + 0.5, t); bush(c, p, {-0.02f, -0.3f}, 1.9f, t, 13); if (y > 0) { glow(c, p, {-0.02f, -0.02f}, 0.45f, hx(0xfff07a), 0.9f * y); sunburst(c, p, {-0.02f, 0}, (float)t * 0.5f, 0.6f * y, 0.5f, hx(0xffef8a)); }
        perch(c, p, t, {-0.62f, -0.16f}, {0.62f, -0.15f}, 0.026f); Face f; f.happy = s.lt > 0.9f && ca < 0.5f; f.open = ca >= 0.5f; f.look = {0.5f, -0.5f}; rangu(c, p, {-0.02f, -0.125f + 0.02f * std::fabs((float)std::sin(t * 7)) * y}, 1.45f, t, mix(CG, CY, y), f); bush(c, p, {-0.22f, -0.4f}, 1.15f, t + 1, 9); bush(c, p, {0.22f, -0.4f}, 1.05f, t + 2, 9);
        Face m; m.look = ca > 0 ? V2{0.9f, 0.5f} : V2{-0.9f, 0.1f}; m.happy = ca > 0.9f; bandar(c, p, {-0.72f + 0.3f * ca + 0.25f * (1 - ca) * E(V[6], V[6] + 1, t), -0.48f}, 1.0f, t, m, {0.13f, 0.3f * ca + 0.13f * (1 - ca)}, {-0.1f, 0.14f}); Face k; k.look = {-0.9f, 0.8f}; k.open = ca > 0; chinki(c, p, {0.72f - 0.31f * ca, -0.48f}, 1.1f, t, k, {0.07f, 0.16f}, {-0.07f, 0.16f}, -1); Face g; g.look = {-0.5f, 0.9f}; mendhak(c, p, {0.1f, -1.3f + 0.82f * ca}, 1.0f, t, g);
        tag(c, p, rl::T_GOT, {0.0f, 0.4f}, SP(rl::CATCH + 0.05, 0.5, t) * 1.3f, RED, WHT);
        break; }
    case 7: {  // his colour is his language
        jungle(c, p, t); V3 col = cyc(t); sunburst(c, p, {0, 0}, (float)t * 0.25f, 0.8f, 1.1f, mix(col, WHT, 0.6f)); perch(c, p, t, {-0.62f, -0.2f}, {0.62f, -0.18f}, 0.03f); Face f; f.happy = t < rl::IFU; f.look = {0.2f, 0}; rangu(c, p, {-0.05f, -0.15f}, 1.7f, t, col, f);
        static const V3 BC[4] = {CG, CY, CR, CB}; for (int i = 0; i < 4; i++) { float u = (float)std::fmod(t * 0.3 + i * 0.25, 1.0); V2 m{-0.36f + 0.24f * i + 0.02f * (float)std::sin(t * 2 + i), 0.22f + 0.24f * u}; float r = 0.035f * std::sin(u * HP); if (r > 0.003f) { ink(c, len(p - m) - r, BC[i], 0.003f); fill(c, len(p - m - V2{-r * 0.3f, r * 0.3f}) - r * 0.25f, WHT, 0.8f); } }
        Face h; h.happy = true; bandar(c, p, {-0.4f, -0.5f}, 0.85f, t, h, {0.12f, 0.32f}, {-0.12f, 0.32f}); chinki(c, p, {0.2f, -0.5f}, 0.9f, t, h, {0.07f, 0.16f}, {-0.07f, 0.16f}); mendhak(c, p, {0.42f, -0.48f}, 0.95f, t, h);
        break; }
    }
}
static V3 pixel(const St& s, float x, float y) {
    V2 P{x, y}; float z = 1 + 0.07f * s.push; V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c; drawScene(c, p, s); finishLook(c, P, s.t);
    drawUI(c, P, s.t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out53/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
