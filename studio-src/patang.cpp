// "Khargosh ki Patang" - watercolour storybook: transparent washes, pigment pooling, granulation, pen lines.
#include "common.hpp"
#include "timeline14.hpp"
using namespace tl;
const V3 PEN{0.22f, 0.17f, 0.20f};
static const V2 TREEC{0.08f, 0.15f};
static inline float S(double a, double b, double t) { return (float)ss(a, b, t); }
static inline float E(double a, double b, double t) { return (float)ease(a, b, t); }
static float groundY(float x) { return -0.38f + 0.06f * std::cos(x * 3.f + 0.4f) + 0.015f * std::sin(x * 11.f); }
static float el(V2 q, V2 c, V2 r) { V2 d = q - c; return (len(V2{d.x / r.x, d.y / r.y}) - 1) * std::min(r.x, r.y); }
static V2 bez(V2 a, V2 c, V2 b, float u) { return a * ((1 - u) * (1 - u)) + c * (2 * u * (1 - u)) + b * (u * u); }

struct St {
    double t; V2 bunny; float bHop, bSad, bTumble, bFace, bOnHead;
    V2 kite; float kAng; bool attached; V2 paw;
    V2 gBody, gHead; float gIn, gSmile;
    float rainbow, gust;
};

static St prep(int f) {
    St s{}; double t = f / 24.0; s.t = t;
    s.gust = S(GUST - 0.3, GUST, t) * (1 - S(SNAP + 0.8, SNAP + 1.5, t));
    // giraffe: walks in from the right, stretches to the tree, lowers its head to the bunny, lifts it up
    s.gIn = E(GIR_IN0, GIR_IN1, t);
    s.gBody = {0.7f - 0.37f * s.gIn, -0.06f};
    V2 hTree{0.11f, 0.22f}, hLow{0.03f, -0.19f}, hHigh{0.15f, 0.25f};
    V2 hRest = s.gBody + V2{-0.1f, 0.3f};
    s.gHead = hRest;
    if (t > GIR_IN1 - 0.6) s.gHead = hRest + (hTree - hRest) * E(GIR_IN1 - 0.6, GRAB, t);
    if (t > GRAB + 0.2) s.gHead = hTree + (hLow - hTree) * E(GRAB + 0.2, LOWER1, t);
    if (t > CLIMB1) s.gHead = hLow + (hHigh - hLow) * E(CLIMB1, RAISE1, t);
    s.gHead.y += 0.008f * (float)std::sin(t * 2.3);
    s.gSmile = 1;
    // bunny
    float x0 = -0.2f;
    float bx = x0 + 0.04f * E(0, RUN1, t);
    s.bHop = t < RUN1 ? 0.03f * std::fabs((float)std::sin(t * 9)) : 0.f;
    if (t > CHASE0) { bx = -0.25f + 0.15f * E(CHASE0, TRIP, t); if (t < TRIP) s.bHop = 0.035f * std::fabs((float)std::sin(t * 10)); }
    s.bunny = {bx, groundY(bx)};
    if (t > TRIP && t < TRIP + 0.5) { float u = (float)((t - TRIP) / 0.5); s.bTumble = u * 6.283f; s.bunny.x += 0.05f * u; s.bHop = 0.06f * std::sin(u * (float)PI); }
    if (t >= TRIP + 0.5) s.bunny.x += 0.05f;
    s.bSad = S(SAD0, SAD0 + 0.3, t) * (1 - S(GIVE - 0.2, GIVE, t));
    if (t > HOP && t < HOP + 0.4) s.bHop = 0.07f * (float)std::sin(PI * (t - HOP) / 0.4);
    s.bFace = 1;
    if (t > CLIMB0) {
        V2 a = s.bunny, top = s.gHead + V2{-0.005f, 0.05f};
        float u = E(CLIMB0, CLIMB1, t);
        s.bunny = a + (top - a) * u; s.bHop = 0.12f * std::sin(u * (float)PI);
        s.bOnHead = u;
        if (t > CLIMB1) { s.bunny = s.gHead + V2{-0.005f, 0.05f}; s.bHop = 0.01f * std::fabs((float)std::sin(t * 6)); }
    }
    s.paw = s.bunny + V2{0.035f, 0.07f + s.bHop};
    // kite
    s.attached = t < SNAP || t > GIVE;
    float sway = 0.03f * (float)std::sin(t * 1.7) + 0.02f * (float)std::sin(t * 3.1);
    V2 flyOff{0.18f + sway, 0.5f};
    if (t < RUN1) flyOff = V2{-0.05f, 0.1f} + (V2{0.18f, 0.5f} - V2{-0.05f, 0.1f}) * E(0.2, RUN1, t);
    if (t < SNAP) { s.kite = s.paw + flyOff + V2{0.06f * s.gust, 0.03f * s.gust}; s.kAng = 0.15f * (float)std::sin(t * 2.2) + 0.3f * s.gust; }
    else if (t < GRAB) {
        V2 a = V2{-0.25f, groundY(-0.25f)} + V2{0.035f, 0.07f} + V2{0.18f, 0.5f};
        V2 stuck = TREEC + V2{-0.04f, 0.1f};
        float u = E(SNAP, STUCK, t);
        s.kite = bez(a, V2{0.4f, 0.65f}, stuck, u) + V2{0.02f * std::sin((float)t * 7) * (1 - u), 0};
        s.kAng = (float)std::sin(t * 6) * 0.6f * (1 - u) + 0.4f * u;
        if (t > STUCK) s.kAng = 0.4f + 0.05f * (float)std::sin(t * 5);
    } else if (t < GIVE) { s.kite = s.gHead + V2{-0.03f, 0.05f}; s.kAng = 0.2f; }
    else {
        V2 near = s.paw + V2{0.06f, 0.08f};
        V2 high = s.paw + V2{-0.15f + sway, 0.38f};
        s.kite = near + (high - near) * E(GIVE + 0.3, CLIMB0, t);
        if (t > CLIMB1) s.kite = s.paw + V2{-0.22f + sway, 0.22f + 0.05f * E(CLIMB1, RAISE1, t)};
        s.kAng = -0.2f + 0.15f * (float)std::sin(t * 2.5);
    }
    s.rainbow = E(RAINBOW0, RAINBOW0 + 2.0, t);
    return s;
}

