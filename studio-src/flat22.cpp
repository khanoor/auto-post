// s22 "Bijli pehle, awaaz baad mein kyun?" - flat explainer. Character: Kaalu Baadal (a storm cloud).
#include "flat.hpp"
#include "timeline22.hpp"
#include "reel22.hpp"
using namespace tl;

struct St { double t; int sc; float lt, push; };
static St prep(int f) {
    St s; s.t = f / 24.0; s.sc = sceneOf(s.t, SC, NL); s.lt = (float)(s.t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, s.t);
    return s;
}
static const V3 CLOUD = hx(0x6f7891);
static void kaalu(V3& c, V2 p, V2 ctr, float w, double t, Face f, V3 col = CLOUD, bool body = true, bool fc = true) {
    float d = sdCloud(p, ctr, w);
    if (d > 0.02f) return;
    if (body) { ink(c, d, col); fill(c, std::max(d, -(p.y - (ctr.y - w * 0.4f))), col * 0.85f, 0.6f); }
    if (!fc) return;
    f.blink = std::fmod(t, 2.8) < 0.12 ? (float)std::sin(PI * std::fmod(t, 2.8) / 0.12) : 0.f;
    face(c, (p - (ctr + V2{0, -w * 0.15f})) * (0.1f / w), w / 0.1f, f);
}
static Face cf() { Face f; f.sep = 0.05f; f.er = 0.022f; f.ey = 0.02f; f.my = -0.03f; f.mw = 0.025f; return f; }
// zig-zag lightning bolt from a downwards
static float boltD(V2 p, V2 a, float L, int seed) {
    float d = 1e9f; V2 prev = a;
    for (int i = 1; i <= 6; i++) {
        V2 nx = a + V2{(i % 2 ? 1.f : -1.f) * 0.04f * (float)(0.5 + rnd(i, seed)), -L * i / 6.f};
        if (i == 6) nx.x = a.x;
        d = std::min(d, sdSeg(p, prev, nx) - 0.012f * (1 - i / 8.f));
        prev = nx;
    }
    return d;
}
static float flash(double t, double t0) { float g = (float)(t - t0); return g < 0 ? 0.f : (g < 0.08f ? 1.f : std::max(0.f, 1 - (g - 0.08f) / 0.25f)); }
static void rings(V3& c, V2 p, V2 o, double t0, double t, float speed, int n, float al = 0.8f) {
    for (int i = 0; i < n; i++) {
        float g = (float)(t - t0 - i * 0.35);
        if (g <= 0) continue;
        float r = 0.04f + speed * g;
        float ang = std::atan2(p.y - o.y, p.x - o.x);
        if (std::fabs(ang + 0.5f) > 0.9f) continue;
        fill(c, std::fabs(len(p - o) - r) - 0.005f, WHT, al * (1 - sstep(0.4f, 0.9f, r)));
    }
}
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push;
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c;
    switch (s.sc) {
    case 0: {
        float fl = flash(t, PH[0][1]) + flash(t, PH[0][1] + 0.35) * 0.6f;
        c = mix(vgrad(p, hx(0x141a33), hx(0x33405e)), hx(0xdde6ff), fl * 0.55f);
        for (int i = 0; i < 2; i++) ink(c, sdCloud(p, V2{-0.35f + 0.7f * i, 0.4f}, 0.07f), hx(0x4b5570), 0.003f);
        if (t > PH[0][1] && t < PH[0][1] + 0.6) ink(c, boltD(p, {0.02f, 0.02f}, 0.4f, 7), YEL, 0.003f);
        hills(c, p, -0.35f, hx(0x23304a)); ground(c, p, -0.42f, hx(0x1e2a3e));
        Face f = cf(); f.look = {0.3f, -0.6f}; f.open = t > PH[0][1] && t < PH[0][2] + 1.0;
        kaalu(c, p, {0, 0.12f + 0.01f * (float)std::sin(t * 2)}, 0.14f * (0.9f + 0.1f * (float)spring(-0.2, 0.9, t)), t, f);
        rings(c, p, {0, 0.0f}, PH[0][2] - 0.1, t, 0.25f, 3);
        tag(c, p, rl::T_GAD, {0.24f, -0.15f}, SP(PH[0][2], 0.5, t), CREAM, INK);
        break; }
    case 1: {  // ice bits collide inside the cloud
        float fl = flash(t, PH[1][1]);
        c = mix(vgrad(p, hx(0x141a33), hx(0x33405e)), hx(0xdde6ff), fl * 0.5f);
        Face f = cf(); f.sep = 0.08f; f.my = -0.05f; f.open = t > PH[1][1];
        kaalu(c, p, {0, 0.1f}, 0.24f, t, f, hx(0x7c86a0), true, false);
        for (int i = 0; i < 14; i++) {
            float a = (float)(rnd(i, 101) * 2 * PI) + (float)t * (0.8f + (float)rnd(i, 102));
            V2 o = V2{0, -0.02f} + V2{std::cos(a) * 0.32f * (float)rnd(i, 103), std::sin(a * 1.3f) * 0.07f};
            V2 q = rot(p - o, (float)t * 2 + i);
            float d = std::max(std::fabs(q.x) * 0.87f + std::fabs(q.y) * 0.5f, std::fabs(q.y)) - 0.014f;
            ink(c, d, hx(0xe6f4ff), 0.002f);
            if (std::fmod(t * 1.7 + rnd(i, 104), 1.0) < 0.08) fill(c, len(p - o) - 0.02f, YEL, 0.8f);
        }
        kaalu(c, p, {0, 0.1f}, 0.24f, t, f, hx(0x7c86a0), false, true);
        if (t > PH[1][1] && t < PH[1][1] + 0.8) ink(c, boltD(p, {0.0f, -0.05f}, 0.45f, 11), YEL, 0.003f);
        ground(c, p, -0.45f, hx(0x1e2a3e));
        break; }
    case 2: {  // light is super fast: 7.5 times around the Earth in a second
        c = vgrad(p, hx(0x0f1330), hx(0x242a58));
        stars(c, p, {0, 0}, 0.8f, 0, (float)t);
        V2 ec{0.05f, -0.05f};
        earth(c, p, ec, 0.17f, t);
        float a = (float)(t - V[2]) * 2 * (float)PI * 1.5f;  // a visible fraction of the real 7.5 laps/s
        for (int k = 0; k < 10; k++) {
            float ak = a - k * 0.12f;
            V2 q = ec + V2{std::cos(ak) * 0.27f, std::sin(ak) * 0.27f};
            fill(c, len(p - q) - 0.02f * (1 - k / 11.f), YEL, 1 - k / 10.f);
        }
        fill(c, std::fabs(len(p - ec) - 0.27f) - 0.002f, YEL, 0.35f);
        Face f = cf(); f.happy = true;
        kaalu(c, p, {-0.33f, 0.36f}, 0.07f, t, f);
        break; }
    case 3: {  // sound is slow
        c = vgrad(p, hx(0x1c2442), hx(0x3a4668));
        Face f = cf(); f.look = {1, -0.3f};
        kaalu(c, p, {-0.3f, 0.3f}, 0.1f, t, f);
        rings(c, p, {-0.25f, 0.22f}, V[3] + 0.3, t, 0.12f, 6, 0.9f);
        hills(c, p, -0.33f, hx(0x2b3a52)); ground(c, p, -0.42f, hx(0x22304a));
        // a snail carrying the "AAWAZ" sign: slow!
        V2 sn{-0.3f + 0.1f * (float)(t - SC[3]), -0.3f};
        { V2 q = (p - sn) * 0.5f; float k = 2.f;
          ink(c, rbox(q, {0.02f, -0.015f}, {0.08f, 0.018f}, 0.018f) * k, hx(0xb9d36a), 0.003f);
          ink(c, (len(q - V2{0.0f, 0.04f}) - 0.05f) * k, hx(0xd9894a), 0.003f);
          fill(c, (std::fabs(len(q - V2{0.0f, 0.04f}) - 0.025f) - 0.004f) * k, hx(0x9a5a2a));
          ink(c, (sdSeg(q, {0.08f, -0.01f}, {0.1f, 0.05f}) - 0.006f) * k, hx(0xb9d36a), 0.002f);
          fill(c, (len(q - V2{0.1f, 0.055f}) - 0.01f) * k, INK); }
        tag(c, p, rl::T_SOUND, sn + V2{0.0f, 0.24f}, SP(V[3] + 0.4, 0.5, t), CREAM, INK);
        break; }
    case 4: {  // the race
        c = vgrad(p, hx(0x1c2442), hx(0x3a4668));
        float fin = 0.4f;
        for (int l = 0; l < 2; l++) {
            float ly = l ? -0.22f : 0.12f;
            ink(c, rbox(p, {0, ly}, {0.52f, 0.06f}, 0.02f), hx(0x2b335a), 0.003f);
            for (int k = 0; k < 8; k++) fill(c, sdBox(p - V2{-0.45f + 0.12f * k, ly}, {0.025f, 0.003f}), WHT, 0.4f);
            for (int k = 0; k < 6; k++) fill(c, sdBox(p - V2{fin + 0.012f * (k % 2), ly - 0.05f + 0.02f * k}, {0.006f, 0.01f}), (k % 2) ? INK : WHT);
            tag(c, p, l ? rl::T_SOUND : rl::T_LIGHT, {-0.38f, ly + 0.1f}, 1, l ? CREAM : YEL, INK);
        }
        float u = (float)(t - (V[4] + 0.3));
        float lx = u < 0 ? -0.45f : std::min(fin + 0.03f, -0.45f + u * 4.0f);
        ink(c, boltD(rot(p - V2{lx, 0.12f}, -1.57f) + V2{lx, 0.12f}, {lx, 0.12f + 0.06f}, 0.12f, 5), YEL, 0.003f);
        V2 sn{-0.45f + std::max(0.f, u) * 0.03f, -0.22f};
        rings(c, p, sn, V[4] + 0.3, t, 0.03f, 4, 0.9f);
        fill(c, len(p - sn) - 0.025f, WHT);
        if (lx >= fin) sunburst(c, p, {fin, 0.12f}, (float)t, 0.5f, 0.25f);
        break; }
    case 5: {  // count the seconds
        c = vgrad(p, hx(0x1c2442), hx(0x46557d));
        sunburst(c, p, {0, 0.05f}, (float)t * 0.3f, SP(SC[5], 0.8, t) * 0.6f, 1.2f, hx(0xffd75a));
        Face f = cf(); f.happy = t < PH[5][3]; f.open = t >= PH[5][3] && t < PH[5][4];
        kaalu(c, p, {0, 0.12f}, 0.15f, t, f);
        if (std::fmod(t - SC[5], 3.0) < 0.5) ink(c, boltD(p, {0.05f, -0.02f}, 0.3f, 3), YEL, 0.003f);
        hills(c, p, -0.4f, hx(0x2b3a52));
        tag(c, p, rl::T_RULE, {0, -0.3f}, SP(PH[5][1], 0.6, t), YEL, INK);
        break; }
    }
    finishLook(c, P, t);
    drawUI(c, P, t, s.sc, SC[s.sc], rl::BAN, rl::CAPS, rl::CARDS, rl::PILLS);
    return c;
}
int main(int argc, char** argv) { return runFlat(argc, argv, "out22/text.bin", rl::TX, prep, [](const St& s, float x, float y) { return pixel(s, x, y); }); }
