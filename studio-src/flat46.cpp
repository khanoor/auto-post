// s46 "Popcorn phoot-ta kyun hai?" - story reel. Makku, a kernel of maize, is afraid of the hot pan. A tiny drop of water inside him turns
// to steam, the pressure rises behind the hard hull and PHATAAK, his soft inside puffs out: the heat he feared made him popcorn.
#include "story.hpp"
#include "timeline46.hpp"
#include "reel46.hpp"
using namespace tl;
static St prep(int f) { return prepStory(f, SC, END); }
static const V3 CORN = hx(0xf6b22a), CORND = hx(0xd98a18), TIP = hx(0xffedc0), STARCH = hx(0xffe9b0), PUFF = hx(0xfffaf0), PUFFD = hx(0xf3dfae), IRON = hx(0x3c4150), IROND = hx(0x262a36), DROPC = hx(0x4aa8ee), KIT = hx(0xffd9a8);

static float sdKernel(V2 q) { return smin(len(V2{q.x, (q.y - 0.03f) * 1.05f}) - 0.125f, len(q - V2{0, -0.105f}) - 0.045f, 0.11f); }
static void limbs(V3& c, V2 q, float s, double t, float up, V3 col, float foot) {  // stick arms and legs; up = arms raised 0..1
    for (int k = -1; k <= 1; k += 2) {
        V2 sh{k * 0.11f, 0.0f}, hd = sh + rot(V2{k * 0.075f, 0}, k * (-0.75f + 1.75f * up + 0.12f * (float)std::sin(t * 7 + k)));
        fill(c, (sdSeg(q, sh, hd) - 0.007f) * s, INK); ink(c, (len(q - hd) - 0.0135f) * s, col, 0.0025f);
        V2 hp{k * 0.03f, foot}, ft{k * 0.043f, foot - 0.06f};
        fill(c, (sdSeg(q, hp, ft) - 0.007f) * s, INK); ink(c, ell(q, ft + V2{k * 0.01f, 0}, {0.022f, 0.012f}) * s, hx(0xc0392b), 0.0025f);
    }
}
static void makku(V3& c, V2 p, V2 o, float s, double t, Face f, float up = 0, float hot = 0, float sq = 0, bool lim = true, bool sweat = false) {
    V2 q = (p - o) * (1.f / s); q.y *= 1 + sq; q.x *= 1 - 0.6f * sq;
    if (len(q) > 0.33f) return;
    if (lim) limbs(c, q, s, t, up, CORN, -0.13f);
    float d = sdKernel(q);
    ink(c, d * s, mix(CORN, hx(0xf0582a), hot));
    fill(c, std::max(d + 0.004f, q.y + 0.085f + 1.5f * q.x * q.x) * s, TIP);
    fill(c, std::max(d + 0.008f, -(len(q - V2{-0.025f, 0.05f}) - 0.128f)) * s, CORND, 0.55f);
    fill(c, ell(rot(q - V2{-0.065f, 0.09f}, -0.7f), {0, 0}, {0.03f, 0.013f}) * s, WHT, 0.75f);
    f.sep = 0.042f; f.er = 0.023f; f.ey = 0.035f; f.my = -0.01f; f.mw = 0.021f; f.blink = std::max(f.blink, blinkAt(t, 0.4));
    if (f.blink >= 1) {  // eyes squeezed shut: > <
        for (int k = -1; k <= 1; k += 2) { V2 e{k * 0.042f, 0.035f}; fill(c, std::min(sdSeg(q, e + V2{k * 0.018f, 0.016f}, e - V2{k * 0.012f, 0}), sdSeg(q, e - V2{k * 0.012f, 0}, e + V2{k * 0.018f, -0.016f})) * s - 0.005f * s, INK); }
        for (int k = -3; k < 3; k++) fill(c, sdSeg(q, {k * 0.01f, -0.014f + 0.007f * (k & 1)}, {(k + 1) * 0.01f, -0.014f + 0.007f * ((k + 1) & 1)}) * s - 0.0035f * s, INK);
    } else face(c, q, s, f);
    if (sweat) for (int k = 0; k < 2; k++) { float u = (float)std::fmod(t * 0.9 + k * 0.5, 1.0); ink(c, sdDrop(q, V2{(k ? 1 : -1) * (0.12f + 0.05f * u), 0.12f - 0.07f * u}, 0.013f) * s, hx(0x8fd4ff), 0.002f, 1 - u); }
}
static const V2 PF[8] = {{0, 0.02f}, {-0.09f, 0.05f}, {0.09f, 0.055f}, {-0.05f, 0.12f}, {0.055f, 0.125f}, {-0.085f, -0.045f}, {0.085f, -0.04f}, {0.0f, -0.075f}};
static const float PR[8] = {0.1f, 0.066f, 0.068f, 0.068f, 0.064f, 0.06f, 0.062f, 0.058f};
static float sdPuff(V2 q, float grow) {  // grow 0..1: the lobes swell out one after another
    float d = 1e9f; for (int i = 0; i < 8; i++) { float g = clampf(grow * 2.2f - 0.15f * i, 0, 1); g = g * (1.3f - 0.3f * g); if (g > 0.02f) d = smin(d, len(q - PF[i] * g) - PR[i] * g, 0.012f); }
    return d;
}
static void puff(V3& c, V2 p, V2 o, float s, double t, const Face* fp, float grow = 1, float up = 0.8f, float a = 0) {  // a popped popcorn
    V2 q = rot(p - o, -a) * (1.f / s);
    if (len(q) > 0.34f) return;
    if (fp && grow > 0.8f) limbs(c, q, s, t, up, PUFF, -0.11f);
    float d = sdPuff(q, grow);
    ink(c, d * s, PUFF);
    if (d < 0) for (int i = 1; i < 8; i++) fill(c, std::max({d + 0.006f, std::fabs(len(q - PF[i] * grow - V2{0.012f, 0.012f}) - PR[i] * 0.8f) - 0.004f, dot(q - PF[i] * grow, PF[i] * -1.f) - 0.0f}) * s, PUFFD, 0.9f);
    ink(c, std::max(ell(q, {0.02f, -0.095f}, {0.05f, 0.028f}), d) * s, CORND, 0.0025f);
    if (fp) { Face f = *fp; f.sep = 0.042f; f.er = 0.022f; f.ey = 0.03f; f.my = -0.015f; f.mw = 0.022f; f.blink = blinkAt(t, 0.4); face(c, q, s, f); }
}
static void pan(V3& c, V2 p, V2 o, float w, bool front) {  // kadhaai: draw back part, then what is in it, then the front
    V2 q = p - o; float h = w * 0.5f;
    if (!front) {
        for (int k = -1; k <= 1; k += 2) ink(c, std::fabs(len(q - V2{k * (w + 0.035f), 0.005f}) - 0.036f) - 0.011f, IRON, 0.003f);
        ink(c, ell(q, {0, 0}, {w, w * 0.17f}), IRON); ink(c, ell(q, {0, -0.004f}, {w * 0.94f, w * 0.135f}), IROND, 0.002f);
    } else {
        float rim = ell(q, {0, 0}, {w, w * 0.17f}), bowl = std::max(ell(q, {0, 0}, {w, h}), q.y);
        float d = std::max(bowl, -std::max(rim, -1.f)); (void)d;
        float fr = std::max(ell(q, {0, 0}, {w, h}), q.y + w * 0.155f * std::sqrt(std::max(0.f, 1 - sq(q.x / w))));
        ink(c, fr, IRON, 0.004f);
        fill(c, std::max(fr + 0.012f, std::fabs(len(V2{q.x / w, q.y / h} - V2{0.05f, 0.08f}) - 0.86f) * h - 0.006f + (q.x > -0.1f * w ? 1.f : 0.f)), hx(0x6a7288), 0.8f);
    }
}
static void kitchen(V3& c, V2 p, double t) {
    c = vgrad(p, hx(0xffe2ba), KIT, 0.8f, -0.3f);
    if (p.y < 0.46f && p.y > -0.28f) { float gx = std::fabs(std::fmod(p.x + 3.f, 0.16f) - 0.08f), gy = std::fabs(std::fmod(p.y + 3.f, 0.16f) - 0.08f); fill(c, 0.0025f - (0.08f - std::max(gx, gy)) > 0 ? -1.f : 1.f, hx(0xf0bd85), 0.8f); }
    ink(c, p.y + 0.44f, hx(0xb8643c)); fill(c, std::fabs(p.y + 0.455f) - 0.012f, hx(0x8a4526));
}
static void stove(V3& c, V2 p, V2 o, float w, double t, float h) {
    ink(c, rbox(p, o + V2{0, -0.02f}, {w, 0.02f}, 0.008f), hx(0x5a6072), 0.003f);
    for (int k = -2; k <= 2; k++) flame(c, p, o + V2{k * w * 0.36f, -0.002f}, h * (1 - 0.12f * std::abs(k)), t, k * 1.3f);
}
static void cutaway(V3& c, V2 p, V2 o, float s, float hot, float sh) {  // the kernel sliced open: hull ring, soft starch
    V2 q = (p - o) * (1.f / s); float d = sdKernel(q) * s;
    ink(c, d, mix(CORN, hx(0xf0582a), hot), 0.0045f + sh);
    ink(c, d + 0.028f, STARCH, 0.0025f);
    for (int i = 0; i < 26; i++) fill(c, std::max(len(q - V2{(float)rnd(i, 3) * 0.24f - 0.12f, (float)rnd(i, 4) * 0.28f - 0.13f}) * s - 0.008f, d + 0.036f), hx(0xf5cf80), 0.8f);
}
static void drawScene(V3& c, V2 p, const St& s) {
    double t = s.t;
    switch (s.sc) {
    case 0: {  // friends jump, Makku trembles
        kitchen(c, p, t);
        V2 po{0, -0.13f}; float w = 0.42f;
        stove(c, p, {0, -0.44f}, 0.3f, t, 0.13f);
        pan(c, p, po, w, false);
        for (int i = 0; i < 9; i++) {  // popping friends: calm at first, wild from "uchhal rahe the"
            double st = i < 2 ? 0.8 + 0.8 * i : rl::JUMP + 0.22 * (i - 2), T = 1.25, u = (t - st) / T; if (u < 0) { if (i > 2) { ink(c, len(p - po - V2{-0.32f + 0.08f * i, -0.02f}) - 0.024f, CORN, 0.003f); } continue; }
            int n = (int)u; float f = (float)(u - n); float x0 = -0.32f + 0.64f * (float)rnd(i, 5 + n), x1 = -0.32f + 0.64f * (float)rnd(i, 6 + n);
            V2 o = po + V2{x0 + (x1 - x0) * f, 0.02f + (0.32f + 0.2f * (float)rnd(i, 7 + n)) * 4 * f * (1 - f)};
            puff(c, p, o, 0.36f, t, nullptr, 1, 0, (float)t * 3 + i);
            if (f < 0.25f) text(c, p, rl::T_PHAT2, {x0 * 0.9f, po.y + 0.2f + 0.3f * f + 0.05f * (i % 3)}, 0.6f + 1.4f * f, RED, 1 - f * 3.f);
        }
        Face f; f.sad = true; f.look = {(float)std::sin(t * 3.5), 0.7f}; if (t > rl::WHAT) f.open = talk(t, rl::WHAT, V[0] + D[0]);
        makku(c, p, po + V2{0.007f * (float)std::sin(t * 34), 0.1f}, 0.92f, t, f, 0.55f, 0, 0, true, true);
        pan(c, p, po, w, true);
        text(c, p, rl::QM, {0.2f, 0.12f}, SP(rl::WHAT, 0.5, t) * 1.2f, RED);
        break; }
    case 1: {  // meet Makku
        c = vgrad(p, hx(0xffe9b8), hx(0xf7b45a), 0.8f, -0.5f);
        sunburst(c, p, {0, 0.02f}, (float)t * 0.2f, 0.45f, 0.95f, hx(0xfff4c8));
        ground(c, p, -0.4f, hx(0xd98a3c)); shadow(c, p, {0, -0.4f}, 0.3f);
        float tk = E(rl::HARD, rl::HARD + 0.2, t) * (1 - E(rl::SECRET - 0.2, rl::SECRET, t)), kn = tk * std::fabs((float)std::sin((t - rl::HARD) * 9));
        Face f; f.happy = t < rl::HARD - 0.3; f.look = t > rl::SECRET ? V2{0, -1} : V2{-0.9f, 0.1f};
        makku(c, p, {0, 0.03f + 0.012f * std::fabs((float)std::sin(t * 3))}, 1.95f, t, f, t < rl::HARD - 0.3 ? 0.9f : 0.1f);
        if (tk > 0) {  // knuckle knocks on the hull
            V2 h{-0.33f + 0.03f * kn, 0.1f}; ink(c, sdSeg(p, h, {-0.62f, 0.02f}) - 0.035f, BLUE, 0.003f); ink(c, len(p - h) - 0.045f, SKIN, 0.003f); for (int k = 0; k < 3; k++) fill(c, sdSeg(p, h + V2{0.045f, -0.02f + 0.02f * k}, h + V2{0.03f, -0.02f + 0.02f * k}) - 0.002f, INK);
            for (int k = -1; k <= 1; k++) fill(c, sdSeg(p, h + rot(V2{0.07f, 0}, k * 0.7f + 1.2f), h + rot(V2{0.1f, 0}, k * 0.7f + 1.2f)) - 0.004f, INK, kn);
        }
        tag(c, p, rl::T_HARD, {0.35f, 0.32f}, SP(rl::HARD + 0.1, 0.5, t) * 1.05f, CREAM, INK);
        float g = SP(rl::SECRET, 0.6, t);
        if (g > 0) { V2 o{0, -0.12f}; glow(c, p, o, 0.2f, WHT, g); ink(c, len(p - o) - 0.075f * g, NAVY, 0.004f); text(c, p, rl::QM, o + V2{0, 0.004f}, g * (0.95f + 0.07f * (float)std::sin(t * 7)), YEL); }
        break; }
    case 2: {  // a drop of water inside
        c = vgrad(p, hx(0xffe9b8), hx(0xf7b45a), 0.8f, -0.5f);
        V2 o{0, 0.05f}; float z = 2.25f + 0.25f * s.u;
        sunburst(c, p, o, (float)t * 0.2f, 0.4f, 0.95f, hx(0xfff4c8));
        cutaway(c, p, o, z, 0, 0);
        float a = SP(rl::DROP - 0.25, 0.7, t); V2 dp = o + V2{0, 0.0f + 0.012f * (float)std::sin(t * 3)};
        if (a > 0) {
            glow(c, p, dp, 0.24f, hx(0xbfe6ff), a);
            ink(c, sdDrop(p, dp, 0.085f * a), DROPC); fill(c, ell(p, dp + V2{-0.035f, 0.02f}, {0.012f, 0.025f}), WHT, 0.8f * a);
            Face f; f.happy = std::fmod(t, 2.0) > 1.0; f.blink = blinkAt(t); face(c, (p - dp) * (1 / (0.72f * a)), 0.72f * a, f);
            for (int i = 0; i < 6; i++) { V2 k = dp + rot(V2{0.17f, 0}, i * 1.047f + (float)t * 0.5f); float r = 0.012f * (0.6f + 0.4f * (float)std::sin(t * 6 + i * 2)); fill(c, std::fabs(p.x - k.x) * std::fabs(p.y - k.y) * 60 + len(p - k) - r * 1.4f, WHT, a); }
        }
        tag(c, p, rl::T_DROP, {0, -0.33f}, SP(rl::DROP + 0.3, 0.5, t) * 1.15f, DROPC, WHT);
        break; }
    case 3: {  // drop -> steam, hull holds
        float ht = E(V[3], rl::HULL, t);
        c = vgrad(p, mix(hx(0xffe9b8), hx(0xffc08a), ht), mix(hx(0xf7b45a), hx(0xd9542e), ht), 0.8f, -0.5f);
        for (int k = -3; k <= 3; k++) flame(c, p, {k * 0.15f, -0.52f}, 0.17f + 0.05f * ht + 0.02f * (k & 1), t, k * 1.7f);
        V2 o{0.0f, 0.1f}; float z = 1.95f, st = E(rl::STEAM, rl::STEAM + 1.8, t), push_ = E(rl::OUTW, rl::OUTW + 0.4, t);
        V2 sh{0.004f * push_ * (float)std::sin(t * 37), 0.004f * push_ * (float)std::cos(t * 31)};
        cutaway(c, p, o + sh, z * (1 + 0.02f * push_ * std::fabs((float)std::sin(t * 8))), 0.45f * ht, 0.006f * E(rl::HULL, rl::HULL + 0.3, t));
        float r = 0.075f * (1 - st);
        if (r > 0.01f) { V2 dp = o + V2{0.004f * (float)std::sin(t * 25), -0.01f}; ink(c, sdDrop(p, dp, r), DROPC, 0.0035f); Face f; f.open = st > 0; f.look = {0, 0.5f}; face(c, (p - dp) * (0.105f / r), r / 0.105f, f); }
        for (int i = 0; i < 9; i++) {  // steam puffs with grumpy faces hit the hull from inside
            float a = E(rl::STEAM + 0.17 * i, rl::STEAM + 0.5 + 0.17 * i, t); if (a <= 0) continue;
            float ang = i * 2.4f + (float)t * 0.5f, b = 0.45f + 0.55f * std::fabs((float)std::sin(t * (1.8 + push_ * 2.4) + i * 1.3));
            V2 m = o + V2{std::cos(ang) * 0.135f * b, 0.03f + std::sin(ang) * 0.14f * b};
            ink(c, sdCloud(p, m, 0.026f * a), WHT, 0.0025f);
            if (i % 3 == 0) { Face f; f.cheek = 0; f.sad = push_ > 0.5f; f.blink = 0; face(c, (p - m) * (1 / 0.3f), 0.3f, f); }
        }
        if (push_ > 0) for (int i = 0; i < 6; i++) { V2 d = rot(V2{1, 0}, i * 1.047f + 0.5f); float u = 0.02f * (float)std::sin(t * 8); arrow(c, p, o + d * (0.29f + u), o + d * (0.37f + u), 0.007f, RED, push_); }
        thermo(c, p, {-0.45f, -0.05f}, 0.34f, 0.15f + 0.8f * ht, RED);
        tag(c, p, rl::T_STEAM, {0.4f, 0.4f}, SP(rl::STEAM + 0.7, 0.5, t) * 1.05f, WHT, INK);
        tag(c, p, rl::T_HULL, {0.0f, -0.27f}, SP(rl::HULL, 0.5, t) * 1.1f, CORN, INK);
        break; }
    case 4: {  // the pressure rises
        float pr = E(V[4], SC[5], t);
        c = vgrad(p, mix(hx(0xffb070), hx(0xe0452a), pr), mix(hx(0xd9542e), hx(0x7a1a1a), pr), 0.8f, -0.5f);
        for (int k = -3; k <= 3; k++) flame(c, p, {k * 0.16f, -0.52f}, 0.2f + 0.02f * (k & 1), t, k * 1.7f);
        float sh = 0.004f + 0.014f * pr; V2 o{-0.1f + sh * (float)std::sin(t * 43), -0.02f + sh * (float)std::cos(t * 37)};
        Face f; f.sad = t < rl::YELL; f.open = t >= rl::YELL; f.look = {(float)std::sin(t * 20) * 0.5f, 0.3f};
        for (int k = 0; k < 10; k++) { float u = (float)std::fmod(t * 1.4 + k * 0.37, 1.0); V2 d = rot(V2{1, 0}, k * 0.628f + 0.3f); if (pr > 0.35f) ink(c, sdCloud(p, o + d * (0.27f + 0.13f * u), 0.017f), WHT, 0.002f, (1 - u) * pr); }
        makku(c, p, o, 1.5f * (1 + 0.13f * pr), t, f, 0.7f, 0.15f + 0.65f * pr, 0.03f * (float)std::sin(t * 30) * pr, true, true);
        V2 g{0.37f, 0.02f};  // pressure gauge
        ink(c, len(p - g) - 0.125f, GREY, 0.004f); ink(c, len(p - g) - 0.105f, WHT, 0.0025f);
        for (int k = 0; k <= 8; k++) { float a = 3.9f - k * 0.585f; V3 cc = k < 4 ? GRN : k < 6 ? YEL : RED; fill(c, sdSeg(p, g + rot(V2{0.076f, 0}, a), g + rot(V2{0.094f, 0}, a)) - 0.006f, cc); }
        fill(c, sdSeg(p, g, g + rot(V2{0.078f, 0}, 3.9f - 4.6f * pr + 0.07f * (float)std::sin(t * 31) * pr)) - 0.006f, RED); fill(c, len(p - g) - 0.014f, INK);
        tag(c, p, rl::T_PRESS, g + V2{0, -0.17f}, SP(V[4] + 0.2, 0.5, t) * 1.05f, INK, WHT);
        say(c, p, rl::T_NO, {0.05f, 0.42f}, {-0.02f, 0.2f}, SP(rl::NOMORE, 0.4, t) * (1 + 0.03f * (float)std::sin(t * 25)));
        break; }
    case 5: {  // PHATAAK!
        double u = t - rl::POP; float b = u < 0 ? 0.f : 1.f, sh = u < 0 ? 0.f : 0.03f * (float)std::max(0.0, 1 - u / 0.6);
        p = p + V2{sh * (float)std::sin(t * 80), sh * (float)std::cos(t * 67)};
        c = b > 0 ? vgrad(p, hx(0xffd35a), hx(0xff8a2a), 0.8f, -0.5f) : vgrad(p, hx(0x5a1414), hx(0x2a0a10), 0.8f, -0.5f);
        V2 o{0, 0.02f};
        if (b <= 0) {
            Face f; f.blink = 1; float q = E(SC[5], rl::POP, t);
            glow(c, p, o, 0.55f, hx(0xff7a2a), 0.4f + 0.6f * q);
            makku(c, p, o + V2{0.012f * (float)std::sin(t * 70), 0}, 1.7f + 0.15f * q, t, f, 0.f, 0.9f, 0.16f * q);
        } else {
            sunburst(c, p, o, (float)t * 0.5f, 0.9f, 1.3f, hx(0xfff2b0));
            float st = 0.6f * std::min(1.f, (float)u * 5) * (1 - E(rl::SPLIT, rl::SPLIT + 0.5, t));
            if (st > 0.01f) { V2 q = p - o; float a = std::atan2(q.y, q.x), rr = st * (0.62f + 0.7f * std::fabs(std::fmod(a / (float)PI * 7 + 14.f, 1.f) - 0.5f)); ink(c, (len(q) - rr) * 0.6f, hx(0xffe9a0), 0.004f); }
            float gr = 0.5f * std::min(1.f, (float)u * 4) + 0.5f * E(rl::SPLIT, rl::SOFT + 1.5, t);
            for (int i = 0; i < 9; i++) {  // pieces of hull fly off, slowly
                float v = 1 - std::exp(-(float)u * 2.2f); V2 d = rot(V2{0.62f * v + 0.05f, 0}, i * 0.698f + 0.2f); V2 m = o + d + V2{0, -0.05f * (float)(u * u)}; V2 q = rot(p - m, (float)t * 2 + i);
                ink(c, std::max(len(q) - 0.055f, -(len(q - V2{0.02f, 0.02f}) - 0.056f)), CORN, 0.003f);
            }
            Face f; f.happy = t > rl::SOFT + 1; f.open = !f.happy; f.look = {0, -0.5f};
            puff(c, p, o, 1.35f + 0.75f * gr, t, &f, gr, 1);
            for (int i = 0; i < 6; i++) { float w = (float)std::fmod(u * 0.8 + i / 6.0, 1.0); ink(c, sdCloud(p, o + rot(V2{0.33f + 0.2f * w, 0}, i * 1.047f + 0.4f), 0.025f), WHT, 0.002f, (1 - w) * (float)(u < 3 ? 1 : 0)); }
            text(c, p, rl::T_PHAT, {0, 0.42f}, SP(rl::POP, 0.35, t) * (1 - E(rl::SOFT - 0.3, rl::SOFT, t)) * (1 + 0.04f * (float)std::sin(t * 30)), RED);
            tag(c, p, rl::T_SOFT, {0.33f, -0.3f}, SP(rl::SOFT + 0.2, 0.5, t) * 1.05f, CREAM, INK);
        }
        break; }
    case 6: {  // the mirror
        kitchen(c, p, t); shadow(c, p, {-0.22f, -0.43f}, 0.22f);
        V2 mo{0.27f, -0.02f};
        ink(c, sdSeg(p, mo + V2{-0.09f, -0.3f}, mo + V2{-0.14f, -0.42f}) - 0.012f, WOOD, 0.003f); ink(c, sdSeg(p, mo + V2{0.09f, -0.3f}, mo + V2{0.14f, -0.42f}) - 0.012f, WOOD, 0.003f);
        float md = ell(p, mo, {0.21f, 0.34f}); ink(c, md, WOOD, 0.004f);
        float mi = ell(p, mo, {0.183f, 0.313f}); ink(c, mi, hx(0xbfe3f2), 0.003f);
        float w = E(rl::WOW, rl::WOW + 0.3, t); float hop = 0.05f * w * std::fabs((float)std::sin((t - rl::WOW) * 6));
        Face f; f.look = {0.9f, 0.1f}; f.open = t > rl::WOW && t < rl::CLOUD; f.happy = t >= rl::CLOUD;
        if (mi < 0) { V3 in = c; Face g = f; g.look.x = -0.9f; puff(in, p, mo + V2{0.0f, -0.09f + hop}, 0.95f, t, &g, 1, w); for (int k = 0; k < 2; k++) fill(in, std::fabs(p.x - mo.x + (p.y - mo.y) * 0.7f + 0.16f + 0.05f * k) - 0.011f, WHT, 0.45f); c = mix(c, in, cov(mi + 0.002f)); }
        puff(c, p, {-0.22f, -0.21f + hop}, 1.2f, t, &f, 1, 0.2f + 0.8f * w);
        float a = SP(rl::CLOUD, 0.6, t); V2 o{-0.2f, 0.31f + 0.008f * (float)std::sin(t * 2)};
        think(c, p, o, 0.135f, {-0.2f, 0.03f}, a);
        text(c, p, rl::T_WOW, o + V2{0, -0.05f}, a, BLUE); if (a > 0) { Face g; g.happy = true; face(c, (p - o - V2{0, 0.055f}) * (1 / 0.9f), 0.9f, g); }
        break; }
    case 7: {  // popcorn party
        c = vgrad(p, hx(0xff9a5a), hx(0xffd98a), 0.8f, -0.4f);
        sunburst(c, p, {0, 0.05f}, (float)t * 0.3f, 0.75f, 1.2f, hx(0xfff0b8));
        fill(c, p.y + 0.4f, hx(0xc0583a)); fill(c, std::fabs(p.y + 0.4f) - 0.003f, INK);
        for (int i = 0; i < 7; i++) { float u = (float)std::fmod(t * 0.55 + i / 7.0, 1.0); V2 o{-0.48f + 0.16f * i, -0.1f + 0.55f * 4 * u * (1 - u) * (0.6f + 0.4f * (float)rnd(i, 2))}; puff(c, p, o, 0.3f, t, nullptr, 1, 0, (float)t * 2 + i); }
        for (int r = 0; r < 3; r++) for (int i = 0; i < 6 - r; i++) puff(c, p, {-0.25f + 0.05f * r + 0.1f * i, -0.08f + 0.055f * r}, 0.42f, t, nullptr, 1, 0, i * 1.7f + r);
        float hop = 0.045f * std::fabs((float)std::sin(t * 5)); Face f; f.happy = true;
        puff(c, p, {0, 0.17f + hop}, 1.15f, t, &f, 1, 1);
        V2 tb[4] = {{-0.3f, -0.08f}, {0.3f, -0.08f}, {0.22f, -0.44f}, {-0.22f, -0.44f}}; float d = sdPoly(tb, 4, p);  // striped tub
        ink(c, d - 0.004f, WHT, 0.004f); float xx = p.x / (0.22f + 0.08f * (p.y + 0.44f) / 0.36f);
        fill(c, std::max(d, 0.0f - (std::fmod(xx * 3.5f + 10.f, 1.f) < 0.5f ? 1.f : -1.f)), RED); fill(c, std::fabs(d - 0.002f) - 0.003f, INK);
        for (int i = 0; i < 7; i++) { V2 m{-0.27f + 0.09f * i, -0.07f}; ink(c, len(p - m) - 0.046f, i % 2 ? RED : WHT, 0.003f); }
        for (int k = 0; k < 2; k++) { Face g; g.happy = k; float X = k ? 0.42f : -0.42f; puff(c, p, {X, -0.29f + 0.03f * std::fabs((float)std::sin(t * 5 + 1 + k))}, 0.72f, t + k, &g, 1, 0.9f); }
        break; }
    }
}
static V3 pixel(const St& s, float x, float y) {
    V2 P{x, y}; float z = 1 + 0.07f * s.push; V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c; drawScene(c, p, s); finishLook(c, P, s.t);
    drawUI(c, P, s.t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out46/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