struct WC {
    V3 c; V2 p; float gran, tooth;
    void wash(float d, V3 col, float dens = 0.85f, int seed = 0, float wobble = 0.010f) {
        float dw = d + wobble * (fbm(p * 7.f + V2{seed * 3.7f, seed * 1.3f}, 3) - 0.5f) * 2.f;
        if (dw > 0.004f) return;
        float a = sstep(0.003f, -0.003f, dw);
        float edge = dw < 0 ? std::exp(dw / 0.010f) : 1.f;
        float amt = clampf(a * dens * (0.72f + 0.45f * edge) * (0.82f + 0.36f * gran), 0, 1);
        c = c * mix(V3{1, 1, 1}, col, amt);
    }
    void pen(float d, float w = 0.0018f) {
        float br = sstep(0.25f, 0.45f, noise(p * 60.f));
        float a = sstep(0.0012f, -0.0012f, std::fabs(d) - w * (0.6f + 0.6f * br));
        c = mix(c, PEN, a * 0.85f);
    }
    void gouache(float d, V3 col = {0.99f, 0.99f, 1.0f}, float o = 0.95f) { c = mix(c, col, sstep(0.002f, -0.002f, d) * o); }
};

static void bunnyDraw(WC& w, const St& s) {
    V2 q = w.p - (s.bunny + V2{0, s.bHop});
    if (std::fabs(q.x) > 0.14f || q.y < -0.04f || q.y > 0.22f) return;
    V2 c{0, 0.05f};
    q = rot(q - c, -s.bTumble) + c;
    // ears (droop when sad)
    for (int sg : {-1, 1}) {
        float droop = s.bSad * (0.9f + 0.2f * sg);
        V2 base{0.02f + 0.018f * sg, 0.13f};
        V2 eq = rot(q - base, -droop * sg * 0.f - (sg > 0 ? droop : -droop * 0.3f) - 0.15f * sg);
        float ear = el(eq, {0, 0.045f}, {0.016f, 0.05f});
        w.wash(ear, {0.9f, 0.88f, 0.92f}, 0.6f, 50 + sg, 0.002f);
        w.wash(el(eq, {0, 0.045f}, {0.007f, 0.035f}), {1.0f, 0.7f, 0.78f}, 0.7f, 52 + sg, 0.001f);
        w.pen(ear, 0.0012f);
    }
    float body = el(q, {-0.005f, 0.045f}, {0.05f, 0.045f});
    float head = len(q - V2{0.03f, 0.1f}) - 0.04f;
    float bh = std::min(body, head);
    w.wash(bh, {0.88f, 0.86f, 0.9f}, 0.55f, 55, 0.003f);
    w.wash(el(q, {-0.03f, 0.03f}, {0.03f, 0.025f}), {0.75f, 0.74f, 0.85f}, 0.4f, 56, 0.004f);   // soft shadow
    w.pen(bh, 0.0013f);
    w.gouache(len(q - V2{-0.055f, 0.04f}) - 0.016f);   // tail puff
    w.pen(len(q - V2{-0.055f, 0.04f}) - 0.016f, 0.001f);
    // face
    V2 ec{0.045f, 0.108f};
    if (s.bSad > 0.5f) w.pen(std::max(std::fabs(len(q - ec - V2{0, -0.008f}) - 0.008f), -(q.y - ec.y + 0.004f)), 0.0012f);
    else { w.wash(len(q - ec) - 0.007f, {0.1f, 0.08f, 0.12f}, 1.f, 57, 0.f); w.gouache(len(q - ec - V2{0.002f, 0.003f}) - 0.002f); }
    w.wash(len(q - V2{0.068f, 0.095f}) - 0.006f, {1.0f, 0.55f, 0.65f}, 0.9f, 58, 0.f);
    w.wash(len(q - V2{0.04f, 0.088f}) - 0.01f, {1.0f, 0.65f, 0.7f}, 0.35f, 59, 0.002f);
    w.pen(s.bSad > 0.5f ? std::max(std::fabs(len(q - V2{0.06f, 0.07f}) - 0.008f), q.y - 0.072f) * -1.f + 0.0f
                        : std::max(std::fabs(len(q - V2{0.058f, 0.088f}) - 0.009f), q.y - 0.086f), 0.001f);
    // paw holding the string
    w.wash(len(q - V2{0.035f, 0.07f}) - 0.011f, {0.92f, 0.9f, 0.94f}, 0.5f, 60, 0.001f);
}

