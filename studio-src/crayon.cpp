// "Chhota Rocket" - 20 s wax-crayon reel: scribbled hatch fills, paper tooth, boiling outlines (on twos).
#include "common.hpp"
#include "timeline5.hpp"
using namespace tl;

constexpr float R = 0.21f;            // rocket scale
const V2 MOON{0.0f, 7.0f};
constexpr float MOON_R = 0.30f, HS = 0.0295f;  // heart scale (curve units -> world)
const float TIP_Y = MOON.y - 17 * HS - 0.02f;  // heart bottom tip

static V2 heartPt(float th) {
    float x = 16 * std::pow(std::sin(th), 3.f), y = 13 * std::cos(th) - 5 * std::cos(2 * th) - 2 * std::cos(3 * th) - std::cos(4 * th);
    return MOON + V2{x, y + 1.0f} * HS;
}

struct St {
    double t; float boil;
    V2 rocket; float rAng, shake, flame, camY;
    float moonAwake, moonSmile, heartU;
    int digit;  // 3,2,1,0=GO,-1 none
    float digitPop;
};

static St prep(int f) {
    St s{}; double t = f / 24.0; s.t = t; s.boil = (float)std::floor(t * 12);
    s.shake = (float)(ss(C3_, GO, t) * (1 - ss(GO + 0.6, GO + 1.2, t))) * 0.012f;
    s.flame = (float)(ss(GO - 0.4, GO, t) * (1 - ss(ARRIVE - 0.6, ARRIVE, t)) + 0.6 * ss(HEART0, HEART0 + .2, t) * (1 - ss(HEART1, HEART1 + .3, t)));
    V2 p{0, -0.38f};
    float ang = 0;
    if (t > LIFTOFF) {
        double u = std::clamp((t - LIFTOFF) / (ARRIVE - LIFTOFF), 0.0, 1.0);
        double e = u < 0.5 ? 2 * u * u : 1 - 2 * (1 - u) * (1 - u);  // accelerate, then brake under the moon
        p.y = (float)(-0.38 + (TIP_Y + 0.38) * e);
        p.x = (float)(0.10 * std::sin(u * PI * 2) * (1 - u));
        ang = (float)(-0.25 * std::cos(u * PI * 2) * std::sin(u * PI));
    }
    if (t > BOOP - 0.25 && t < BOOP + 0.35) p.y += (float)((MOON.y - MOON_R - TIP_Y - 0.6f * R + 0.01f) * std::sin((t - BOOP + 0.25) / 0.6 * PI));
    s.heartU = (float)ease(HEART0, HEART1, t);
    if (t > HEART0) {
        float th = (float)PI + s.heartU * (float)(2 * PI);
        V2 a = heartPt(th), b = heartPt(th + 0.01f);
        p = a - V2{0, R * 0.8f} * (1 - s.heartU) * 0 ;
        V2 tg = b - a;
        ang = std::atan2(-tg.x, tg.y);
        if (t > HEART1) ang = (float)(ang * (1 - ss(HEART1, HEART1 + .6, t)));
    }
    s.rocket = p + V2{(float)std::sin(t * 70) * s.shake, 0};
    s.rAng = ang;
    s.camY = std::max(0.f, p.y + 0.15f);
    s.camY = (float)mixf(s.camY, MOON.y - 0.05f, (float)ss(ARRIVE - 0.8, ARRIVE + 0.3, t));
    if (t < LIFTOFF + 0.2) s.camY = 0;
    s.moonAwake = (float)ss(WAKE, WAKE + 0.15, t);
    s.moonSmile = (float)ss(SMILE, SMILE + 0.3, t);
    s.digit = t >= C3_ && t < C2_ ? 3 : t >= C2_ && t < C1_ ? 2 : t >= C1_ && t < GO ? 1 : t >= GO && t < GO + 0.8 ? 0 : -1;
    double d0 = s.digit == 3 ? C3_ : s.digit == 2 ? C2_ : s.digit == 1 ? C1_ : GO;
    s.digitPop = (float)spring(d0, 0.45, t);
    return s;
}

