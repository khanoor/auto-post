// "Laali aur Surajmukhi" - layered cut-paper style (2.5D, drop shadows, pale cut edges, paper grain).
#include "common.hpp"
#include "timeline9.hpp"
using namespace tl;

static inline float cover(float d) { return clampf(0.5f - d * (1920.f / 2.f), 0, 1); }
struct Ctx {
    V3 c; float grain; float dsc = 1;
    void layer(float d, float ds, V3 col, float shadow = 0.28f, float edge = 1.f) {
        d *= dsc; ds *= dsc;
        float sh = sstep(0.012f, -0.012f, ds) * shadow;
        c = c * (1 - sh);
        float a = cover(d);
        if (a <= 0) return;
        float rim = sstep(-0.0045f, -0.0015f, d) * 0.55f * edge;
        V3 lc = mix(col * grain, V3{1.05f, 1.0f, 0.9f} * (0.6f + 0.4f * std::max({col.x, col.y, col.z})), rim);
        c = mix(c, lc, a);
    }
};
static const V2 SO{0.011f, -0.015f};
static inline float S(double a, double b, double t) { return (float)ss(a, b, t); }
static inline float E(double a, double b, double t) { return (float)ease(a, b, t); }
static inline float SP(double a, double d, double t) { return (float)spring(a, d, t); }
constexpr float GY = -0.5f;          // soil top
constexpr float HX = 0.04f;          // where the seed goes
constexpr float HR = 0.165f;          // flower head radius
constexpr float BR = 0.062f;         // ladybug radius (drawn at BUGS scale)
constexpr float BUGS = 1.45f;

struct St {
    double t; float hill[3], sun, cloud;
    V2 bug; float bugDir, bugFly, bugBob, bugLook, bugWave; bool bugOn;
    V2 seed; bool seedOn; float mound;
    V2 rc; float rcGrey, rain;
    float grow, leaf1, leaf2, bud, bloom; V2 top; float sway;
    V2 bee; float beeOn;
};

static V2 stemTop(double t) {
    float g = E(SPROUT0, STEM1, t);
    V2 up{HX + 0.02f * (float)std::sin(t * 1.3), GY + 0.02f + 0.73f * g};
    V2 bent{-0.17f, -0.2f};
    float b = E(BEND0, BEND1, t) * (1 - E(LIFT0, LIFT1, t));
    return up + (bent - up) * b;
}