static void giraffeDraw(WC& w, const St& s) {
    if (s.gIn <= 0.001f && s.t < GIR_IN0) return;
    V2 p = w.p;
    V3 ochre{0.98f, 0.78f, 0.38f}, spot{0.7f, 0.42f, 0.2f};
    V2 b = s.gBody;
    float walk = (s.t > GIR_IN0 && s.t < GIR_IN1) ? (float)std::sin(s.t * 6) : 0.f;
    // legs
    float legs = 1e9f;
    for (int i = 0; i < 4; i++) { float lx = b.x - 0.1f + i * 0.066f, sw = 0.02f * walk * (i % 2 ? 1 : -1); legs = std::min(legs, sdSeg(p, {lx, b.y - 0.04f}, {lx + sw, groundY(lx) - 0.01f}) - 0.014f); }
    w.wash(legs, ochre, 0.7f, 70, 0.002f); w.pen(legs, 0.0012f);
    // neck from shoulder to head (slight curve)
    V2 sh = b + V2{-0.1f, 0.05f};
    V2 mid = (sh + s.gHead) * 0.5f + V2{0.03f, 0.03f + 0.1f * sstep(0.1f, -0.15f, s.gHead.y - sh.y)};
    float neck = 1e9f; V2 prev = sh;
    for (int i = 1; i <= 8; i++) { V2 q = bez(sh, mid, s.gHead, i / 8.f); neck = std::min(neck, sdSeg(p, prev, q) - (0.03f - 0.012f * i / 8.f)); prev = q; }
    float body = el(p, b, {0.13f, 0.07f});
    float all = std::min(body, neck);
    w.wash(all, ochre, 0.75f, 71, 0.003f);
    // patchy spots (cells), only inside body/neck
    {
        V2 g = p * 28.f; int gx = (int)std::floor(g.x), gy = (int)std::floor(g.y);
        float best = 1e9f;
        for (int oy = -1; oy <= 1; oy++) for (int ox = -1; ox <= 1; ox++) { V2 c{gx + ox + 0.5f + 0.3f * (h2(gx + ox, gy + oy) - 0.5f), gy + oy + 0.5f + 0.3f * (h2(gx + ox + 5, gy + oy) - 0.5f)}; best = std::min(best, len(g - c)); }
        w.wash(std::max(all + 0.006f, (best - 0.32f) / 28.f), spot, 0.7f, 72, 0.002f);
    }
    w.pen(all, 0.0013f);
    // mane
    // head
    V2 h = s.gHead;
    float head = std::min(el(p, h, {0.05f, 0.03f}), el(p, h + V2{-0.035f, 0.01f}, {0.03f, 0.028f}));
    w.wash(head, ochre, 0.75f, 73, 0.002f); w.pen(head, 0.0013f);
    for (int sg : {0, 1}) { V2 oc = h + V2{-0.04f + 0.018f * sg, 0.045f}; float os = std::min(sdSeg(p, h + V2{-0.035f + 0.015f * sg, 0.02f}, oc) - 0.004f, len(p - oc) - 0.008f); w.wash(os, spot, 0.8f, 74 + sg, 0.001f); }
    w.wash(len(p - h - V2{-0.015f, 0.012f}) - 0.006f, {0.1f, 0.08f, 0.1f}, 1.f, 76, 0.f);
    w.gouache(len(p - h - V2{-0.013f, 0.015f}) - 0.0018f);
    w.pen(std::max(std::fabs(len(p - h - V2{0.02f, -0.005f}) - 0.015f), p.y - h.y + 0.008f), 0.001f);
    w.wash(len(p - h - V2{0.0f, -0.006f}) - 0.009f, {1.0f, 0.6f, 0.55f}, 0.35f, 77, 0.002f);
}

