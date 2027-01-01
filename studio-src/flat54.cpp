// s54 "Ek ki ubaasi, sabko kyun?" - story reel. Chiku yawns in class and soon everybody does, even the teacher. No germ is to blame: the brain copies
// what it sees, like laughing when others laugh. It works faster with friends, and scientists are still working out the whole secret.
#include "story2.hpp"
#include "timeline54.hpp"
#include "reel54.hpp"
using namespace tl;
static St prep(int f) { return prepStory(f, SC, END); }
static void klass(V3& c, V2 p, double t, bool board = true) {  // classroom
    c = vgrad(p, hx(0xfff3cf), hx(0xffe2a6), 0.8f, -0.4f); if (p.y < -0.05f) fill(c, -1.f, hx(0x9ed0b8)); fill(c, std::fabs(p.y + 0.05f) - 0.006f, hx(0x6aa78c)); fill(c, p.y + 0.4f, hx(0xc98f5c)); fill(c, std::fabs(p.y + 0.4f) - 0.003f, INK);
    if (board) { window2(c, p, {-0.43f, 0.3f}, {0.085f, 0.11f}, false, t); V2 o{0.08f, 0.33f}; ink(c, rbox(p, o, {0.33f, 0.145f}, 0.01f), WOOD, 0.004f); fill(c, rbox(p, o, {0.31f, 0.125f}, 0.006f), hx(0x2f6b52)); text(c, p, rl::T_BOARD, o + V2{0, 0.03f}, 1.1f, hx(0xeaf5ee), 0.9f); fill(c, sdSeg(p, o + V2{-0.2f, -0.05f}, o + V2{0.2f, -0.05f}) - 0.003f, hx(0xeaf5ee), 0.5f); ink(c, rbox(p, o + V2{0.2f, -0.145f}, {0.03f, 0.008f}, 0.004f), WHT, 0.002f); }
}
static void desk(V3& c, V2 p, V2 o, float w) {  // o = middle of the top edge
    ink(c, rbox(p, o + V2{0, -0.17f}, {w * 0.92f, 0.14f}, 0.006f), hx(0xb5743f), 0.004f); for (int k = -1; k <= 1; k++) fill(c, std::max(std::fabs(p.x - o.x - k * w * 0.46f) - 0.0025f, rbox(p, o + V2{0, -0.17f}, {w * 0.9f, 0.135f}, 0.004f)), hx(0x8a5228)); ink(c, rbox(p, o + V2{0, -0.02f}, {w, 0.022f}, 0.008f), hx(0xd99a5c), 0.004f); }