static St prep(int f) {
    St s{}; double t = f / 24.0; s.t = t;
    for (int i = 0; i < 3; i++) s.hill[i] = SP(POP_H[i], 0.9, t);
    s.sun = SP(POP_SUN, 1.0, t); s.cloud = SP(POP_CLOUD, 0.9, t);
    // ladybug
    s.bugOn = t >= BUG_IN0; s.bugDir = 1; s.bugLook = 0;
    float walkX = mixf(-0.8f, -0.06f, E(BUG_IN0, BUG_IN1, t));
    s.bug = {walkX, GY + BR * BUGS * 0.8f};
    if (t < BUG_IN1) s.bugBob = 0.012f * std::fabs((float)std::sin(t * 22));
    if (t >= DIG0 && t < DIG1) s.bugBob = -0.015f * std::fabs((float)std::sin(t * 30));
    if (t >= SEED1) { s.bug.x = mixf(-0.06f, -0.24f, E(SEED1, WAIT0, t)); }
    if (t >= WAIT0 && t < FLY0) { s.bugLook = 1; s.bugBob = 0.006f * (float)std::sin(t * 12); }
    if (t >= SHRUG && t < SHRUG + 0.4) s.bugBob += 0.02f * (float)std::sin(PI * (t - SHRUG) / 0.4);
    // rain cloud parked at the left, the bug pushes it over the seed
    V2 cloudStart{-0.33f, 0.44f}, cloudSeed{HX + 0.06f, 0.36f};
    s.rc = cloudStart + (cloudSeed - cloudStart) * E(PULL0, PULL1, t);
    if (t >= RAIN1 + 0.3) s.rc = s.rc + V2{0.9f * E(RAIN1 + 0.3, RAIN1 + 1.6, t), 0.08f * E(RAIN1 + 0.3, RAIN1 + 1.6, t)};
    s.rcGrey = 1 - S(RAIN1, RAIN1 + 0.6, t);
    s.rain = S(RAIN0, RAIN0 + 0.2, t) * (1 - S(RAIN1 - 0.2, RAIN1, t));
    s.rc.y += (1 - s.cloud) * 0.6f;
    if (t >= FLY0) {
        s.bugFly = 1 - S(LANDBUG - 0.25, LANDBUG, t);
        V2 a{-0.26f, GY + BR * BUGS * 0.8f}, b = cloudStart + V2{-0.24f, -0.02f};
        if (t < PULL0) s.bug = a + (b - a) * E(FLY0, PULL0, t) + V2{0, 0.12f * (float)std::sin(PI * E(FLY0, PULL0, t))};
        else if (t < RAIN1 + 0.1) { s.bug = s.rc + V2{-0.24f, -0.02f}; s.bugLook = t > RAIN0 ? 1.f : 0.f; }
        else { V2 c = cloudSeed + V2{-0.24f, -0.02f}; s.bug = c + (a - c) * E(RAIN1 + 0.1, LANDBUG, t) + V2{0, 0.1f * (float)std::sin(PI * E(RAIN1 + 0.1, LANDBUG, t))}; }
        s.bugBob = s.bugFly * 0.01f * (float)std::sin(t * 9);
        if (t >= LANDBUG) { s.bug = a; s.bugLook = 0; s.bugBob = 0; }
    }
    // seed and mound
    s.seedOn = t >= DIG1 && t < PAT + 0.1;
    s.seed = {HX, mixf(GY + 0.08f, GY - 0.02f, E(SEED0, SEED1, t))};
    s.mound = SP(PAT, 0.6, t) * (1 - S(SPROUT0, SPROUT0 + 0.5, t) * 0.5f);
    // flower
    s.grow = E(SPROUT0, STEM1, t);
    s.leaf1 = SP(LEAF1, 0.7, t); s.leaf2 = SP(LEAF2, 0.7, t);
    s.bud = S(STEM1 - 0.6, STEM1, t); s.bloom = SP(BLOOM, 0.9, t);
    s.top = stemTop(t);
    s.sway = 0.04f * (float)std::sin(t * 2.2);
    // bug watches, hops onto the bent flower, rides up, waves
    if (t >= LANDBUG && t < HOP) { s.bugLook = t > BLOOM ? 0.f : 0.6f; }
    if (t >= BEND1 - 0.1) {
        V2 seat = s.top + V2{0, HR * 1.0f + BR * BUGS * 0.7f};
        V2 a{-0.26f, GY + BR * BUGS * 0.8f};
        if (t < HOP + 0.4) { float u = E(HOP, HOP + 0.4, t); s.bug = a + (seat - a) * u + V2{0, 0.15f * (float)std::sin(PI * u)}; }
        else s.bug = seat;
        s.bugDir = 1;
    }
    if (t >= WAVE0) { s.bugWave = 1; s.bugBob = 0.01f * std::fabs((float)std::sin(t * 7)); }
    // bee loops around the new flower
    if (t >= BEE0 && t < BEE1 + 1.2) {
        s.beeOn = 1;
        float u = (float)(t - BEE0);
        if (t < BEE1) s.bee = s.top + V2{0.26f * std::cos(u * 2.6f + 3.f), 0.16f * std::sin(u * 2.6f * 2.f) + 0.08f};
        else { V2 a = s.top + V2{0.26f * std::cos((float)(BEE1 - BEE0) * 2.6f + 3.f), 0.08f}; s.bee = a + V2{1.f, 0.9f} * E(BEE1, BEE1 + 1.2, t); }
    }
    return s;
}

