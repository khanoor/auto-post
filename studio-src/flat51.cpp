// s51 "Chamgaadar ulta kyun latakta hai?" - story reel. Little bat Chamku wants to sleep upright like the birds and keeps falling. His mother explains:
// thin legs cannot hold a bat up, but when it hangs its own weight closes the claws, and letting go is enough to take off.
#include "story2.hpp"
#include "timeline51.hpp"
#include "reel51.hpp"
using namespace tl;
static St prep(int f) { return prepStory(f, SC, END); }
static void tree(V3& c, V2 p, double t, float n, V2 a, V2 b, float w) {  // n: 0 day, 1 night; the branch runs from a to b
    c = mix(vgrad(p, hx(0x86cff8), hx(0xe6f7ff), 0.8f, -0.3f), vgrad(p, hx(0x161d48), hx(0x4a4a8c), 0.8f, -0.3f), n);
    if (n > 0.5f) { stars(c, p, {0, 0}, n, 0, (float)t); glow(c, p, {0.36f, 0.4f}, 0.25f, hx(0xfff2c0), 0.5f); moon(c, p, {0.36f, 0.4f}, 0.07f); } else for (int k = 0; k < 3; k++) fill(c, sdCloud(p, {-0.7f + (float)std::fmod(t * 0.018 + 0.5 * k + 0.2, 1.4), 0.43f - 0.1f * (k % 2)}, 0.05f), WHT, 0.95f);
    hills(c, p, -0.22f, mix(hx(0x93d47c), hx(0x2c4a66), n)); ground(c, p, -0.4f, mix(hx(0x67b95c), hx(0x28485a), n)); V3 br = mix(V3{1, 1, 1}, V3{0.62f, 0.6f, 0.82f}, n); V3 b0 = c;
    branch(c, p, a, b, w); for (int i = 0; i < 7; i++) { float u = 0.06f + 0.147f * i; V2 o = a + (b - a) * u; float sw = 0.05f * (float)std::sin(t * 1.3 + i); leafS(c, p, o + V2{0, w}, 1.1f + 0.7f * (i % 2) + sw, 0.075f, i % 2 ? hx(0x57b04e) : hx(0x3f9a46)); if (i % 3 == 1) leafS(c, p, o - V2{0, w}, -1.0f - sw, 0.065f, hx(0x57b04e)); }
    float dr = len(V2{c.x - b0.x, c.y - b0.y}) + std::fabs(c.z - b0.z); if (dr > 0.002f) c = V3{c.x * br.x, c.y * br.y, c.z * br.z};
}
static V2 feetAt(V2 centre, float ang, float s) { return centre - rot(V2{0, 0.2f * s}, ang); }
static void dizzy(V3& c, V2 p, V2 o, double t, float a) { if (a > 0) for (int k = 0; k < 4; k++) { float an = (float)t * 4 + k * 1.571f; V2 m = o + V2{std::cos(an) * 0.11f, std::sin(an) * 0.03f}, q = p - m; float r = len(q), th = std::atan2(q.y, q.x); ink(c, r - 0.017f * (1 + 0.35f * std::cos(th * 5)), YEL, 0.0025f, a); } }
static void clawLens(V3& c, V2 p, V2 o, float r, float grip, float a) {  // zoom on one foot: claws round the branch
    if (a <= 0.02f) return; r *= a; float d = len(p - o) - r; if (d > 0.03f) return; ink(c, d - 0.012f, CREAM, 0.004f); ink(c, d, hx(0xcfeaf8), 0.003f); V2 q = (p - o) * (0.17f / r); float z = r / 0.17f; V3 k = c; V2 bo{0, 0.045f}; ink(k, (len(q - bo) - 0.062f) * z, WOOD, 0.004f); for (int i = 1; i < 4; i++) fill(k, (std::fabs(len(q - bo) - 0.016f * i) - 0.0016f) * z, WOODD);
    ink(k, (sdSeg(q, {0, -0.25f}, {0, -0.045f}) - 0.018f) * z, CHAMKU.fur, 0.0035f);
    for (int s = -1; s <= 1; s += 2) { V2 pr{s * 0.006f, -0.038f}; float R = 0.076f + 0.03f * (1 - grip), sp = 0.9f + 1.75f * grip; for (int i = 1; i <= 7; i++) { float u = i / 7.f, an = -1.571f + s * (0.1f + sp * u); V2 m = bo + V2{std::cos(an), std::sin(an)} * (R - 0.012f * u * grip); ink(k, (sdSeg(q, pr, m) - 0.0135f + 0.008f * u) * z, i > 5 ? INK : CHAMKU.fur, 0.003f); pr = m; } }
    fill(c, d, k);
}
static void drawScene(V3& c, V2 p, const St& s) {
    double t = s.t; const float HP = (float)PI;
    switch (s.sc) {
    case 0: case 1: {
        V2 a{-0.62f, 0.0f}, b{0.62f, 0.05f}; tree(c, p, t, 0, a, b, 0.024f); auto Y = [&](float x) { return 0.025f + 0.04f * x + 0.024f; };
        bool s0 = s.sc == 0; double fall = s0 ? rl::FALL - 0.28 : rl::AGAIN + 0.35, land = fall + 0.42;
        Face bf; bf.happy = s0 ? t < rl::SIT : (t < rl::ASKB && t > rl::LAUGH - 0.2); bf.look = {-0.8f, t > land ? -0.8f : 0.1f}; bf.open = !s0 && talk(t, rl::LAUGH, V[1] + D[1]); float hop = !s0 && t > rl::LAUGH ? 0.012f * std::fabs((float)std::sin(t * 11)) : 0; chidiya(c, p, {0.3f, Y(0.3f) + hop}, 1.05f, t, bf, !s0 && t > rl::LAUGH && t < rl::ASKB ? 0.6f : 0);
        if (s0) { Face f2; f2.happy = true; chidiya(c, p, {0.5f, Y(0.5f)}, 0.7f, t + 1, f2); zzz(c, p, {0.33f, 0.31f}, t, rl::T_Z, WHT); if (t > rl::SIT - 0.6) {} }
        float up = s0 ? E(rl::SIT - 1.1, rl::SIT - 0.1, t) : E(V[1] - 0.2, V[1] + 0.55, t), fl = (float)clampf((t - fall) / 0.42, 0, 1); V2 g{-0.2f, -0.41f}, top{-0.14f, Y(-0.14f) + 0.004f}; Face f; float ang = 0, wing = 0; V2 o; float bs = 1.15f;
        if (fl <= 0) { o = g + (top - g) * up + V2{0, 0.1f * std::sin(up * HP)}; wing = up > 0 && up < 1 ? 1.f : 0.f; float wob = (float)(up >= 1 ? std::min(1.0, (t - (s0 ? rl::SIT : V[1] + 0.5)) * 0.9) : 0); ang = 0.2f * wob * (float)std::sin(t * 9) ; wing = std::max(wing, 0.35f * wob); f.look = up < 0.01f ? V2{0.7f, 0.9f} : V2{0, -0.7f}; f.open = wob > 0.5f; f.happy = up >= 1 && wob < 0.3f; }
        else { float u = fl * fl; ang = -0.2f - 1.35f * fl; V2 ce = top + V2{0, 0.2f * bs}, e{-0.27f, -0.33f}; o = feetAt(ce + (e - ce) * u, ang, bs); f.open = t < land; f.sad = t >= land; f.look = {0, 0.5f}; wing = 0.5f * (1 - fl); }
        bat(c, p, o, bs, t, CHAMKU, ang, wing, f, up >= 1 && fl <= 0 ? 0.6f : 0);
        if (t > land) { float im = E(land, land + 0.5, t); for (int k = 0; k < 5; k++) { float an = 0.3f + k * 0.63f; V2 m = V2{-0.27f, -0.4f} + V2{std::cos(an) * 0.3f, std::sin(an) * 0.1f} * im; fill(c, len(p - m) - 0.035f * (1 - im), hx(0xe9dcc0), 0.9f); } dizzy(c, p, {-0.02f, -0.22f}, t, E(land, land + 0.2, t)); }
        text(c, p, rl::T_DHAD, {-0.16f, -0.13f}, SP(land - 0.05, 0.4, t) * (s0 ? 1.f : 0.9f * (1 - E(rl::LAUGH - 0.2, rl::LAUGH, t))), RED);
        if (!s0) say(c, p, rl::T_ULTE, {0.17f, 0.42f}, {0.29f, 0.27f}, SP(rl::ASKB, 0.5, t) * 1.1f);
        break; }
    case 2: {  // asks his mother
        tree(c, p, t, 0.55f * 0 + 1, {-0.1f, 0.33f}, {0.62f, 0.38f}, 0.026f); Face m; m.look = {0.6f, 0.7f}; m.happy = s.lt < 1.2f; bat(c, p, {0.2f, 0.33f}, 1.55f, t, BATMUM, HP + 0.03f * (float)std::sin(t * 1.5), 0, m);
        Face f; f.look = {0.9f, 0.9f}; f.open = talk(t, V[2] + 0.2, V[2] + D[2]); bat(c, p, {-0.3f, -0.42f}, 1.15f, t, CHAMKU, 0.04f * (float)std::sin(t * 3), 0.0f, f, 0);
        float a = SP(rl::WHY, 0.5, t); bubble(c, p, {-0.28f, 0.33f}, {0.2f, 0.13f}, {-0.27f, 0.1f}, a); if (a > 0.1f) { Face h; h.happy = true; ink(c, sdSeg(p, {-0.45f, 0.425f}, {-0.27f, 0.425f}) - 0.007f, WOOD, 0.003f); bat(c, p, {-0.36f, 0.422f}, 0.55f * a, t, CHAMKU, HP, 0, h); text(c, p, rl::QM, {-0.18f, 0.33f}, a * 1.1f, RED); }
        break; }
    case 3: {  // thin legs
        tree(c, p, t, 1, {-0.62f, -0.37f}, {0.62f, -0.37f}, 0.03f); float h = E(rl::HARD - 0.1, rl::HARD + 0.4, t); Face f; f.look = {0.2f, -0.9f}; f.sad = h > 0.5f; f.open = false; float w = (0.03f + 0.13f * h) * (float)std::sin(t * (7 + 5 * (h > 0))); bat(c, p, {-0.22f, -0.335f}, 1.75f, t, CHAMKU, w, 0.35f * h, f, 0.3f, 1.9f);
        float a = SP(rl::THIN + 0.3, 0.6, t); V2 lo{0.28f, 0.02f}; if (a > 0.02f) { float r = 0.19f * a, d = len(p - lo) - r; fill(c, std::min(sdSeg(p, {-0.17f, -0.2f}, lo + V2{-0.15f, 0.1f}), sdSeg(p, {-0.17f, -0.3f}, lo + V2{-0.13f, -0.14f})) - 0.003f, CREAM, 0.8f); ink(c, d - 0.013f, CREAM, 0.004f); V3 k = hx(0x5560a0); for (int i = -1; i <= 1; i += 2) { V2 u = lo + V2{i * 0.06f + w * 0.15f, 0.2f}, v = lo + V2{i * 0.057f, -0.1f}; V2 kn = (u + v) * 0.5f + V2{0.012f * (float)std::sin(t * 14 + i), 0}; ink(k, std::min(sdSeg(p, u, kn), sdSeg(p, kn, v)) - 0.0105f, CHAMKU.fur, 0.004f); for (int j = -1; j <= 1; j++) fill(k, sdSeg(p, v, v + V2{j * 0.028f, -0.024f}) - 0.006f, INK); } ink(k, p.y - (lo.y - 0.128f), WOOD, 0.004f); ink(c, d, k, 0.003f); }
        tag(c, p, rl::T_THIN, {0.28f, 0.27f}, a * 1.2f, CREAM, INK); tag(c, p, rl::T_HARD, {0.28f, -0.24f}, SP(rl::HARD + 0.1, 0.5, t) * 1.35f, RED, WHT);
        if (h > 0) for (int k = 0; k < 3; k++) { float u = (float)std::fmod(t * 1.2 + k / 3.0, 1.0); ink(c, sdDrop(p, V2{-0.22f + (k - 1) * 0.17f, 0.3f + 0.08f * u}, 0.012f), hx(0x8fd0ff), 0.0025f, h * (1 - u)); }
        break; }
    case 4: {  // the weight closes the claws
        tree(c, p, t, 1, {-0.62f, 0.37f}, {0.62f, 0.4f}, 0.034f); float g = E(rl::LOCK + 0.5, rl::LOCK + 1.3, t), z = E(rl::ZERO - 0.1, rl::ZERO + 0.3, t); Face f; f.look = {0.3f, 0.5f}; f.happy = z > 0.5f; f.open = g > 0.3f && g < 1; float in = E(V[4] - 0.2, V[4] + 0.6, t);
        bat(c, p, {-0.2f, 0.35f - 0.02f * g}, 1.72f, t, CHAMKU, HP * in + 0.05f * (float)std::sin(t * 2), 0.0f, f, g);
        float ar = E(rl::LOCK - 0.1, rl::LOCK + 0.4, t); arrow(c, p, {-0.47f, 0.14f}, {-0.47f, 0.14f - 0.3f * ar}, 0.017f, SAFF, ar); tag(c, p, rl::T_WT, {-0.45f, 0.21f}, SP(rl::LOCK, 0.5, t) * 1.1f, SAFF, INK);
        float a = SP(V[4] + 0.7, 0.6, t); clawLens(c, p, {0.29f, 0.05f}, 0.19f, g, a); tag(c, p, rl::T_LOCK, {0.29f, -0.2f}, SP(rl::LOCK + 1.1, 0.5, t) * 1.2f, GRN, WHT); tag(c, p, rl::T_ZERO, {0.24f, -0.32f}, SP(rl::ZERO, 0.5, t) * 1.2f, CREAM, INK);
        break; }
    case 5: {  // let go, drop, open the wings
        tree(c, p, t, 1, {-0.62f, 0.4f}, {0.05f, 0.42f}, 0.026f); double go = rl::LET + 0.55; float bs = 1.2f; V2 h{-0.3f, 0.385f}; V2 c0 = h - V2{0, 0.2f * bs}; float u = (float)clampf((t - go) / (rl::OPEN + 0.1 - go), 0, 1), v = E(rl::OPEN + 0.1, V[5] + D[5] + 0.35, t);
        V2 low{-0.26f, -0.16f}, ce = c0 + (low - c0) * (u * u); float ang = HP, wing = 0; if (v > 0) { ce = low + V2{0.5f * v, 0.28f * v * v - 0.06f * std::sin(v * HP)}; ang = HP * (1 - sstep(0, 0.45f, v)) - 0.25f * std::sin(v * HP); wing = sstep(0, 0.3f, v); }
        Face f; f.look = {0.5f, v > 0 ? 0.3f : 0.8f}; f.happy = v > 0.3f; f.open = u > 0 && v < 0.3f; bat(c, p, feetAt(ce, ang, bs), bs, t, CHAMKU, ang, wing, f, t < go - 0.2 ? 1.f : 0.f);
        if (u > 0 && v <= 0) for (int k = -1; k <= 1; k++) fill(c, sdSeg(p, ce + V2{k * 0.07f, 0.27f}, ce + V2{k * 0.07f, 0.27f + 0.14f * u}) - 0.003f, WHT, 0.7f);
        const double T[3] = {rl::LET, rl::DROP, rl::OPEN}; for (int k = 0; k < 3; k++) tag(c, p, rl::T_1 + k, {0.26f, 0.3f - 0.1f * k}, SP(T[k], 0.45, t) * 1.15f, k == 2 ? GRN : CREAM, k == 2 ? WHT : INK);
        break; }
    case 6: {  // first upside-down sleep
        tree(c, p, t, 1, {-0.62f, 0.24f}, {0.62f, 0.2f}, 0.028f); Face m; m.happy = true; m.look = {-0.8f, 0}; bat(c, p, {0.2f, 0.19f}, 1.4f, t, BATMUM, HP + 0.03f * (float)std::sin(t * 1.3), 0, m);
        double a0 = V[6] + 0.5; float sw = (float)clampf((t - a0) / 0.9, 0, 1); float ang = HP * E(a0, a0 + 0.8, t) + (sw >= 1 ? 0.5f * std::exp(-(float)(t - a0 - 0.9) * 1.6f) * (float)std::sin((t - a0 - 0.9) * 5) : 0); float sl = E(rl::SLEEP - 0.1, rl::SLEEP + 0.4, t); Face f; f.look = {0.2f, 0.4f}; f.happy = sl > 0.4f; f.open = sw > 0 && sw < 1; bat(c, p, {-0.2f, sw > 0.5f ? 0.205f : 0.25f - 0.045f * sw * 2}, 1.3f, t, CHAMKU, -ang, 0.5f * std::sin(sw * HP), f, sw > 0.8f ? 1.f : 0.3f);
        if (sl > 0) { zzz(c, p, {-0.36f, -0.06f}, t, rl::T_Z, WHT); zzz(c, p, {0.36f, -0.08f}, t + 1, rl::T_Z, hx(0xffc9d6)); for (int i = 0; i < 3; i++) { float u = (float)std::fmod(t * 0.35 + i * 0.33, 1.0); heart(c, p, {0.0f + 0.03f * (float)std::sin(t * 2 + i * 2), -0.2f + 0.35f * u}, 0.022f, hx(0xff6f8f), sl * std::sin(u * HP)); } }
        break; }
    case 7: {  // both asleep on one branch
        float n = 1; tree(c, p, t, n, {-0.62f, 0.07f}, {0.62f, 0.09f}, 0.028f); sunburst(c, p, {0, 0.05f}, (float)t * 0.2f, 0.35f, 1.0f, hx(0x8a8fe0)); branch(c, p, {-0.62f, 0.07f}, {0.62f, 0.09f}, 0.028f); bool aw = t > rl::HOWU && t < rl::CMT + 0.6; Face f; f.happy = !aw; f.look = {0, 0}; chidiya(c, p, {-0.24f, 0.1f}, 1.3f, t, f); bat(c, p, {0.22f, 0.065f}, 1.3f, t, CHAMKU, HP + 0.04f * (float)std::sin(t * 1.6), 0, f);
        if (!aw) { zzz(c, p, {-0.1f, 0.24f}, t, rl::T_Z, WHT); zzz(c, p, {0.36f, -0.3f}, t + 1, rl::T_Z, WHT); } else text(c, p, rl::QM, {0.0f, 0.3f}, SP(rl::HOWU, 0.5, t) * 1.2f, YEL);
        break; }
    }
}
static V3 pixel(const St& s, float x, float y) {
    V2 P{x, y}; float z = 1 + 0.07f * s.push; V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c; drawScene(c, p, s); finishLook(c, P, s.t);
    drawUI(c, P, s.t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out51/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
