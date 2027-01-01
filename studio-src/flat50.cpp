// s50 "Pyaaz kaatne par aansu kyun?" - story reel. Golu finds Mummy crying and wants to know who did it: an onion! Cutting it lets out a gas that
// stings the eyes, tears wash it away, and an onion kept in the fridge lets out less.
#include "story2.hpp"
#include "timeline50.hpp"
#include "reel50.hpp"
using namespace tl;
static St prep(int f) { return prepStory(f, SC, END); }
static void counter(V3& c, V2 p, float y) {  // kitchen counter in front of whoever stands behind it
    fill(c, p.y - (y - 0.3f), hx(0xb97a4c));    ink(c, rbox(p, {0, y - 0.19f}, {0.7f, 0.15f}, 0.004f), hx(0xd98b4a), 0.004f); for (int k = -2; k <= 2; k++) { ink(c, rbox(p, {k * 0.24f, y - 0.19f}, {0.105f, 0.115f}, 0.01f), hx(0xe9a465), 0.003f); fill(c, rbox(p, {k * 0.24f + 0.07f, y - 0.16f}, {0.006f, 0.03f}, 0.005f), INK); }
    ink(c, rbox(p, {0, y - 0.022f}, {0.7f, 0.022f}, 0.004f), hx(0xf3f0ea), 0.004f);
}
static void board(V3& c, V2 p, V2 o, float w) { ink(c, rbox(p, o, {w, 0.014f}, 0.008f), WOOD, 0.0035f); }
static void knife(V3& c, V2 p, V2 o, float s, float a) {
    V2 q = rot(p - o, -a) * (1 / s); if (len(q) > 0.4f) return; V2 b[4] = {{-0.2f, 0.018f}, {0.0f, 0.022f}, {0.0f, -0.026f}, {-0.16f, -0.022f}}; ink(c, sdPoly(b, 4, q) * s, hx(0xdfe5ee), 0.0035f); fill(c, (sdSeg(q, {-0.17f, 0.008f}, {-0.01f, 0.01f}) - 0.003f) * s, WHT); ink(c, rbox(q, {0.055f, 0.002f}, {0.06f, 0.019f}, 0.012f) * s, hx(0x3a3f55), 0.0035f);
}
static void glove(V3& c, V2 p, V2 o, float s, float dir) {  // a little hand
    if (s <= 0.02f) return; V2 q = (p - o) * (1 / s); q.x *= dir; if (len(q) > 0.15f) return; float d = len(q) - 0.04f; for (int k = 0; k < 4; k++) { float a = 1.05f + 0.34f * k; d = std::min(d, sdSeg(q, {0, 0}, V2{std::cos(a), std::sin(a)} * (0.078f - 0.004f * std::fabs(k - 1.5f))) - 0.0125f); } d = std::min(d, sdSeg(q, {0, 0}, {0.064f, 0.012f}) - 0.013f); ink(c, d * s, SKIN, 0.0035f);
}
static void fridge(V3& c, V2 p, V2 o, float s, float open) {  // o = bottom middle
    V2 q = (p - o) * (1 / s); if (q.x < -0.75f || q.x > 0.3f || q.y < -0.05f || q.y > 0.85f) return;
    float d = rbox(q, {0, 0.39f}, {0.21f, 0.39f}, 0.03f); ink(c, d * s, hx(0x7fc4d8), 0.0045f);
    float in = rbox(q, {0, 0.3f}, {0.18f, 0.27f}, 0.015f);
    if (open > 0.02f) { ink(c, in * s, hx(0xeefaff), 0.003f); for (int k = 0; k < 2; k++) fill(c, std::max(in, std::fabs(q.y - 0.21f - 0.18f * k) - 0.006f) * s, hx(0xa9cfdd)); glow(c, q, {0, 0.45f}, 0.3f, WHT, 0.7f);
        static const V3 BC[3] = {hx(0xd9473c), hx(0xf6c445), hx(0x6ab04a)}; for (int k = 0; k < 3; k++) { ink(c, rbox(q, {-0.11f + 0.1f * k, 0.085f + 0.03f * (k % 2)}, {0.03f, 0.05f + 0.03f * (k % 2)}, 0.012f) * s, BC[k], 0.003f); } }
    ink(c, rbox(q, {0, 0.68f}, {0.18f, 0.075f}, 0.015f) * s, hx(0x8fd0e2), 0.003f); fill(c, rbox(q, {0.14f, 0.66f}, {0.007f, 0.035f}, 0.006f) * s, DGREY);
    float w = 0.18f * std::cos(open * 1.9f); V2 hinge{-0.18f, 0}; float x0 = hinge.x, x1 = hinge.x + 2 * w; float xm = (x0 + x1) * 0.5f, hw = std::fabs(x1 - x0) * 0.5f; float dd = rbox(q, {xm, 0.3f}, {std::max(0.012f, hw), 0.27f}, 0.012f); ink(c, dd * s, open > 0.5f ? hx(0xd6eef5) : hx(0x8fd0e2), 0.004f); if (open < 0.5f) fill(c, rbox(q, {x1 - 0.04f, 0.42f}, {0.007f, 0.05f}, 0.006f) * s, DGREY);
}
static void snow(V3& c, V2 p, V2 o, float r, float a) { for (int k = 0; k < 3; k++) { V2 d{std::cos(k * 1.047f) * r, std::sin(k * 1.047f) * r}; fill(c, sdSeg(p, o - d, o + d) - 0.0035f, hx(0x4aa8e0), a); } }
static void puffUp(V3& c, V2 p, V2 o, double t, int n, float al, float H, float W, float dash, int sd) {
    for (int k = 0; k < n; k++) { float u = (float)std::fmod(t * 0.42 + rnd(k, 3 + sd), 1.0); V2 m = o + V2{(float)(rnd(k, 5 + sd) - 0.5) * W + 0.03f * std::sin(u * 8 + k), H * u}; float r = 0.02f + 0.04f * u, a = al * std::sin(u * (float)PI); if (len(p - m) > r * 2.2f) continue; gas(c, p, m, r, a * (1 - 0.75f * dash), t, k); if (dash > 0) { V2 q = p - m; float an = std::atan2(q.y, q.x); fill(c, std::max(std::fabs(len(q) - r) - 0.0026f, std::sin(an * 7) > 0 ? -1.f : 1.f), hx(0x4d6a1c), a * dash); } }
}
static void drawScene(V3& c, V2 p, const St& s) {
    double t = s.t;
    switch (s.sc) {
    case 0: {
        kitchen2(c, p, t, false); window2(c, p, {-0.33f, 0.3f}, {0.11f, 0.1f}, false, t); shelf(c, p, {0.37f, 0.33f}, 0.16f);
        V2 m{0.14f, -0.53f}; float ms = 1.38f; Face f; bool see = t > rl::RUN + 1.0; f.sad = !see; f.look = see ? V2{-0.9f, -0.5f} : V2{0, -0.8f}; float cut = 0.03f * std::max(0.f, (float)std::sin(t * 7)) * (1 - E(rl::RUN + 0.8, rl::RUN + 1.0, t));
        woman(c, p, m, ms, t, MUMMY, {0.1f, 0.27f + cut}, {-0.04f, 0.26f}, f);
        for (int k = -1; k <= 1; k += 2) tears(c, p, m + V2{k * 0.036f, 0.462f} * ms, ms * 0.95f, t + k * 0.13, 1.f, 0.13f);
        counter(c, p, -0.2f); board(c, p, {0.16f, -0.19f}, 0.17f); halfOnion(c, p, {0.1f, -0.105f}, 0.62f); for (int k = 0; k < 3; k++) { V2 o{0.2f + 0.035f * k, -0.168f}; ink(c, std::max(std::fabs(len(p - o) - 0.024f) - 0.005f, o.y - 0.006f - p.y), ONIL, 0.0025f); } knife(c, p, {0.27f, -0.13f + cut * ms}, 0.85f, 0.15f);
        puffUp(c, p, {0.06f, -0.06f}, t, 4, 0.34f, 0.2f, 0.1f, 0, 0);
        if (t > rl::RUN) { float in = E(rl::RUN, rl::RUN + 1.25, t); V2 g{-0.8f + 0.47f * in, -0.49f + 0.03f * std::fabs((float)std::sin(t * 13)) * (1 - in)}; Face k; k.look = {0.9f, 0.7f}; k.open = talk(t, rl::RUN + 1.3, V[0] + D[0]) || in < 1; float up = E(rl::WHO - 0.5, rl::WHO - 0.2, t); kid(c, p, g, 1.12f, t, GOLU, V2{0.1f, 0.17f} + V2{0.01f, 0.13f} * up, V2{-0.09f, 0.14f} + V2{0, 0.12f} * (1 - in), k); }
        say(c, p, rl::T_WHO, {-0.24f, 0.13f}, {-0.3f, -0.03f}, SP(rl::WHO - 0.1, 0.5, t) * 1.05f);
        break; }
    case 1: {  // the culprit
        kitchen2(c, p, t, false); shelf(c, p, {-0.33f, 0.4f}, 0.16f); float on = E(rl::THIS - 0.2, rl::THIS + 0.15, t); sunburst(c, p, {0.27f, -0.02f}, (float)t * 0.3f, on, 0.5f, hx(0xfff3c0));
        V2 m{-0.2f, -0.88f}; float ms = 1.9f; Face f; f.happy = on < 0.5f; f.look = {0.9f, -0.3f}; f.open = on > 0.5f && talk(t, rl::THIS, V[1] + D[1]); woman(c, p, m, ms, t, MUMMY, V2{0.1f, 0.3f} + V2{0.09f, 0.1f} * on, {-0.1f, 0.25f}, f); for (int k = -1; k <= 1; k += 2) tears(c, p, m + V2{k * 0.036f, 0.462f} * ms, ms * 0.9f, t * 0.8 + k * 0.13, 0.8f * (1 - on), 0.11f);
        counter(c, p, -0.24f); board(c, p, {0.27f, -0.23f}, 0.2f); Face o; o.look = {-0.9f, 0.5f}; o.sad = on > 0.5f; o.happy = false; float jump = 0.05f * std::fabs((float)std::sin((t - rl::THIS) * 8)) * on * (1 - E(rl::THIS + 0.4, rl::THIS + 0.9, t)); pyaazu(c, p, {0.27f, -0.045f + jump}, 1.3f, t, &o);
        tag(c, p, rl::T_PYAAZ, {0.27f, 0.36f}, SP(rl::THIS + 0.05, 0.5, t) * 1.35f, RED, WHT);
        break; }
    case 2: {  // no hands!
        kitchen2(c, p, t, false); window2(c, p, {-0.02f, 0.4f}, {0.1f, 0.085f}, false, t); counter(c, p, -0.24f); board(c, p, {0.235f, -0.23f}, 0.2f); Face o; o.look = {-0.8f, 0.3f}; if (t > rl::HAND) o.happy = std::fmod(t, 2.0) > 1.2; pyaazu(c, p, {0.235f, -0.045f}, 1.3f, t, &o);
        Face k; k.look = {0.9f, 0.1f}; k.open = s.lt < 0.9f || talk(t, rl::HOW, V[2] + D[2]); float scr = (float)std::sin(t * 12) * 0.012f; kid(c, p, {-0.28f, -0.52f}, 1.5f, t, GOLU, t > rl::HAND && t < rl::HOW ? V2{0.14f, 0.26f} : V2{0.085f, 0.36f + scr}, {-0.09f, 0.13f}, k);
        for (int k2 = -1; k2 <= 1; k2 += 2) { float a = SP(rl::HAND + 0.35 + 0.1 * k2, 0.5, t); V2 g{0.235f + k2 * 0.205f, 0.02f}; glove(c, p, g, 1.05f * a, (float)k2); cross(c, p, g + V2{0, 0.015f}, 0.075f, SP(rl::HAND + 0.9, 0.45, t)); }
        tag(c, p, rl::T_HAND, {0.235f, 0.33f}, SP(rl::HAND + 0.3, 0.5, t) * (1 - E(rl::HOW - 0.2, rl::HOW, t)) * 1.15f, CREAM, INK); text(c, p, rl::QM, {-0.28f, 0.3f}, SP(rl::HOW, 0.5, t) * 1.4f, RED);
        break; }
    case 3: {  // the cut lets a gas out
        c = vgrad(p, hx(0xfff3dc), hx(0xf7d6b8), 0.8f, -0.5f); sunburst(c, p, {0, -0.12f}, (float)t * 0.15f, 0.35f, 0.9f, WHT); fill(c, p.y + 0.36f, hx(0xc98a54)); fill(c, std::fabs(p.y + 0.36f) - 0.003f, INK); ink(c, rbox(p, {0, -0.345f}, {0.47f, 0.028f}, 0.014f), WOOD, 0.004f);
        float cut = E(rl::CUT + 0.25, rl::CUT + 0.5, t), sp = E(rl::CUT + 0.45, rl::CUT + 0.95, t), inv = E(rl::INVIS, rl::INVIS + 0.5, t);
        if (sp <= 0) { Face o; o.look = {0.3f, 0.95f}; o.open = t > rl::CUT - 0.2; pyaazu(c, p, {0, -0.13f}, 1.7f, t, &o); }
        else for (int k = -1; k <= 1; k += 2) halfOnion(c, p, {k * 0.235f * sp, -0.125f}, 1.55f, k * 0.14f * sp);
        puffUp(c, p, {0, -0.08f}, t, 16, E(rl::CUT + 0.5, rl::CUT + 1.1, t), 0.55f, 0.62f, inv, 1);
        float ky = 0.33f - 0.05f * (1 - E(V[3], rl::CUT, t)) - 0.42f * cut + 1.7f * E(rl::CUT + 0.7, rl::CUT + 1.2, t); knife(c, p, {0.24f, ky}, 1.9f, 0.05f);
        tag(c, p, rl::T_GAS, {0.0f, 0.2f}, SP(rl::CUT + 1.2, 0.5, t) * 1.5f, GASC, INK); tag(c, p, rl::T_INVIS, {0, 0.1f}, SP(rl::INVIS, 0.5, t) * 1.3f, CREAM, INK);
        break; }
    case 4: {  // up into the eye
        c = vgrad(p, hx(0xfbe3d0), hx(0xf3c3a6), 0.8f, -0.5f); float b = E(rl::BURN - 0.1, rl::BURN + 0.5, t); fill(c, -1.f, hx(0xf07a5a), 0.3f * b * (0.8f + 0.2f * (float)std::sin(t * 9)));
        V2 eo{0.12f, 0.18f}; V2 sh{0.006f * b * (float)std::sin(t * 37), 0}; ink(c, rbox(rot(p - eo - V2{-0.0f, 0.245f} - sh, 0.06f - 0.16f * b), {0, 0}, {0.24f, 0.023f}, 0.022f), HAIR, 0.003f); bigEye(c, p, eo + sh, 1.5f, t, b, V2{-0.8f, -0.8f} * (1 - b), 0.42f * b * (0.7f + 0.3f * (float)std::sin(t * 8)));
        halfOnion(c, p, {-0.34f, -0.3f}, 1.0f, 0.25f); halfOnion(c, p, {-0.14f, -0.35f}, 0.8f, -0.3f);
        for (int k = 0; k < 11; k++) { float u = (float)std::fmod(t * 0.5 + k / 11.0, 1.0); if (t - V[4] < u * 1.6 - 0.6) continue; V2 a{-0.28f, -0.2f}; V2 m = a + (eo + V2{-0.16f, -0.08f} - a) * u + V2{-0.08f * std::sin(u * 3.14f) + 0.03f * std::sin(u * 11 + k), 0.05f * std::sin(u * 7 + k * 2.f)}; gas(c, p, m, 0.03f + 0.025f * u, 1.4f * std::sin(std::min(1.f, u * 1.15f) * (float)PI), t, k); }
        for (int k = 0; k < 6; k++) { float a = 0.5f + k * 1.05f; V2 d{std::cos(a), std::sin(a) * 0.62f}; float u = (float)std::fmod(t * 1.5 + k * 0.3, 1.0); fill(c, sdSeg(p, eo + d * (0.42f + 0.05f * u), eo + d * (0.49f + 0.05f * u)) - 0.006f, RED, b * (1 - u)); }
        tag(c, p, rl::T_BURN, {0.25f, -0.2f}, SP(rl::BURN + 0.1, 0.5, t) * 1.4f, RED, WHT); tag(c, p, rl::T_GAS, {-0.34f, 0.02f}, SP(V[4] + 0.5, 0.5, t) * 1.2f, GASC, INK);
        break; }
    case 5: {  // wash it away
        c = vgrad(p, hx(0xfbe3d0), hx(0xf3c3a6), 0.8f, -0.5f); float w = E(rl::TEAR - 0.1, rl::TEAR + 0.6, t), red = 1 - 0.8f * E(rl::TEAR + 0.4, V[5] + D[5], t);
        for (int k = -1; k <= 1; k += 2) {
            V2 eo{k * 0.27f, 0.1f}; ink(c, rbox(rot(p - eo - V2{0, 0.18f}, k * (0.12f - 0.25f * w)), {0, 0}, {0.15f, 0.018f}, 0.017f), HAIR, 0.003f); bigEye(c, p, eo, 0.98f, t + k * 0.02, red, {-k * 0.5f, t < rl::WASH ? 0.3f : -0.5f}, 0.2f * (1 - w));
            if (w > 0) for (int j = 0; j < 7; j++) { float u = (float)std::fmod(t * 0.85 + j * 0.43 + k * 0.07, 1.0); V2 m = eo + V2{-0.13f + 0.045f * j + 0.008f * std::sin(u * 9), -0.09f - 0.34f * u * u}; ink(c, sdDrop(p, m, 0.024f), hx(0x6fc0ff), 0.003f, w * std::min(1.f, 5 * (1 - u))); fill(c, len(p - m - V2{-0.008f, 0.004f}) - 0.005f, WHT, w * std::min(1.f, 5 * (1 - u))); }
        }
        for (int k = 0; k < 8; k++) { V2 m{-0.44f + 0.126f * k, 0.06f + 0.1f * (float)std::sin(k * 2.3)}; m.y -= 0.55f * w * w * (1 + 0.3f * (k % 3)); gas(c, p, m + V2{0.012f * (float)std::sin(t * 2 + k), 0}, 0.036f, 1.1f * (1 - w), t, k); }
        sea(c, p, -0.62f + 0.26f * E(rl::TEAR, V[5] + D[5] + 0.3, t), t, hx(0x6fc0ff));
        say(c, p, rl::T_WASH, {0, 0.42f}, {0.0f, 0.2f}, SP(rl::WASH, 0.5, t) * 1.3f, hx(0xdff2ff), hx(0x1f5fa8));
        break; }
    case 6: {  // the fridge trick
        float cmp = E(rl::COLD - 0.3, rl::COLD + 0.05, t); V2 q = p + V2{1.2f * cmp, 0};
        if (cmp < 1 && q.x < 0.6f) {
            kitchen2(c, q, t, false); float op = E(rl::FRIDGE - 0.5, rl::FRIDGE, t) * (1 - E(rl::COLD - 0.75, rl::COLD - 0.35, t)); float go = E(rl::FRIDGE + 0.1, rl::FRIDGE + 0.9, t); fridge(c, q, {0.25f, -0.45f}, 1.13f, op);
            Face k; k.happy = s.lt > 0.3f && s.lt < 1.2f; k.look = {0.9f, 0.1f}; V2 kb{-0.2f, -0.5f}; V2 hr = V2{0.1f, 0.25f} + V2{0.04f, 0.03f} * go; kid(c, q, kb, 1.35f, t, GOLU, hr, {-0.09f, go < 1 ? 0.2f : 0.12f}, k);
            V2 a = kb + V2{0.11f, 0.29f} * 1.35f, e{0.27f, -0.095f}; V2 m = a + (e - a) * go + V2{0, 0.1f * std::sin(go * (float)PI)}; if (op > 0.25f || go < 0.5f) { Face o; o.happy = go < 0.9f; o.open = go >= 0.9f; pyaazu(c, q, m, 0.72f - 0.1f * go, t, &o, go); if (go > 0.9f) for (int i = 0; i < 4; i++) snow(c, q, m + V2{-0.11f + 0.07f * i, 0.17f + 0.03f * (float)std::sin(t * 3 + i * 2)}, 0.013f, op); }
            { float bl = SP(V[6] + 0.9, 0.5, t) * (1 - E(rl::FRIDGE - 0.2, rl::FRIDGE, t)); if (bl > 0.01f) { V2 o{-0.2f, 0.36f}; V2 g = (p - o) * (1 / (bl * 1.2f)); ink(c, std::min(len(g) - 0.055f, rbox(g, {0, -0.06f}, {0.024f, 0.025f}, 0.008f)) * bl, hx(0xffe066), 0.0035f); for (int i = 0; i < 7; i++) { float an = -0.3f + i * 0.62f; V2 d{std::cos(an), std::sin(an)}; fill(c, (sdSeg(g, d * 0.075f, d * 0.1f) - 0.005f) * bl, SAFF); } } }
            tag(c, q, rl::T_COLD, {-0.2f, 0.36f}, SP(rl::FRIDGE + 1.0, 0.5, t) * 1.1f, hx(0xdff2ff), INK);
        }
        V2 r = q - V2{1.2f, 0}; if (cmp > 0 && r.x > -0.62f) {
            fill(c, -1.f, r.x < 0 ? hx(0xf9b98a) : hx(0xa9dcf5)); fill(c, p.y + 0.34f, r.x < 0 ? hx(0xc97a4a) : hx(0x5f9fc4)); fill(c, std::fabs(r.x) - 0.005f, INK); float l = E(rl::LESS - 0.2, rl::LESS + 0.3, t);
            puffUp(c, r, {-0.28f, -0.12f}, t, 12, 1.f, 0.5f, 0.3f, 0, 2); puffUp(c, r, {0.28f, -0.12f}, t, 2, 0.8f, 0.34f, 0.12f, 0, 4);
            halfOnion(c, r, {-0.28f, -0.2f}, 1.15f); halfOnion(c, r, {0.28f, -0.2f}, 1.15f); fill(c, sdOnion((r - V2{0.28f, -0.2f}) * (1 / 1.15f)) * 1.15f, hx(0x7fb8f0), 0.28f); for (int i = 0; i < 4; i++) snow(c, r, {0.13f + 0.1f * i, 0.02f + 0.05f * (i % 2) + 0.02f * (float)std::sin(t * 2 + i)}, 0.018f, 1);
            tag(c, r, rl::T_HOT, {-0.28f, -0.4f}, 1.05f, CREAM, INK); tag(c, r, rl::T_CHILL, {0.28f, -0.4f}, 1.05f, CREAM, INK);
            tag(c, r, rl::T_MORE, {-0.28f, 0.42f}, 1.2f, RED, WHT); tag(c, r, rl::T_LESS, {0.28f, 0.42f}, SP(rl::LESS, 0.5, t) * (1.2f + 0.1f * l), GRN, WHT);
        }
        break; }
    case 7: {  // everybody is happy
        kitchen2(c, p, t, false); sunburst(c, p, {0, 0.02f}, (float)t * 0.25f, 0.8f, 1.1f, hx(0xfff3c0)); Face f; f.happy = true; float up = 0.02f * (float)std::sin(t * 7);
        woman(c, p, {0.24f, -0.5f}, 1.3f, t, MUMMY, {0.13f, 0.44f + up}, {-0.12f, 0.3f}, f); Face k; k.happy = t < rl::HOME || t > rl::CMT; k.look = {0, 0}; kid(c, p, {-0.17f, -0.5f}, 1.35f, t, GOLU, {0.11f, 0.3f - up}, {-0.11f, 0.31f + up}, k);
        Face o; o.happy = std::fmod(t, 2.4) > 1.0; float hop = 0.06f * std::fabs((float)std::sin(t * 4)); pyaazu(c, p, {-0.43f, -0.36f + hop}, 0.66f, t, &o); for (int i = 0; i < 5; i++) { float u = (float)std::fmod(t * 0.35 + i * 0.2, 1.0); heart(c, p, {-0.36f + 0.18f * i + 0.02f * (float)std::sin(t * 2 + i), 0.12f + 0.36f * u}, 0.024f, hx(0xff6f8f), std::sin(u * (float)PI)); }
        break; }
    }
}
static V3 pixel(const St& s, float x, float y) {
    V2 P{x, y}; float z = 1 + 0.07f * s.push; V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c; drawScene(c, p, s); finishLook(c, P, s.t);
    drawUI(c, P, s.t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out50/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