struct Crayon {
    V3 c; V2 p; float boil, tooth;
    float wob(float d, float amt = 0.006f) const { return d + amt * (noise(p * 22.f + V2{boil * 7.1f, boil * 3.3f}) - 0.5f); }
    // scribbled fill: hatching strokes broken up by paper tooth; colours multiply like wax on paper
    void fill(float d, V3 col, float ang = 0.6f, float dens = 0.9f) {
        d = wob(d);
        float a = sstep(0.002f, -0.002f, d);
        if (a <= 0) return;
        V2 q = rot(p, ang + 0.15f * (noise(p * 3.f + V2{boil, 0}) - 0.5f));
        float h = 0.5f + 0.5f * std::sin(q.y * 430.f + 5.f * noise(p * 26.f + V2{0, boil}));
        float amt = dens * sstep(0.10f, 0.55f, h * 0.45f + tooth * 0.75f);
        amt = clampf(amt + 0.25f * sstep(-0.012f, 0.f, d), 0, 1);  // heavier pressure near the outline
        c = mix(c, col, amt * a);  // wax sits on top, gaps show what is underneath
    }
    void line(float d, float w, V3 col) {
        d = wob(std::fabs(d) - w, 0.004f);
        float a = sstep(0.0015f, -0.0015f, d) * sstep(0.10f, 0.45f, tooth + 0.15f);
        c = mix(c, col, a);
    }
    void outline(float d, V3 col, float w = 0.0032f) { line(d, w, col); }
};

static float polyline(V2 p, const V2* v, int n, V2 o, float sc) {
    float d = 1e9f;
    for (int i = 0; i + 1 < n; i++) d = std::min(d, sdSeg(p, o + v[i] * sc, o + v[i + 1] * sc));
    return d;
}
static float digitD(int dg, V2 p, V2 o, float sc) {
    static const V2 ONE[3] = {{-0.25f, 0.45f}, {0, 0.7f}, {0, -0.7f}};
    static const V2 TWO[8] = {{-0.45f, 0.4f}, {-0.3f, 0.65f}, {0, 0.72f}, {0.3f, 0.62f}, {0.42f, 0.35f}, {0.3f, 0.05f}, {-0.45f, -0.7f}, {0.45f, -0.7f}};
    static const V2 THREE[9] = {{-0.4f, 0.6f}, {0, 0.72f}, {0.38f, 0.5f}, {0.3f, 0.15f}, {-0.05f, 0.02f}, {0.35f, -0.15f}, {0.4f, -0.5f}, {0, -0.72f}, {-0.42f, -0.55f}};
    static const V2 G[9] = {{0.4f, 0.45f}, {0.1f, 0.7f}, {-0.3f, 0.55f}, {-0.45f, 0}, {-0.3f, -0.55f}, {0.1f, -0.7f}, {0.42f, -0.4f}, {0.42f, -0.05f}, {0.05f, -0.05f}};
    if (dg == 1) return polyline(p, ONE, 3, o, sc);
    if (dg == 2) return polyline(p, TWO, 8, o, sc);
    if (dg == 3) return polyline(p, THREE, 9, o, sc);
    // GO!
    float g = polyline(p, G, 9, o + V2{-0.55f * sc, 0}, sc);
    float oo = std::fabs(len(V2{(p.x - o.x - 0.45f * sc) / 0.45f, (p.y - o.y) / 0.7f}) - sc) * 0.45f;
    float bang = std::min(sdSeg(p, o + V2{1.2f, 0.7f} * sc, o + V2{1.2f, -0.35f} * sc), len(p - o - V2{1.2f, -0.68f} * sc) - 0.002f);
    return std::min({g, oo, bang});
}
static float star5(V2 q, float r) {
    float a = std::atan2(q.y, q.x), k = (float)(2 * PI / 5);
    a = std::fmod(a + 100 * k, k) - k / 2;
    float rr = r * (0.55f + 0.45f * std::pow(std::fabs(std::cos(a * 2.5f)), 6.f));
    return len(q) - r * 0.5f - (rr - r * 0.5f) * 0.9f;
}