static void book(V3& c, V2 p, V2 o, float s, V3 col) { V2 q = (p - o) * (1 / s); q.x = std::fabs(q.x); V2 v[4] = {{0, 0}, {0.085f, 0.012f}, {0.075f, 0.075f}, {0, 0.06f}}; ink(c, (sdPoly(v, 4, q) - 0.007f) * s, col, 0.003f); }
static void yKid(V3& c, V2 p, V2 b, float s, double t, const Kid& K, float a, Face f, V2 rh = {0.085f, 0.13f}, V2 lh = {-0.085f, 0.13f}) {  // a = yawn amount: eyes shut, arms stretch
    float k = sstep(0, 1, a); if (a > 0.3f) { f = Face{}; f.happy = true; } kid(c, p, b, s, t, K, rh + (V2{0.12f, 0.33f} - rh) * k, lh + (V2{-0.12f, 0.33f} - lh) * k, f); yawnM(c, p, kidMouth(b, s, t), s, a);
}
static const float KX[4] = {-0.41f, -0.14f, 0.14f, 0.41f};
static void row(V3& c, V2 p, double t, const float (&ya)[4], const Face (&fa)[4], float y = -0.5f) { static const Kid* KD[4] = {&CHIKU, &RIYA, &MOHAN, &PINKI}; static const V3 BK[4] = {hx(0x3f8fd8), hx(0xd9473c), hx(0xf39a2b), hx(0x2e9e4f)}; for (int i = 0; i < 4; i++) yKid(c, p, {KX[i], y}, 1.06f, t + i * 0.7, *KD[i], ya[i], fa[i]); for (int k = 0; k < 2; k++) desk(c, p, {k ? 0.275f : -0.275f, y + 0.2f}, 0.262f); for (int i = 0; i < 4; i++) book(c, p, {KX[i], y + 0.19f}, 1.0f, BK[i]); }
static void hop(V3& c, V2 p, V2 a, V2 b, float u) { if (u <= 0) return; for (int i = 0; i < 9; i++) { float k = (i + 0.5f) / 9; if (k > u) break; V2 m = a + (b - a) * k + V2{0, 0.1f * std::sin(k * (float)PI)}; ink(c, len(p - m) - 0.0085f, SAFF, 0.0025f); } if (u >= 1) { V2 e = b + V2{-0.004f, 0.0f}; V2 v[3] = {e + V2{-0.03f, 0.03f}, e + V2{0.012f, 0.028f}, e + V2{0.0f, -0.012f}}; ink(c, sdPoly(v, 3, p), SAFF, 0.003f); } }
static void lensS(V3& c, V2 p, V2 o, float r) { ink(c, sdSeg(p, o + V2{-r * 0.72f, -r * 0.72f}, o + V2{-r * 1.75f, -r * 1.75f}) - 0.014f, WOODD, 0.0035f); ink(c, std::fabs(len(p - o) - r) - 0.009f, GREY, 0.0035f); fill(c, len(p - o) - r + 0.009f, WHT, 0.18f); fill(c, std::max(std::fabs(len(p - o) - r * 0.72f) - 0.004f, (p.x - o.x) + (o.y - p.y) + r * 0.6f), WHT, 0.8f); }
static void drawScene(V3& c, V2 p, const St& s) {
    double t = s.t; const float HP = (float)PI;
    switch (s.sc) {
    case 0: case 1: {
        klass(c, p, t); bool s1 = s.sc == 1; float y[4] = {0, 0, 0, 0}; Face f[4]; for (auto& k : f) k.look = {0, -0.9f};
        if (!s1) { y[0] = E(PH[0][2], PH[0][2] + 0.5, t); if (t > rl::YAWN) f[1].look = {-0.9f, 0}; }
        else { y[0] = 1 - E(V[1] - 0.1, V[1] + 0.5, t) + E(rl::ALL + 0.3, rl::ALL + 0.7, t); y[1] = E(rl::RIYAT, rl::RIYAT + 0.4, t) * (1 - E(rl::MOHT + 0.3, rl::MOHT + 0.7, t)) + E(rl::ALL + 0.2, rl::ALL + 0.6, t); y[2] = E(rl::MOHT, rl::MOHT + 0.4, t); y[3] = E(rl::ALL, rl::ALL + 0.4, t); f[0].look = {0.9f, 0}; f[1].look = {t < rl::RIYAT ? -0.9f : 0.9f, 0}; f[2].look = {-0.9f, 0}; f[3].look = {-0.9f, 0}; }
        row(c, p, t, y, f); for (float& k : y) k = std::min(k, 1.f);
        if (!s1) { text(c, p, rl::T_AAH, {-0.33f + 0.02f * (float)std::sin(t * 3), 0.06f + 0.05f * s.u}, SP(PH[0][2] + 0.15, 0.5, t) * 1.0f, hx(0x7a4fb0)); }
        else { hop(c, p, {-0.36f, 0.0f}, {-0.17f, 0.0f}, E(V[1] + 0.2, rl::RIYAT, t)); hop(c, p, {-0.1f, 0.0f}, {0.11f, 0.0f}, E(rl::MOHT - 0.5, rl::MOHT, t)); hop(c, p, {0.18f, 0.0f}, {0.38f, 0.0f}, E(rl::ALL - 0.4, rl::ALL, t)); }
        break; }
    case 2: {  // the teacher catches it too
        klass(c, p, t); float a = E(rl::TYAWN + 0.4, rl::TYAWN + 0.95, t); Face f = yawnFace(0); f.look = {(float)std::sin(t * 2.5) * 0.8f, -0.6f}; f.open = talk(t, rl::WHATT, PH[2][2] - 0.1); if (a > 0.3f) { f = Face{}; f.happy = true; } V2 b{0.06f, -0.55f}; woman(c, p, b, 1.45f, t, TEACHER, V2{0.11f, 0.24f} + V2{0.03f, 0.2f} * a, V2{-0.11f, 0.24f} + V2{-0.03f, 0.2f} * a, f); yawnM(c, p, womMouth(b, 1.45f, t), 1.45f, a);
        for (int i = 0; i < 4; i++) { static const Kid* KD[4] = {&CHIKU, &RIYA, &MOHAN, &PINKI}; if (i == 1 || i == 2) continue; Face k; k.look = {i ? -0.9f : 0.9f, 0.8f}; k.open = a > 0.5f; float y0 = (1 - E(rl::WHATT - 0.6, rl::WHATT, t)) * (i ? 1.f : 0.6f); yKid(c, p, {KX[i], -0.5f}, 1.02f, t + i, *KD[i], y0, k); desk(c, p, {KX[i] + (i ? 0.02f : -0.02f), -0.3f}, 0.135f); }
        say(c, p, rl::T_WHAT, {0.02f, 0.38f}, {0.06f, 0.27f}, SP(rl::WHATT, 0.5, t) * (1 - E(rl::TYAWN - 0.1, rl::TYAWN + 0.1, t)) * 1.1f); text(c, p, rl::T_AAH, {0.3f, 0.3f + 0.05f * a}, SP(rl::TYAWN + 0.6, 0.5, t) * 1.2f, hx(0xffe98a));
        break; }
    case 3: {  // is it like a cold?
        klass(c, p, t, false); window2(c, p, {0.4f, 0.37f}, {0.1f, 0.1f}, false, t); Face f; f.look = {-0.9f, -0.5f}; f.happy = t < 16.8; woman(c, p, {0.26f, -0.53f}, 1.3f, t, TEACHER, {0.11f, 0.24f}, {-0.1f, 0.25f}, f); Face k; k.look = {0.8f, 0.7f}; k.open = talk(t, V[3], V[3] + D[3]); kid(c, p, {-0.24f, -0.52f}, 1.4f, t, CHIKU, {0.12f, 0.32f}, {-0.09f, 0.13f}, k);
        float a = SP(rl::ASK, 0.6, t); think(c, p, {-0.25f, 0.34f}, 0.12f, {-0.24f, 0.09f}, a); if (a > 0.1f) { Face g; g.happy = std::fmod(t, 1.6) > 0.8; germ(c, p, {-0.32f, 0.31f}, 0.8f * a, t, g); text(c, p, rl::QM, {-0.17f, 0.33f}, a * 1.0f, RED); } tag(c, p, rl::T_COLD, {0.08f, 0.29f}, SP(rl::ASK + 1.0, 0.5, t) * 1.15f, CREAM, INK);
        break; }
    case 4: {  // no germ: the brain
        float b = E(rl::BRAINT - 0.3, rl::BRAINT, t); c = mix(vgrad(p, hx(0xdff3d2), hx(0xbfe3b0), 0.8f, -0.4f), vgrad(p, hx(0xffe3ea), hx(0xffc2d2), 0.8f, -0.4f), b); sunburst(c, p, {0.0f, 0.06f}, (float)t * 0.3f, 0.3f + 0.5f * b, 0.9f, WHT);
        if (b < 1) { float out = b; for (int i = 0; i < 3; i++) { Face g; g.sad = t > rl::NOGERM + 0.6; g.look = {(float)std::sin(t * 4 + i), 0}; static const V2 GP[3] = {{0, 0.12f}, {-0.3f, 0.26f}, {0.3f, 0.3f}}; germ(c, p, GP[i] + V2{0, 0.015f * (float)std::sin(t * 3 + i) - 0.9f * out * out}, i ? 0.85f : 1.7f, t + i, g); } cross(c, p, {0, 0.12f - 0.9f * b * b}, 0.25f, SP(rl::NOGERM + 0.5, 0.45, t)); }
        if (b > 0) { Face g; g.happy = std::fmod(t, 1.8) < 1.1; g.look = {0, 0.4f}; brain(c, p, {0, 0.08f + 0.015f * (float)std::sin(t * 4)}, 2.1f * SP(rl::BRAINT - 0.15, 0.6, t), t, g); for (int i = 0; i < 6; i++) { float an = i * 1.047f + 0.4f, u = (float)std::fmod(t * 1.1 + i * 0.3, 1.0); V2 d{std::cos(an), std::sin(an) * 0.75f}; fill(c, sdSeg(p, d * (0.37f + 0.04f * u) + V2{0, 0.06f}, d * (0.43f + 0.04f * u) + V2{0, 0.06f}) - 0.007f, SAFF, b * (1 - u)); } tag(c, p, rl::T_BRAIN, {0, 0.44f}, SP(rl::BRAINT + 0.25, 0.5, t) * 1.3f, hx(0xf0609a), WHT); }
        Face f; f.look = {-0.2f, 0.8f}; f.open = talk(t, V[4] + 1, V[4] + D[4]); f.happy = b > 0.9f && !f.open; woman(c, p, {0.36f, -0.95f}, 1.35f, t, TEACHER, {0.11f, 0.25f}, {-0.16f, 0.48f}, f); Face k; k.look = {0.2f, 0.9f}; k.happy = b > 0.9f; kid(c, p, {-0.33f, -0.74f}, 1.35f, t, CHIKU, {0.1f, 0.2f}, {-0.1f, 0.2f}, k);
        break; }
    case 5: {  // the brain copies
        klass(c, p, t, false); bool h = t > rl::LAUGH - 0.15; V2 L{-0.28f, -0.5f}, Rr{0.28f, -0.5f}; float cp = E(rl::COPY - 0.1, rl::COPY + 0.3, t); if (h) sunburst(c, p, {0, 0}, (float)t * 0.4f, 0.8f * E(rl::LAUGH - 0.15, rl::LAUGH + 0.3, t), 1.0f, hx(0xfff07a));
        if (!h) { float a = yawnAt(t, V[5] + 0.3, 2.6) + yawnAt(t, V[5] + 2.9, 2.6); Face f; yKid(c, p, L, 1.35f, t, RIYA, std::min(a, 1.f), f); float b = E(rl::COPY + 0.9, rl::COPY + 1.4, t); Face k; k.look = {-0.9f, 0.1f}; yKid(c, p, Rr, 1.35f, t, CHIKU, b, k); }
        else { float j = 0.02f * std::fabs((float)std::sin(t * 11)), l2 = E(rl::LAUGH2 - 0.1, rl::LAUGH2 + 0.2, t); Face f; f.happy = true; kid(c, p, L + V2{0, j}, 1.35f, t, MOHAN, {0.07f, 0.15f}, {-0.07f, 0.15f}, f); yawnM(c, p, kidMouth(L + V2{0, j}, 1.35f, t), 1.2f, 0.45f + 0.15f * (float)std::sin(t * 22)); Face k; k.look = {-0.9f, 0.1f}; k.happy = l2 > 0.5f; V2 b = Rr + V2{0, 0.02f * l2 * std::fabs((float)std::sin(t * 11 + 1))}; kid(c, p, b, 1.35f, t, CHIKU, {0.07f, 0.15f}, {-0.07f, 0.15f}, k); if (l2 > 0) yawnM(c, p, kidMouth(b, 1.35f, t), 1.2f, (0.45f + 0.15f * (float)std::sin(t * 20 + 1)) * l2); text(c, p, rl::T_HAHA, {-0.3f, 0.2f + 0.01f * (float)std::sin(t * 12)}, SP(rl::LAUGH, 0.5, t) * 1.1f, RED); text(c, p, rl::T_HAHA, {0.3f, 0.2f + 0.01f * (float)std::sin(t * 12 + 2)}, SP(rl::LAUGH2, 0.5, t) * 1.1f, RED); }
        if (!h) { float u = E(V[5] + 0.9, V[5] + 1.9, t); for (int i = 0; i < 8; i++) { float k = (i + 0.5f) / 8; if (k < u) fill(c, len(p - V2{-0.1f + 0.22f * k, 0.03f}) - 0.009f - 0.002f * std::sin((float)t * 8 - i), SAFF); } float a = SP(V[5] + 1.6, 0.6, t); think(c, p, {0.24f, 0.35f}, 0.12f, {0.28f, 0.08f}, a); Face g; g.happy = cp > 0.5f; g.look = {-0.8f, -0.2f}; if (a > 0.05f) brain(c, p, {0.23f, 0.3f}, 0.66f * a, t, g); tag(c, p, rl::T_COPY, {-0.12f, 0.33f}, SP(rl::COPY + 0.1, 0.5, t) * 1.3f, hx(0xf0609a), WHT); }
        break; }
    case 6: {  // friends, and the open question
        float sc = E(rl::SECRET - 0.3, rl::SECRET + 0.05, t); V2 q = p + V2{1.2f * sc, 0};
        if (sc < 1 && q.x < 0.6f) { klass(c, q, t); float a = yawnAt(t, V[6] + 0.1, 2.0), b = E(rl::FAST - 0.1, rl::FAST + 0.35, t); Face f, k; k.look = {-0.9f, 0}; yKid(c, q, {-0.2f, -0.52f}, 1.4f, t, CHIKU, a, f); yKid(c, q, {0.2f, -0.52f}, 1.4f, t, MOHAN, b, k); heart(c, q, {0, 0.13f + 0.01f * (float)std::sin(t * 5)}, 0.05f * SP(V[6] + 0.3, 0.5, t), hx(0xff5f83)); tag(c, q, rl::T_FAST, {0.3f, 0.2f}, SP(rl::FAST, 0.5, t) * 1.25f, RED, WHT); }
        V2 r = q - V2{1.2f, 0}; if (sc > 0 && r.x > -0.62f) { V3 k = vgrad(r, hx(0x3c4a86), hx(0x7a86c0), 0.8f, -0.4f); fill(k, r.y + 0.4f, hx(0x4a3a5c)); for (int i = 0; i < 5; i++) { V2 o{-0.44f + 0.22f * i, 0.36f + 0.05f * (i % 2) + 0.012f * (float)std::sin(t * 2 + i)}; text(k, r, rl::QM, o, 0.42f, hx(0xa9b6f0), 0.7f); } Face g; g.look = {-0.7f, -0.2f}; brain(k, r, {0.2f, 0.06f}, 1.5f, t, g); Face m; m.look = {0.9f, 0.1f}; m.open = false; V2 b{-0.28f, -0.55f}; mama(k, r, b, 1.35f, t, {0.15f, 0.43f}, {-0.1f, 0.25f}, m); ink(k, std::max(rbox((r - b) * (1 / 1.35f), {0, 0.25f}, {0.075f, 0.15f}, 0.02f), -std::fabs((r.x - b.x) / 1.35f) + 0.024f) * 1.35f, WHT, 0.003f); lensS(k, r, {0.08f + 0.012f * (float)std::sin(t * 1.5), 0.17f}, 0.1f); ink(k, len(r - b - V2{0.15f, 0.43f} * 1.35f) - 0.024f, SKIN, 0.003f); tag(k, r, rl::T_SECRET, {0.2f, 0.33f}, SP(rl::SECRET + 0.3, 0.5, t) * 1.25f, YEL, INK); c = k; }
        break; }
    case 7: {  // and you?
        klass(c, p, t, false); sunburst(c, p, {0, -0.05f}, (float)t * 0.25f, 0.8f, 1.1f, WHT); float a = E(rl::YOU + 0.5, rl::YOU + 1.1, t) * (1 - E(rl::CMT - 0.2, rl::CMT + 0.2, t)); Face f; f.look = {0, 0}; f.open = t < rl::YOU; f.happy = t > rl::CMT; float w = 0.02f * (float)std::sin(t * 8) * (t > rl::CMT);
        yKid(c, p, {-0.37f, -0.5f}, 1.1f, t, RIYA, yawnAt(t, rl::YOU + 1.0, 2.4), f); yKid(c, p, {0.37f, -0.5f}, 1.1f, t, MOHAN, yawnAt(t, rl::YOU + 1.3, 2.2), f); yKid(c, p, {0, -0.55f}, 1.75f, t, CHIKU, a, f, t < rl::YOU + 0.5 ? V2{0.12f, 0.2f} : V2{0.12f, 0.3f + w}, {-0.1f, 0.13f});
        say(c, p, rl::T_YOU, {0.0f, 0.36f}, {0.0f, 0.24f}, SP(rl::YOU, 0.5, t) * 1.15f); for (int i = 0; i < 3; i++) if (a > 0.5f) { float u = (float)std::fmod(t * 0.5 + i * 0.33, 1.0); fill(c, std::fabs(len(p - V2{0, -0.05f}) - 0.1f - 0.35f * u) - 0.004f, hx(0x7a4fb0), 0.35f * (1 - u)); } (void)HP;
        break; }
    }
}
static V3 pixel(const St& s, float x, float y) {
    V2 P{x, y}; float z = 1 + 0.07f * s.push; V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c; drawScene(c, p, s); finishLook(c, P, s.t);
    drawUI(c, P, s.t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out54/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