// ---- shapes ----
static float cloudSd(V2 p, V2 c, float sc) {
    V2 q = (p - c) * (1 / sc);
    float d = std::min({sdCircle(q - V2{-0.12f, 0}, .10f), sdCircle(q - V2{0, 0.04f}, .14f), sdCircle(q - V2{0.13f, 0.0f}, .10f), sdCircle(q - V2{0.24f, -0.02f}, .07f)});
    d = std::max(d, -(q.y + 0.06f));
    return d * sc;
}
static float hillSd(V2 p, float base, float amp, float k, float ph) { return p.y - (base + amp * std::sin(p.x * k + ph) + 0.3f * amp * std::sin(p.x * k * 2.3f + ph * 2)); }
static float leafSd(V2 p, V2 c, float ang, float sz) {
    V2 q = rot(p - c, -ang) * (1 / std::max(sz, 0.02f));
    // vesica: intersection of two circles
    float d = std::max(sdCircle(q - V2{0.5f, -0.35f}, 0.6f), sdCircle(q - V2{0.5f, 0.35f}, 0.6f));
    return d * std::max(sz, 0.02f);
}
static float stemSd(V2 p, V2 a, V2 b, float bend) {
    V2 m = (a + b) * 0.5f + V2{bend, 0};
    float d = 1e9f; V2 prev = a;
    for (int i = 1; i <= 10; i++) {
        float u = i / 10.f;
        V2 q = a * ((1 - u) * (1 - u)) + m * (2 * u * (1 - u)) + b * (u * u);
        d = std::min(d, sdSeg(p, prev, q)); prev = q;
    }
    return d;
}

static void ladybug(Ctx& k, const St& s, V2 p) {
    V2 c = s.bug + V2{0, s.bugBob};
    V2 q = (p - c) * (1 / BUGS); q.x *= s.bugDir;
    V2 qs = q - SO * (0.8f / BUGS);
    k.dsc = BUGS;
    float ls = 1;
    // legs
    float legs = 1e9f;
    for (int i = -1; i <= 1; i++) {
        float lx = i * 0.035f, wig = 0.006f * (float)std::sin(s.t * 25 + i);
        legs = std::min(legs, sdSeg(q, {lx, -BR * 0.6f}, {lx + 0.012f + wig, -BR * 1.05f}) - 0.006f);
    }
    if (s.bugFly < 0.5f) k.layer(legs, legs, V3{0.08f, 0.06f, 0.06f}, 0.f, 0);
    // waving leg
    if (s.bugWave > 0) { float a = 0.5f + 0.5f * (float)std::sin(s.t * 12); float w = sdSeg(q, {BR * 0.6f, 0.0f}, {BR * 0.6f + 0.05f, 0.04f + 0.03f * a}) - 0.007f; k.layer(w, w + 1, V3{0.08f, 0.06f, 0.06f}, 0, 0); }
    // head
    float head = sdCircle(q - V2{BR * 0.85f, 0.005f}, BR * 0.55f);
    k.layer(head, sdCircle(qs - V2{BR * 0.85f, 0.005f}, BR * 0.55f), V3{0.1f, 0.08f, 0.09f});
    // antennae
    float ant = std::min(sdSeg(q, {BR * 1.05f, BR * 0.4f}, {BR * 1.3f, BR * 0.95f}), sdSeg(q, {BR * 0.85f, BR * 0.45f}, {BR * 0.9f, BR * 1.0f})) - 0.004f;
    ant = std::min({ant, sdCircle(q - V2{BR * 1.3f, BR * 0.95f}, 0.008f), sdCircle(q - V2{BR * 0.9f, BR * 1.0f}, 0.008f)});
    k.layer(ant, 1, V3{0.1f, 0.08f, 0.09f}, 0, 0);
    // wings when flying (clear paper, slightly blue)
    if (s.bugFly > 0.01f) {
        float fl = (float)std::sin(s.t * 40) * 0.3f;
        for (int sg : {-1, 1}) {
            V2 wq = rot(q - V2{-0.01f, BR * 0.5f}, sg * (0.5f + fl) * s.bugFly) - V2{-0.04f * sg * 0.f, 0.045f};
            float w = sdCircle(V2{wq.x * 1.6f, wq.y}, 0.05f) / 1.6f;
            k.layer(w, w + 1, V3{0.85f, 0.95f, 1.05f}, 0, 0.6f);
        }
    }
    // shell (opens a little when flying)
    float body = sdCircle(q, BR);
    k.layer(body, sdCircle(qs, BR), V3{0.92f, 0.12f, 0.1f});
    const V2 sp[5] = {{-0.025f, 0.02f}, {0.015f, 0.032f}, {-0.03f, -0.022f}, {0.02f, -0.018f}, {-0.005f, 0.0f}};
    float spots = 1e9f; for (auto& v : sp) spots = std::min(spots, sdCircle(q - v, 0.012f));
    k.layer(spots, 1, V3{0.1f, 0.08f, 0.09f}, 0, 0);
    float split = std::max(std::fabs(q.x - BR * 0.2f + q.y * 0.0f) - 0.002f, sdCircle(q, BR));
    split = std::max(std::fabs(q.y * 0.f + (q.x - BR * 0.25f)) - 0.0025f, body);
    (void)split; (void)ls;
    // eyes
    for (int i = 0; i < 2; i++) {
        V2 ec{BR * (0.95f + 0.22f * i), 0.018f};
        float e = sdCircle(q - ec, 0.013f);
        k.layer(e, 1, V3{1.f, 1.f, 1.f}, 0, 0);
        V2 look{0.004f * (1 - s.bugLook), 0.f};
        if (s.bugLook > 0.5f) look = V2{-0.004f, -0.003f};   // looks at us
        k.layer(sdCircle(q - ec - look, 0.0065f), 1, V3{0.02f, 0.02f, 0.02f}, 0, 0);
    }
    // smile
    float sm = std::max(std::fabs(sdCircle(q - V2{BR * 1.05f, 0.0f}, 0.018f)) - 0.003f, q.y + 0.008f);
    k.layer(sm, 1, V3{0.95f, 0.5f, 0.5f}, 0, 0);
    k.dsc = 1;
}