static V3 pixel(const St& s, float x, float y) {
    float t = (float)s.t;
    V2 sp{x, y};
    V2 p{x, y + s.camY};  // world position
    Crayon k; k.p = p; k.boil = s.boil;
    k.tooth = 0.6f * noise(sp * 520.f) + 0.4f * noise(sp * 160.f);
    k.c = V3{0.98f, 0.96f, 0.90f} * (0.97f + 0.03f * k.tooth);
    V3 OUT{0.22f, 0.18f, 0.25f};
    // sky scribble: light blue near the ground, deep navy in space
    float spc = sstep(1.8f, 4.3f, p.y);
    V3 sky = mix(V3{0.62f, 0.82f, 0.98f}, V3{0.10f, 0.12f, 0.38f}, spc);
    k.fill(-1.f, sky, 0.25f, mixf(0.5f, 0.85f, spc));
    // stars
    if (p.y > 3.3f) {
        V2 g = p * 6.f; int gx = (int)std::floor(g.x), gy = (int)std::floor(g.y);
        for (int ox = 0; ox <= 1; ox++) for (int oy = 0; oy <= 1; oy++) {
            int cx = gx + ox - (g.x - gx < .5f ? 1 : 0), cy = gy + oy - (g.y - gy < .5f ? 1 : 0);
            if (h2(cx, cy) < 0.55f) continue;
            V2 c{(cx + 0.2f + 0.6f * h2(cx + 3, cy)) / 6.f, (cy + 0.2f + 0.6f * h2(cx, cy + 3)) / 6.f};
            float r = 0.022f + 0.012f * h2(cx + 9, cy) + 0.004f * std::sin(t * 4 + cx);
            float d = star5(rot(p - c, h2(cx, cy + 5) * 3), r);
            k.c = mix(k.c, V3{1.0f, 0.95f, 0.6f}, sstep(0.002f, -0.002f, k.wob(d)) * 0.9f);
            k.outline(d, V3{0.85f, 0.6f, 0.15f}, 0.002f);
        }
    }
    // sun with a face (near the ground)
    {
        V2 c{0.33f, 0.62f};
        float d = len(p - c) - 0.11f;
        for (int i = 0; i < 9; i++) { float a = i * 0.698f + t * 0.3f; V2 dir{std::cos(a), std::sin(a)}; k.line(sdSeg(p, c + dir * 0.14f, c + dir * 0.2f), 0.006f, V3{1.0f, 0.62f, 0.1f}); }
        k.fill(d, {1.0f, 0.85f, 0.2f}, 1.0f);
        k.outline(d, {0.95f, 0.5f, 0.1f});
        k.line(len(p - c - V2{-0.035f, 0.02f}) - 0.006f, 0.004f, OUT);
        k.line(len(p - c - V2{0.035f, 0.02f}) - 0.006f, 0.004f, OUT);
        k.line(std::max(std::fabs(len(p - c - V2{0, 0.01f}) - 0.05f), p.y - c.y + 0.02f), 0.003f, OUT);
    }
    // clouds
    for (int i = 0; i < 5; i++) {
        V2 c{(float)(rnd(i, 1) - 0.5) * 0.9f + 0.03f * std::sin(t * 0.5f + i), 1.1f + i * 0.36f};
        float d = std::min({len(p - c) - 0.07f, len(p - c - V2{0.08f, -0.02f}) - 0.055f, len(p - c - V2{-0.08f, -0.02f}) - 0.05f});
        k.c = mix(k.c, V3{0.99f, 0.98f, 0.96f}, sstep(0.002f, -0.002f, k.wob(d)) * 0.85f);
        k.outline(d, {0.45f, 0.6f, 0.85f});
    }
    // birds: they flap out of the rocket's way
    for (int i = 0; i < 4; i++) {
        float scatter = (float)ss(BIRDS - 0.3, BIRDS + 1.0, t);
        V2 c{-0.32f + 0.2f * i + (i < 2 ? -0.25f : 0.25f) * scatter, 2.3f + 0.08f * (i % 2) + 0.15f * scatter};
        float fl = 0.02f * std::sin(t * 14 + i * 2);
        V2 q = p - c;
        float d = std::min(sdSeg(q, {-0.04f, fl}, {0, 0}), sdSeg(q, {0, 0}, {0.04f, fl}));
        k.line(d, 0.004f, OUT);
    }
    // ringed planet
    {
        V2 c{0.30f, 4.7f};
        V2 q = rot(p - c, 0.35f);
        float ring = std::fabs(len(V2{q.x, q.y * 3.2f}) / 1.f - 0.17f) - 0.012f;
        bool back = q.y > 0;
        if (back) { k.fill(ring, {0.95f, 0.6f, 0.3f}, 0.2f); }
        float d = len(p - c) - 0.10f;
        k.fill(d, {0.75f, 0.45f, 0.85f}, -0.4f);
        k.line(std::fabs(q.y - 0.03f) - 0.0f + (len(p - c) > 0.1f ? 1.f : 0.f), 0.006f, {0.6f, 0.3f, 0.7f});
        k.outline(d, {0.45f, 0.25f, 0.55f});
        if (!back) { k.fill(ring, {0.95f, 0.6f, 0.3f}, 0.2f); k.outline(ring, {0.8f, 0.4f, 0.2f}, 0.002f); }
        // planet's little face
        k.line(len(p - c - V2{-0.03f, 0.02f}) - 0.005f, 0.004f, OUT);
        k.line(len(p - c - V2{0.03f, 0.02f}) - 0.005f, 0.004f, OUT);
        k.line(std::max(std::fabs(len(p - c - V2{0, 0.0f}) - 0.035f), p.y - c.y + 0.015f), 0.003f, OUT);
    }
    // heart trail (drawn behind the moon)
    if (s.heartU > 0 && len(p - MOON) < 0.8f) {
        float best = 1e9f;
        int n = 1 + (int)(s.heartU * 120);
        V2 prev = heartPt((float)PI);
        for (int i = 1; i <= n; i++) {
            V2 cur = heartPt((float)PI + std::min((float)i / 120.f, s.heartU) * (float)(2 * PI));
            best = std::min(best, sdSeg(p, prev, cur));
            prev = cur;
        }
        k.line(best, 0.010f, {1.0f, 0.35f, 0.55f});
    }
    // the moon
    {
        float d = len(p - MOON) - MOON_R;
        if (d < 0.05f) {
            k.fill(d, {1.0f, 0.93f, 0.55f}, 0.9f);
            for (auto cr : {V2{-0.14f, 0.13f}, V2{0.17f, -0.14f}, V2{0.12f, 0.19f}}) k.fill(len(p - MOON - cr) - 0.035f, {0.9f, 0.8f, 0.45f}, -0.6f);
            k.outline(d, {0.85f, 0.65f, 0.2f});
            V2 q = p - MOON;
            for (int e = -1; e <= 1; e += 2) {
                V2 ec{0.085f * e, 0.03f};
                if (s.moonAwake < 0.5f) k.line(std::max(std::fabs(len(q - ec - V2{0, 0.02f}) - 0.03f), q.y - ec.y - 0.005f), 0.004f, OUT);  // sleeping arcs
                else { k.fill(len(q - ec) - 0.038f, {1, 1, 1}, 0, 0); k.c = mix(k.c, V3{1, 1, 1}, sstep(0.002f, -0.002f, k.wob(len(q - ec) - 0.035f))); k.outline(len(q - ec) - 0.038f, OUT, 0.002f); k.fill(len(q - ec - V2{0, -0.008f}) - 0.016f, OUT * 0.5f, 0.9f, 1.f); }
            }
            float mouth;
            if (s.moonSmile > 0.5f) mouth = std::max(std::fabs(len(q - V2{0, -0.02f}) - 0.08f), q.y + 0.04f);
            else mouth = len(V2{q.x, (q.y + 0.08f) * 1.3f}) - (s.moonAwake > .5f ? 0.03f : 0.015f + 0.006f * std::sin(t * 3));
            if (s.moonSmile > 0.5f) k.line(mouth, 0.005f, OUT); else { k.fill(mouth, {0.7f, 0.25f, 0.3f}, 0.4f, 1.f); k.outline(mouth, OUT, 0.002f); }
            k.fill(len(q - V2{-0.16f, -0.04f}) - 0.03f, {1.0f, 0.6f, 0.6f}, 0.7f, 0.6f);
            k.fill(len(q - V2{0.16f, -0.04f}) - 0.03f, {1.0f, 0.6f, 0.6f}, 0.7f, 0.6f);
        }
        // snores before it wakes
        if (t < WAKE && t > ARRIVE - 1.5f) for (int i = 0; i < 2; i++) {
            float u = (float)std::fmod(t * 0.7 + i * 0.5, 1.0);
            V2 o = MOON + V2{0.25f + 0.1f * u, 0.15f + 0.25f * u};
            float sc = 0.03f + 0.03f * u;
            float z = std::min({sdSeg(p, o + V2{-1, 1} * sc, o + V2{1, 1} * sc), sdSeg(p, o + V2{1, 1} * sc, o + V2{-1, -1} * sc), sdSeg(p, o + V2{-1, -1} * sc, o + V2{1, -1} * sc)});
            k.line(z, 0.004f, {0.4f, 0.5f, 0.9f});
        }
    }
    // ground: grass, house, tree, launch pad
    {
        float gy = -0.55f + 0.02f * std::sin(p.x * 9);
        k.fill(p.y - gy, {0.45f, 0.78f, 0.30f}, 1.3f);
        k.outline(p.y - gy, {0.25f, 0.55f, 0.18f});
        // house
        V2 hq = p - V2{-0.36f, -0.42f};
        float wall = sdBox(hq, {0.10f, 0.09f});
        V2 roof[3] = {{-0.14f, 0.09f}, {0.14f, 0.09f}, {0, 0.22f}};
        float rf = sdPoly(roof, 3, hq);
        k.fill(wall, {1.0f, 0.85f, 0.55f}, 0.3f); k.outline(wall, OUT);
        k.fill(rf, {0.9f, 0.25f, 0.2f}, -0.8f); k.outline(rf, OUT);
        float door = sdBox(hq - V2{0.03f, -0.04f}, {0.025f, 0.05f});
        k.fill(door, {0.55f, 0.3f, 0.15f}, 1.2f); k.outline(door, OUT, 0.002f);
        float win = sdBox(hq - V2{-0.05f, 0.02f}, {0.025f, 0.025f});
        k.fill(win, {0.5f, 0.75f, 1.0f}, 0.3f); k.outline(win, OUT, 0.002f);
        // tree
        V2 tq = p - V2{0.38f, -0.50f};
        float trunk = sdBox(tq - V2{0, 0.06f}, {0.018f, 0.07f});
        float crown = std::min({len(tq - V2{0, 0.19f}) - 0.07f, len(tq - V2{-0.05f, 0.15f}) - 0.055f, len(tq - V2{0.05f, 0.15f}) - 0.055f});
        k.fill(trunk, {0.6f, 0.38f, 0.2f}, 1.4f); k.outline(trunk, OUT);
        k.fill(crown, {0.3f, 0.65f, 0.25f}, -0.5f); k.outline(crown, OUT);
        for (auto a : {V2{-0.03f, 0.2f}, V2{0.04f, 0.17f}}) k.fill(len(tq - a) - 0.012f, {0.95f, 0.2f, 0.2f}, 0.f, 1.f);
        // launch pad
        float pad = sdBox(p - V2{0, -0.545f}, {0.12f, 0.015f});
        k.fill(pad, {0.6f, 0.6f, 0.65f}, 0.2f); k.outline(pad, OUT);
    }
    // liftoff smoke puffs
    if (t > GO - 0.3f && t < GO + 2.5f) for (int i = 0; i < 7; i++) {
        float u = (t - (GO - 0.3f)) / 2.8f;
        V2 c{(i - 3) * 0.05f * (1 + 3 * u), -0.52f + 0.03f * (float)rnd(i, 4) + 0.04f * u};
        float r = 0.035f + 0.05f * u * (0.6f + (float)rnd(i, 5));
        float d = len(p - c) - r * (1 - sstep(0.7f, 1.f, u));
        k.fill(d, {0.75f, 0.75f, 0.78f}, 0.4f, 0.7f); k.outline(d, {0.55f, 0.55f, 0.6f}, 0.002f);
    }
    // rocket
    {
        V2 q = rot(p - s.rocket, -s.rAng) * (1 / R);
        if (std::fabs(q.x) < 1.2f && q.y > -2.2f && q.y < 1.3f) {
            // flame
            if (s.flame > 0.02f) {
                float fl = s.flame * (0.9f + 0.25f * std::sin(t * 50) + 0.15f * (float)rnd((uint32_t)s.boil, 3));
                float outer = len(V2{q.x / 0.22f, (q.y + 0.72f + 0.35f * fl) / (0.45f * fl + 0.01f)}) - 1;
                float inner = len(V2{q.x / 0.12f, (q.y + 0.70f + 0.2f * fl) / (0.25f * fl + 0.01f)}) - 1;
                k.fill(outer * 0.12f * R, {1.0f, 0.45f, 0.1f}, 0.0f, 1.f);
                k.fill(inner * 0.08f * R, {1.0f, 0.9f, 0.2f}, 1.5f, 1.f);
            }
            V2 finL[3] = {{-0.26f, -0.15f}, {-0.52f, -0.62f}, {-0.2f, -0.52f}}, finR[3] = {{0.26f, -0.15f}, {0.2f, -0.52f}, {0.52f, -0.62f}};
            float fins = std::min(sdPoly(finL, 3, q), sdPoly(finR, 3, q)) * R;
            k.fill(fins, {0.9f, 0.2f, 0.2f}, -0.7f); k.outline(fins, OUT);
            float body = (len(V2{q.x / 0.28f, q.y / 0.62f}) - 1) * 0.28f * R;
            k.fill(body, {0.96f, 0.96f, 0.99f}, 0.3f, 1.0f);
            float nose = std::max(body, -(q.y - 0.34f) * R);
            k.fill(nose, {0.9f, 0.2f, 0.2f}, -0.7f);
            k.outline(body, OUT);
            k.line((q.y - 0.34f) * R + (body > 0 ? 1.f : 0.f), 0.002f, OUT);
            // window with a little face
            float win = (len(q - V2{0, 0.06f}) - 0.15f) * R;
            k.fill(win, {0.45f, 0.75f, 1.0f}, 0.9f); k.outline(win, OUT, 0.0028f);
            k.fill((len(q - V2{-0.05f, 0.09f}) - 0.025f) * R, OUT, 0, 1);
            k.fill((len(q - V2{0.05f, 0.09f}) - 0.025f) * R, OUT, 0, 1);
            k.line(std::max(std::fabs(len(q - V2{0, 0.07f}) - 0.06f), q.y - 0.04f) * R, 0.0015f, OUT);
        }
    }
    // countdown digits (screen space)
    if (s.digit >= 0) {
        float sc = 0.14f * clampf(s.digitPop, 0, 1.3f);
        V2 o{s.digit == 0 ? -0.05f : 0.0f, 0.42f};
        float d = digitD(s.digit, sp, o, sc);
        Crayon k2 = k; k2.p = sp;
        k2.line(d, 0.016f, s.digit == 0 ? V3{0.2f, 0.7f, 0.25f} : V3{0.95f, 0.35f, 0.2f});
        k.c = k2.c;
    }
    float vig = 1 - 0.12f * (x * x * 1.5f + y * y * 0.3f);
    return k.c * vig;
}

int main(int argc, char** argv) { RAW_SRGB = true; return runFrames(argc, argv, 1, 2, prep, pixel); }