static V3 pixel(const St& s, float x, float y) {
    float t = (float)s.t;
    V2 sp{x, y};
    V2 p = sp * (1 / 1.35f) + V2{0.12f, 0.07f};
    WC w; w.p = p; w.gran = noise(sp * 260.f); w.tooth = noise(sp * 90.f);
    w.c = V3{0.99f, 0.975f, 0.95f} * (0.96f + 0.04f * w.tooth);
    // sky wash
    float g = sstep(-0.2f, 0.95f, y);
    w.wash(-(y + 0.3f), mix(V3{0.85f, 0.92f, 0.98f}, V3{0.5f, 0.7f, 0.95f}, g), 0.8f, 1, 0.02f);
    // sun bloom
    { float sd = len(p - V2{-0.17f, 0.6f}) - 0.075f; w.gouache(sd, {1.0f, 0.93f, 0.6f}, 0.9f); w.wash(sd, {1.0f, 0.75f, 0.3f}, 0.35f, 2, 0.006f); }
    // clouds: paper left white, blue-grey shadow on the underside
    for (int i = 0; i < 3; i++) {
        V2 cc{-0.2f + 0.3f * i + 0.012f * t * (1 + i * 0.3f) - (i == 2 ? 0.0f : 0.f), 0.5f + 0.12f * (i % 2) - 0.1f * (i == 2)};
        float cl = std::min({el(p, cc, {0.12f, 0.04f}), len(p - cc - V2{-0.03f, 0.03f}) - 0.045f, len(p - cc - V2{0.04f, 0.025f}) - 0.035f});
        w.gouache(cl, {0.99f, 0.99f, 1.0f}, 0.8f);
        w.wash(std::max(cl, -(p.y - cc.y + 0.01f)), {0.78f, 0.82f, 0.92f}, 0.5f, 3 + i, 0.006f);
    }
    // rainbow
    if (s.rainbow > 0) {
        static const V3 RB[6] = {{0.95f, 0.55f, 0.55f}, {1.0f, 0.75f, 0.5f}, {1.0f, 0.95f, 0.55f}, {0.65f, 0.88f, 0.6f}, {0.6f, 0.75f, 0.95f}, {0.78f, 0.65f, 0.92f}};
        V2 c{0.12f, -0.15f}; V2 q = p - c; float th = std::atan2(q.y, q.x);
        float cut = th - (float)PI * (1 - s.rainbow);
        for (int i = 0; i < 6; i++) { float r = 0.78f - i * 0.03f; float d = std::max({std::fabs(len(q) - r) - 0.015f, -cut * 0.3f, -(y * 0 + p.y + 0.12f)}); w.wash(d, RB[i], 0.6f, 10 + i, 0.006f); }
    }
    // far hills
    float h1 = y - (-0.1f + 0.06f * std::sin(x * 4.f + 1.f) + 0.02f * std::sin(x * 9.f));
    w.wash(h1, {0.75f, 0.85f, 0.7f}, 0.6f, 20, 0.01f);
    float h2_ = y - (-0.22f + 0.05f * std::sin(x * 5.f - 0.5f));
    w.wash(h2_, {0.65f, 0.82f, 0.55f}, 0.6f, 21, 0.01f);
    // tree
    {
        float trunk = sdSeg(p, TREEC + V2{0.01f, -0.1f}, V2{TREEC.x + 0.02f, groundY(TREEC.x)}) - 0.022f;
        w.wash(trunk, {0.6f, 0.42f, 0.3f}, 0.85f, 30, 0.003f); w.pen(trunk, 0.0012f);
        float crown = std::min({len(p - TREEC) - 0.17f, len(p - TREEC - V2{-0.12f, -0.05f}) - 0.11f, len(p - TREEC - V2{0.12f, -0.04f}) - 0.11f, len(p - TREEC - V2{0.0f, 0.12f}) - 0.12f});
        w.wash(crown, {0.55f, 0.78f, 0.4f}, 0.8f, 31, 0.015f);
        w.wash(std::max(crown, -(len(p - TREEC - V2{-0.05f, 0.08f}) - 0.12f)), {0.5f, 0.7f, 0.45f}, 0.5f, 32, 0.012f);
        for (int i = 0; i < 5; i++) { V2 a = TREEC + V2{-0.1f + 0.05f * i, 0.02f * std::sin(i * 2.f)}; w.wash(len(p - a) - 0.012f, {1.0f, 0.6f, 0.6f}, 0.6f, 33 + i, 0.002f); }   // blossoms
    }
    // the hill we stand on
    float gd = y - groundY(x);
    w.wash(gd, {0.62f, 0.82f, 0.45f}, 0.75f, 40, 0.008f);
    w.wash(std::max(gd, -(gd + 0.25f)), {0.55f, 0.72f, 0.42f}, 0.3f, 41, 0.02f);
    for (int i = 0; i < 14; i++) {
        float fx = -0.5f + 1.0f * (float)rnd(i, 61), fy = groundY(fx) - 0.03f - 0.5f * (float)rnd(i, 62);
        static const V3 FC[3] = {{1.0f, 0.55f, 0.6f}, {1.0f, 0.85f, 0.4f}, {0.75f, 0.6f, 0.95f}};
        w.wash(len(p - V2{fx, fy}) - 0.012f, FC[i % 3], 0.7f, 42 + i, 0.003f);
    }
    giraffeDraw(w, s);
    // kite string
    if (s.attached || (s.t > SNAP && s.t < SNAP + 0.6)) {
        V2 a = s.paw, b = s.kite + V2{0, -0.04f};
        if (!s.attached) { float u = (float)((s.t - SNAP) / 0.6); b = a + (b - a) * (0.5f * (1 - u)); }
        V2 m = (a + b) * 0.5f + V2{0.04f, -0.06f};
        float d = 1e9f; V2 prev = a;
        for (int i = 1; i <= 10; i++) { V2 q = bez(a, m, b, i / 10.f); d = std::min(d, sdSeg(p, prev, q)); prev = q; }
        w.pen(d, 0.0009f);
    }
    bunnyDraw(w, s);
    // kite with a bow tail
    {
        V2 q = rot(p - s.kite, -s.kAng);
        if (len(q) < 0.4f) {
            V2 dia[4] = {{0, 0.07f}, {0.05f, 0.0f}, {0, -0.09f}, {-0.05f, 0.0f}};
            float kd = sdPoly(dia, 4, q);
            w.wash(kd, {0.95f, 0.3f, 0.3f}, 0.85f, 80, 0.002f);
            w.wash(std::max(kd, -q.x), {1.0f, 0.85f, 0.4f}, 0.6f, 81, 0.002f);
            w.pen(kd, 0.0012f); w.pen(std::max(std::fabs(q.x), kd), 0.0008f); w.pen(std::max(std::fabs(q.y), kd), 0.0008f);
            float tail = 1e9f; V2 prev{0, -0.09f};
            for (int i = 1; i <= 12; i++) { float u = i / 12.f; V2 c{0.025f * std::sin(u * 9 + t * 5), -0.09f - 0.2f * u}; tail = std::min(tail, sdSeg(q, prev, c)); prev = c; }
            w.pen(tail, 0.0008f);
            for (int i = 1; i <= 3; i++) { float u = i / 4.f; V2 c{0.025f * std::sin(u * 9 + t * 5), -0.09f - 0.2f * u}; V2 bq = q - c; float bow = std::min(el(bq, {-0.012f, 0}, {0.012f, 0.007f}), el(bq, {0.012f, 0}, {0.012f, 0.007f})); w.wash(bow, i % 2 ? V3{0.4f, 0.6f, 0.95f} : V3{1.0f, 0.8f, 0.3f}, 0.8f, 82 + i, 0.001f); }
        }
    }
    // gust lines
    if (s.gust > 0.05f) for (int i = 0; i < 3; i++) {
        float yy = 0.25f + 0.12f * i, x0 = -0.8f + (float)(s.t - (GUST - 0.3)) * 0.9f;
        float u = x - x0; if (u < -0.3f || u > 0) continue;
        float d = std::fabs(y - yy - 0.015f * std::sin(u * 25.f));
        w.pen(d, 0.0012f * s.gust);
    }
    return w.c;
}

int main(int argc, char** argv) { RAW_SRGB = true; return runFrames(argc, argv, 1, 1, prep, pixel); }