static V3 pixel(const St& s, float x, float y) {
    V2 p{x, y}; float t = (float)s.t;
    Ctx k; k.grain = 0.93f + 0.07f * noise(p * 420.f) + 0.04f * noise(p * 70.f + V2{3, 7});
    float sy = clampf(y * 0.5f + 0.5f, 0, 1);
    k.c = mix(V3{1.0f, 0.93f, 0.78f}, V3{0.5f, 0.76f, 0.96f}, sy) * k.grain;
    // sun
    if (s.sun > 0.01f) {
        V2 sc{0.3f, 0.74f};
        V2 q = (p - sc) * (1 / s.sun);
        V2 r = rot(q, t * 0.3f);
        float ang = std::atan2(r.y, r.x), seg = (float)(2 * PI / 12);
        V2 rr = rot(r, -std::floor(ang / seg + .5f) * seg);
        V2 tri[3] = {{0.1f, -0.03f}, {0.1f, 0.03f}, {0.16f, 0}};
        float rays = sdPoly(tri, 3, rr) * s.sun, sd = sdCircle(q, 0.09f) * s.sun;
        k.layer(rays, rays + 1, {1.0f, 0.6f, 0.15f}, 0);
        k.layer(sd, sdCircle((p - SO - sc) * (1 / s.sun), 0.09f) * s.sun, {1.2f, 0.85f, 0.25f}, 0.2f);
        float eyes = std::min(sdSeg(q, {-0.035f, 0.015f}, {-0.02f, 0.022f}), sdSeg(q, {0.02f, 0.022f}, {0.035f, 0.015f})) - 0.006f;
        float sm = std::max(std::fabs(sdCircle(q - V2{0, 0.01f}, 0.04f)) - 0.006f, q.y);
        k.layer(std::min(eyes, sm) * s.sun, 1, {0.5f, 0.2f, 0.05f}, 0, 0);
    }
    // white clouds
    V2 c1{-0.28f + 0.02f * std::sin(t * .3f), 0.8f + (1 - s.cloud) * 0.5f};
    k.layer(cloudSd(p, c1, 0.8f), cloudSd(p - SO * 1.4f, c1, 0.8f), V3{1.12f, 1.1f, 1.06f});
    // hills
    const float hb[3] = {-0.05f, -0.22f, -0.38f}; const V3 hc[3] = {{0.62f, 0.82f, 0.5f}, {0.48f, 0.74f, 0.38f}, {0.36f, 0.64f, 0.3f}};
    for (int i = 0; i < 3; i++) {
        float drop = (1 - s.hill[i]) * 0.8f;
        V2 q = p + V2{0, drop}, qs = q - SO * 1.3f;
        k.layer(hillSd(q, hb[i], 0.05f, 4.f + i, 1.f + i * 1.7f), hillSd(qs, hb[i], 0.05f, 4.f + i, 1.f + i * 1.7f), hc[i]);
    }
    // the flower (behind the soil front edge)
    if (s.grow > 0.001f) {
        V2 base{HX, GY - 0.02f};
        float bend = 0.06f * std::sin(t * 1.3f) + (s.top.x - HX) * -0.4f;
        float stem = stemSd(p, base, s.top, bend) - 0.011f;
        float stemS = stemSd(p - SO, base, s.top, bend) - 0.011f;
        k.layer(stem, stemS, V3{0.2f, 0.55f, 0.18f});
        auto onStem = [&](float u) { V2 m = (base + s.top) * 0.5f + V2{bend, 0}; return base * ((1 - u) * (1 - u)) + m * (2 * u * (1 - u)) + s.top * (u * u); };
        if (s.leaf1 > 0.01f) { V2 c = onStem(0.35f); float l = leafSd(p, c, 0.5f + s.sway, 0.13f * s.leaf1); k.layer(l, leafSd(p - SO, c, 0.5f + s.sway, 0.13f * s.leaf1), V3{0.3f, 0.68f, 0.25f}); }
        if (s.leaf2 > 0.01f) { V2 c = onStem(0.55f); float l = leafSd(p, c, (float)PI - 0.5f - s.sway, 0.12f * s.leaf2); k.layer(l, leafSd(p - SO, c, (float)PI - 0.5f - s.sway, 0.12f * s.leaf2), V3{0.3f, 0.68f, 0.25f}); }
        // bud then bloom
        V2 hc = s.top;
        if (s.bloom < 0.02f && s.bud > 0.01f) {
            float b = sdCircle(V2{(p.x - hc.x), (p.y - hc.y) * 0.8f}, 0.05f * s.bud);
            k.layer(b, b + 0.01f, V3{0.35f, 0.65f, 0.25f});
        }
        if (s.bloom > 0.01f) {
            float R = HR * s.bloom;
            V2 q = p - hc, qs = q - SO * 1.2f;
            float ang = std::atan2(q.y, q.x) - t * 0.15f, seg = (float)(2 * PI / 14);
            auto petals = [&](V2 qq, float off, float len_) {
                float a = std::atan2(qq.y, qq.x) - t * 0.15f + off;
                V2 rr = rot(qq, -(std::floor(a / seg + .5f) * seg - off + t * 0.15f));
                return sdCircle(V2{(rr.x - R * 0.95f) / (len_), rr.y / 0.35f} , R * 0.5f) * 0.35f;
            };
            (void)ang;
            k.layer(petals(q, seg * 0.5f, 1.25f), petals(qs, seg * 0.5f, 1.25f), V3{1.0f, 0.62f, 0.1f});
            k.layer(petals(q, 0, 1.15f), petals(qs, 0, 1.15f), V3{1.1f, 0.85f, 0.15f});
            float cd = sdCircle(q, R * 0.6f);
            k.layer(cd, sdCircle(qs, R * 0.6f), V3{0.5f, 0.3f, 0.12f});
            float seeds = std::fabs(std::sin(q.x * 160) * std::sin(q.y * 160)) - 0.85f;
            k.layer(std::max(cd + 0.012f, seeds * 0.01f), 1, V3{0.38f, 0.22f, 0.08f}, 0, 0);
            // face
            float ey = std::min(sdCircle(q - V2{-R * 0.22f, R * 0.12f}, R * 0.08f), sdCircle(q - V2{R * 0.22f, R * 0.12f}, R * 0.08f));
            k.layer(ey, 1, V3{0.05f, 0.03f, 0.02f}, 0, 0);
            float sm = std::max(std::fabs(sdCircle(q - V2{0, 0.f}, R * 0.3f)) - R * 0.045f, q.y + R * 0.05f);
            k.layer(sm, 1, V3{0.05f, 0.03f, 0.02f}, 0, 0);
            float ch = std::min(sdCircle(q - V2{-R * 0.38f, -R * 0.08f}, R * 0.08f), sdCircle(q - V2{R * 0.38f, -R * 0.08f}, R * 0.08f));
            k.layer(ch, 1, V3{1.0f, 0.5f, 0.45f}, 0, 0);
        }
    }
    // soil strip with the planted mound
    {
        float soil = p.y - (GY + 0.008f * std::sin(p.x * 23.f) + s.mound * 0.03f * std::exp(-sq((p.x - HX) * 18.f)));
        float soilS = (p.y - SO.y) - (GY + 0.008f * std::sin((p.x - SO.x) * 23.f) + s.mound * 0.03f * std::exp(-sq((p.x - SO.x - HX) * 18.f)));
        k.layer(soil, soilS, V3{0.74f, 0.54f, 0.34f});
        float stripe = p.y - (GY - 0.16f + 0.01f * std::sin(p.x * 17.f + 1));
        k.layer(stripe, stripe - SO.y, V3{0.64f, 0.44f, 0.26f});
        // little grass tufts
        for (int i = 0; i < 7; i++) {
            float gx = -0.5f + i * 0.17f; if (std::fabs(gx - HX) < 0.08f) continue;
            V2 tri[3] = {{gx - 0.02f, GY - 0.005f}, {gx + 0.02f, GY - 0.005f}, {gx + 0.005f * std::sin(t * 2 + i), GY + 0.045f}};
            k.layer(sdPoly(tri, 3, p), sdPoly(tri, 3, p - SO * 0.6f), V3{0.3f, 0.65f, 0.25f}, 0.2f);
        }
    }
    if (s.seedOn) { float sd = sdCircle(V2{p.x - s.seed.x, (p.y - s.seed.y) * 0.75f}, 0.016f); k.layer(sd, sd + 0.01f, V3{0.4f, 0.25f, 0.12f}); }
    // rain cloud and paper raindrops
    {
        V3 cc = mix(V3{1.1f, 1.08f, 1.05f}, V3{0.55f, 0.6f, 0.72f}, s.rcGrey);
        if (s.rain > 0) {
            for (int i = 0; i < 9; i++) {
                float rx = s.rc.x - 0.2f + i * 0.05f;
                float ph = (float)std::fmod(t * 1.6 + rnd(i, 3), 1.0);
                float ry = s.rc.y - 0.07f - ph * (s.rc.y - 0.07f - GY - 0.05f);
                if (ry < s.top.y + 0.02f && std::fabs(rx - s.top.x) < 0.03f && s.grow > 0.2f) continue;
                V2 c{rx, ry};
                float d = std::min(sdCircle(p - c, 0.016f), sdSeg(p, c, c + V2{0, 0.032f}) - 0.006f);
                k.layer(d * (s.rain > 0.5f ? 1.f : 1.f), d + 0.02f, V3{0.4f, 0.65f, 1.0f}, 0.1f);
            }
        }
        k.layer(cloudSd(p, s.rc, 1.0f), cloudSd(p - SO * 1.4f, s.rc, 1.0f), cc);
        if (s.rcGrey > 0.5f && s.rain > 0) {
            V2 q = p - s.rc - V2{0.0f, 0.0f};
            float eyes = std::min(sdSeg(q, {-0.05f, 0.03f}, {-0.025f, 0.03f}), sdSeg(q, {0.02f, 0.03f}, {0.045f, 0.03f})) - 0.005f;
            k.layer(eyes, 1, V3{0.2f, 0.22f, 0.3f}, 0, 0);
        }
    }
    // bee
    if (s.beeOn > 0) {
        V2 q = (p - s.bee) * (1 / 1.6f), qs = q - SO * (0.8f / 1.6f);
        k.dsc = 1.6f;
        float fl = 0.5f + 0.5f * (float)std::sin(s.t * 50);
        float w = std::min(sdCircle(q - V2{-0.01f, 0.03f + 0.005f * fl}, 0.022f), sdCircle(q - V2{0.012f, 0.032f + 0.005f * fl}, 0.018f));
        k.layer(w, w + 1, V3{0.9f, 0.97f, 1.05f}, 0, 0.5f);
        float b = sdCircle(q * 1.f - V2{0, 0}, 0.03f);
        b = sdCircle(V2{q.x / 1.4f, q.y}, 0.024f);
        k.layer(b, sdCircle(V2{qs.x / 1.4f, qs.y}, 0.024f), V3{1.1f, 0.8f, 0.1f});
        float st = std::max(b, std::fabs(std::fmod(q.x + 0.1f, 0.022f) - 0.011f) - 0.004f);
        k.layer(st, 1, V3{0.08f, 0.06f, 0.05f}, 0, 0);
        k.layer(sdCircle(q - V2{0.022f, 0.006f}, 0.004f), 1, V3{0.02f, 0.02f, 0.02f}, 0, 0);
        k.dsc = 1;
    }
    if (s.bugOn) ladybug(k, s, p);
    // paper vignette
    float vig = 1 - 0.18f * (x * x * 1.8f + y * y * 0.35f);
    return k.c * vig;
}

int main(int argc, char** argv) { RAW_SRGB = true; return runFrames(argc, argv, 1, 1, prep, pixel); }
