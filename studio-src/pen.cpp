// "Chhotu Penguin aur Machli" - 3D animated style (ray-marched SDFs, ACES).
#include "rm3d.hpp"
#include "timeline7.hpp"
using namespace tl;

struct Peng { V3 pos; float yaw, lean, roll, sqY, flapL, flapR, hYaw, hPitch, blink, lookX, lookY; };
struct Fish { V3 pos; float yaw, pitch, roll, wag; bool on; };
struct Drop { V3 c; float r; };
struct Ripple { float x, z, age, amp; };
struct St { double t; Peng P; Fish F; V3 pcen, fcen; std::vector<Drop> drops; std::vector<Ripple> rip; Cam cam; };

static const V3 FLOE_C{-0.05f, 0.f, -0.25f};
static const V3 KEY = norm(V3{0.55f, 0.75f, 0.45f});
static const V3 KEYC = V3{1.0f, 0.88f, 0.72f} * 2.3f;
static const V3 SUN = norm(V3{0.45f, 0.28f, -1.f});

static inline float E(double a, double b, double t) { return (float)ease(a, b, t); }
static inline float S(double a, double b, double t) { return (float)ss(a, b, t); }

// ---- penguin transform ----
static V3 pToLocal(const Peng& P, V3 p) {
    V3 q = p - P.pos;
    q = rotY3(q, -P.yaw); q = rotX3(q, -P.lean); q = rotZ3(q, -P.roll);
    return q;
}
static V3 pToWorld(const Peng& P, V3 q) { return P.pos + rotY3(rotX3(rotZ3(q, P.roll), P.lean), P.yaw); }

// ---- animation ----
static V3 arc(V3 a, V3 b, float h, float f) { V3 p = mix(a, b, f); p.y += 4 * h * f * (1 - f); return p; }

static Peng animPeng(double t) {
    Peng P{{-0.1f, 0.12f, 0.f}, 0, 0, 0, 1, 0.1f, 0.1f, 0, 0, 0, 0, 0};
    // idle breathing + early look at the fish
    P.sqY = 1 + 0.015f * (float)std::sin(t * 4);
    if (t < 1.8) { float k = S(0.5, 0.9, t) * (1 - S(1.5, 1.9, t)); P.hYaw = 0.7f * k; P.lookX = k; P.hPitch = -0.2f * k; }
    // excited hops and flaps
    if (t >= 1.8 && t < 3.0) {
        P.flapL = P.flapR = 0.7f + 0.5f * (float)std::sin(t * 32);
        for (double h : {HOP1, HOP2}) if (t >= h && t < h + 0.35) P.pos.y += 0.16f * (float)std::sin(PI * (t - h) / 0.35);
        P.lookX = 0.6f;
    }
    // waddle to the edge
    if (t >= WADDLE0) {
        float f = E(WADDLE0, WADDLE1, t); P.pos.x = mixf(-0.1f, 0.45f, f);
        if (t < WADDLE1) { float ph = (float)((t - WADDLE0) * 9); P.roll = 0.16f * std::sin(ph); P.pos.y += 0.03f * std::fabs(std::sin(ph)); P.yaw = 0.5f * std::sin((float)PI * f); P.flapL = P.flapR = 0.25f + 0.1f * std::sin(ph); }
    }
    // fish arcs overhead: head follows, then a dizzy spin
    if (t >= JUMP2_0 && t < SPIN0) { float f = S(JUMP2_0, JUMP2_1, t); P.hPitch = -0.5f * std::sin((float)PI * f); P.hYaw = mixf(0.8f, -0.4f, f); P.lookY = 0.8f; P.lookX = mixf(1.f, -1.f, f); }
    if (t >= SPIN0 && t < WOBBLE1) {
        P.yaw = -(float)(2 * PI) * E(SPIN0, SPIN1, t);
        float w = (float)std::max(0.0, t - SPIN0);
        P.roll = 0.22f * std::sin(w * 13) * std::exp(-w * 1.2f); P.flapL = P.flapR = 0.6f;
        P.lookX = 0.8f * std::sin(w * 17); P.lookY = 0.8f * std::cos(w * 17);
    }
    // turn right, belly-flop and slide off the floe
    if (t >= SLIDE0) {
        P.yaw = (float)(PI / 2) * E(SLIDE0, FLOP, t);
        P.lean = 1.45f * E(FLOP - 0.15, FLOP + 0.1, t);
        P.pos.y += 0.2f * S(FLOP - 0.1, FLOP + 0.05, t);
        P.flapL = P.flapR = 0.9f * S(FLOP - 0.2, FLOP, t);
        float sx = E(FLOP, SPLASH - 0.05, t);
        P.pos.x = mixf(0.45f, 1.25f, (float)(sx * 0.7 + 0.3 * S(FLOP, SPLASH, t)));
        if (t > 8.35) { float u = (float)(t - 8.35); P.pos.y -= 3.5f * u * u + 0.4f * u; P.lean += 0.6f * S(8.35, 8.7, t); }
        P.lookY = -0.3f;
    }
    // underwater
    if (t >= 8.9 && t < POPUP) P.pos = {1.2f, -1.6f, 0.1f};
    // burst up and land back on the floe, fish on head
    if (t >= POPUP) {
        float f = (float)std::min(1.0, (t - POPUP) / (LAND - POPUP));
        P.pos = arc(V3{1.25f, -0.55f, 0.1f}, V3{0.3f, 0.12f, 0.05f}, 0.75f, f);
        P.yaw = (float)(PI / 2) * (1 - f) - (float)(PI * 2) * E(POPUP, LAND, t);
        P.lean = 0; P.flapL = P.flapR = 1.2f * (1 - f) + 0.2f;
        if (t >= LAND) { float u = (float)(t - LAND); P.sqY = 1 - 0.28f * std::exp(-u * 7) * std::cos(u * 22); P.yaw = 0; }
    }
    // cross-eyed look up at the fish on its head
    if (t >= LOOKUP0 && t < FISHOFF0 + 0.3) { float k = S(LOOKUP0, LOOKUP0 + 0.3, t); P.lookY = 1.f * k; P.lookX = 0; P.hPitch = -0.25f * k; }
    if (t >= BLINK && t < BLINK + 0.18) P.blink = 1;
    // fish hops off: head follows
    if (t >= FISHOFF0 && t < FJ[0]) { float f = S(FISHOFF0, FISHOFF1, t); P.hYaw = 0.8f * f; P.lookX = f; P.lookY = 1 - f; P.hPitch = -0.25f * (1 - f); }
    // claps and bounces as the friend jumps
    if (t >= FJ[0] && t < WAVE0) {
        P.hYaw = 0.6f; P.lookX = 0.8f; P.yaw = 0.25f;
        for (double j : FJ) if (t >= j && t < j + 0.5) { float u = (float)((t - j) / 0.5); P.pos.y += 0.14f * std::sin((float)PI * u); P.flapL = P.flapR = 0.4f + 0.8f * std::fabs(std::sin(u * 3 * (float)PI)); }
    }
    if (t >= WAVE0) {
        float k = S(WAVE0, WAVE0 + 0.3, t);
        P.yaw = 0.25f * (1 - k); P.hYaw = 0.6f * (1 - k) + 0.15f * k; P.lookX = 0.8f * (1 - k) + 0.3f * k;
        P.flapR = mixf(0.1f, 2.4f + 0.35f * std::sin((float)(t - WAVE0) * 14), k);
        P.flapL = 0.1f + 0.1f * k;
        P.pos.y += 0.05f * std::fabs(std::sin((float)(t - WAVE0) * 7)) * k;
        if (t > 19.3 && t < 19.45) P.blink = 1;
    }
    return P;
}

static Fish animFish(double t, const Peng& P) {
    Fish F{{0, -3, 0}, 0, 0, 0, (float)std::sin(t * 18) * 0.4f, false};
    auto jump = [&](double t0, double t1, V3 a, V3 b, float h) {
        if (t < t0 || t >= t1) return false;
        float f = (float)((t - t0) / (t1 - t0));
        F.pos = arc(a, b, h, f); F.on = true;
        V3 d = b - a; F.yaw = std::atan2(-d.z, d.x);
        float horiz = std::sqrt(d.x * d.x + d.z * d.z), vy = 4 * h * (1 - 2 * f) + d.y;
        F.pitch = std::atan2(vy, horiz);
        return true;
    };
    jump(JUMP1_0, JUMP1_1, {1.0f, -0.12f, 0.6f}, {1.45f, -0.12f, 0.05f}, 0.6f);
    jump(JUMP2_0, JUMP2_1, {1.3f, -0.12f, 0.35f}, {-1.5f, -0.12f, 0.5f}, 1.6f);
    if (t >= POPUP && t < FISHOFF0) {
        F.on = true; F.pos = pToWorld(P, V3{0, 0.96f * P.sqY, 0}) + V3{0, 0.02f, 0};
        F.yaw = 0.3f; F.pitch = 0; F.roll = (float)(PI / 2) * 0.85f;  // lying on its side
        F.wag = (float)std::sin(t * 9) * 0.6f;
        if (t < LAND) F.roll = 0.3f;
    }
    if (t >= FISHOFF0) {
        V3 head = pToWorld(P, V3{0, 0.98f, 0});
        jump(FISHOFF0, FISHOFF1, head, {1.4f, -0.12f, 0.3f}, 0.45f);
    }
    for (int i = 0; i < 3; i++) {
        V3 a{1.55f, -0.12f, -0.25f}, b{1.05f, -0.12f, 0.5f};
        if (i % 2) std::swap(a, b);
        jump(FJ[i], FJ[i] + FJ_DUR, a, b, 0.55f);
    }
    if (t >= WAVE0) {
        F.on = true; float u = (float)(t - WAVE0);
        F.pos = {1.02f, -0.06f + 0.09f * S(WAVE0, WAVE0 + 0.4, t) + 0.015f * std::sin(u * 5), 0.6f};
        F.yaw = (float)(PI / 2) * 0.9f; F.pitch = 1.25f; F.wag = 0.5f * std::sin(u * 12);
    }
    return F;
}

struct SplashEv { double t; float x, z, big; };
static const SplashEv SPL[] = {
    {JUMP1_0, 1.0f, 0.6f, 0.6f}, {JUMP1_1, 1.45f, 0.05f, 0.6f}, {JUMP2_0, 1.3f, 0.35f, 0.7f}, {JUMP2_1, -1.5f, 0.5f, 0.7f},
    {SPLASH, 1.22f, 0.1f, 1.6f}, {POPUP, 1.25f, 0.1f, 1.4f}, {FISHOFF1, 1.4f, 0.3f, 0.6f},
    {FJ[0], 1.55f, -0.25f, 0.5f}, {FJ[0] + FJ_DUR, 1.05f, 0.5f, 0.5f}, {FJ[1], 1.05f, 0.5f, 0.5f}, {FJ[1] + FJ_DUR, 1.55f, -0.25f, 0.5f},
    {FJ[2], 1.55f, -0.25f, 0.5f}, {FJ[2] + FJ_DUR, 1.05f, 0.5f, 0.5f}, {WAVE0 + 0.1, 1.02f, 0.6f, 0.3f}};

static St prep(int frame) {
    St s; s.t = frame / 24.0; double t = s.t;
    s.P = animPeng(t); s.F = animFish(t, s.P);
    s.pcen = pToWorld(s.P, V3{0, 0.5f, 0}); s.fcen = s.F.pos;
    for (auto& e : SPL) {
        double age = t - e.t;
        if (age >= 0 && age < 4.0) s.rip.push_back({e.x, e.z, (float)age, e.big});
        if (age >= 0 && age < 0.9) {
            int n = (int)(8 + 10 * e.big);
            for (int i = 0; i < n; i++) {
                float a = (float)(rnd(i, (uint32_t)(e.t * 100)) * 2 * PI), sp = 0.35f + 0.5f * (float)rnd(i + 50, (uint32_t)(e.t * 100));
                float vy = (1.4f + 1.2f * (float)rnd(i + 99, (uint32_t)(e.t * 100))) * std::sqrt(e.big);
                float u = (float)age;
                V3 c{e.x + std::cos(a) * sp * u * e.big, vy * u - 4.9f * u * u, e.z + std::sin(a) * sp * u * e.big};
                if (c.y > -0.02f) s.drops.push_back({c, (0.010f + 0.008f * e.big) * (1 - u / 0.9f) + 0.004f});
            }
        }
    }
    // camera: gentle push-in, follows the action a little
    float fx = clampf(s.P.pos.x, -0.3f, 1.0f) - 0.2f;
    V3 ro{0.5f + 0.08f * fx, 1.0f - 0.08f * S(0, 20, t), 3.2f - 0.3f * S(0, 20, t)};
    V3 ta{0.52f + 0.1f * fx, 0.4f, 0.f};
    s.cam = lookAt(ro, ta, 1.62f);
    return s;
}

// ---- SDFs ----
enum { M_BLACK, M_WHITE, M_ORANGE, M_EYE, M_PUPIL, M_SNOW, M_FISH, M_FIN, M_DROP, M_LID };

static void penguin(const Peng& P, V3 p, Hit& h) {
    V3 q = pToLocal(P, p);
    float sy = P.sqY, sx = 1 / std::sqrt(sy);
    V3 l{q.x / sx, q.y / sy, q.z / sx};
    float k = std::min(sy, sx);
    Hit g{1e9f, -1};
    // body
    float body = sEll(l - V3{0, 0.36f, 0}, {0.25f, 0.34f, 0.23f});
    // head (rotates about the neck)
    V3 hp = l - V3{0, 0.6f, 0};
    hp = rotY3(hp, -P.hYaw); hp = rotX3(hp, -P.hPitch); hp = hp + V3{0, 0.6f, 0};
    float head = sSphere(hp - V3{0, 0.75f, 0.02f}, 0.175f);
    float bh = smin3(body, head, 0.09f);
    bool belly = l.z > 0.02f && sq(l.x / 0.19f) + sq((l.y - 0.33f) / 0.29f) < 1;
    bool face = hp.z > 0.06f && (sq(hp.x / 0.125f) + sq((hp.y - 0.74f) / 0.1f) < 1);
    U(g, bh, belly || face ? M_WHITE : M_BLACK);
    // beak
    U(g, sEll(hp - V3{0, 0.715f, 0.19f}, {0.055f, 0.03f, 0.07f}), M_ORANGE);
    // eyes
    for (int sgn : {-1, 1}) {
        V3 ec{sgn * 0.068f, 0.79f, 0.142f};
        if (P.blink > 0.5f) { U(g, sEll(hp - ec, {0.042f, 0.008f, 0.02f}), M_LID); continue; }
        U(g, sSphere(hp - ec, 0.052f), M_EYE);
        V3 pc = ec + V3{P.lookX * 0.018f - sgn * 0.004f * (P.lookY > 0.9f ? 3.f : 0.f), P.lookY * 0.02f, 0.032f};
        U(g, sSphere(hp - pc, 0.029f), M_PUPIL);
    }
    // flippers
    for (int sgn : {-1, 1}) {
        float fl = sgn < 0 ? P.flapL : P.flapR;
        V3 sp = l - V3{sgn * 0.215f, 0.54f, 0.f};
        sp = rotZ3(sp, -sgn * fl);
        U(g, sEll(sp - V3{sgn * 0.02f, -0.17f, 0}, {0.045f, 0.19f, 0.09f}), M_BLACK);
    }
    // feet
    for (int sgn : {-1, 1}) U(g, sEll(l - V3{sgn * 0.095f, 0.025f, 0.09f}, {0.07f, 0.028f, 0.1f}), M_ORANGE);
    g.d *= k;
    U(h, g.d, g.m);
}

static void fish(const Fish& F, V3 p, Hit& h) {
    V3 q = p - F.pos;
    q = rotY3(q, -F.yaw);   // fish faces +x when yaw 0 ... yaw here is around y with atan2(-dz,dx)
    q = rotZ3(q, -F.pitch);
    q = rotX3(q, -F.roll);
    U(h, sEll(q, {0.11f, 0.065f, 0.038f}), M_FISH);
    V3 tq = q - V3{-0.1f, 0, 0}; tq = rotY3(tq, F.wag); tq = tq - V3{-0.05f, 0, 0};
    U(h, sEll(tq, {0.05f, 0.065f, 0.012f}), M_FIN);
    U(h, sEll(q - V3{0, 0.06f, 0}, {0.05f, 0.03f, 0.01f}), M_FIN);
    for (int sgn : {-1, 1}) U(h, sSphere(q - V3{0.06f, 0.015f, sgn * 0.028f}, 0.013f), M_PUPIL);
}

static Hit map(const St& s, V3 p) {
    Hit h{1e9f, -1};
    // ice floe
    {
        V3 q = p - FLOE_C;
        float r = std::sqrt(q.x * q.x + q.z * q.z), a = std::atan2(q.z, q.x);
        float R = 0.97f + 0.07f * std::sin(3 * a + 1) + 0.04f * std::sin(7 * a + 2) + 0.02f * std::sin(13 * a);
        float top = 0.12f + 0.012f * noise3(p * 6.f);
        float dx = r - R, dy = std::max(q.y - top, -0.3f - q.y);
        float d = std::min(std::max(dx, dy), 0.f) + std::sqrt(sq(std::max(dx, 0.f)) + sq(std::max(dy, 0.f))) - 0.03f;
        U(h, d * 0.8f, M_SNOW);
    }
    float db = len(p - s.pcen) - 0.72f;
    if (db > 0.05f) U(h, db, M_BLACK); else penguin(s.P, p, h);
    if (s.F.on) { float df = len(p - s.fcen) - 0.22f; if (df > 0.05f) U(h, df, M_FISH); else fish(s.F, p, h); }
    for (auto& d : s.drops) U(h, len(p - d.c) - d.r, M_DROP);
    return h;
}

// ---- background ----
static V3 sky(V3 d, bool bergs = true) {
    float e = std::max(d.y, 0.f);
    V3 c = mix(V3{0.95f, 0.88f, 0.86f}, V3{0.16f, 0.42f, 0.95f} * 0.9f, std::pow(e, 0.4f));
    float sd = dot(d, SUN);
    c = c + V3{1.0f, 0.75f, 0.45f} * (0.6f * std::pow(std::max(sd, 0.f), 24.f)) + V3{1, 0.95f, 0.85f} * (sd > 0.9985f ? 6.f : 0.f);
    // soft clouds
    if (d.y > 0.02f) {
        V2 cp{d.x / d.y * 0.6f, d.z / d.y * 0.6f};
        float cl = sstep(0.55f, 0.8f, fbm(cp * 1.3f + V2{3, 1}));
        c = mix(c, V3{1.05f, 1.0f, 0.97f} * 1.2f, cl * 0.7f * sstep(0.02f, 0.15f, d.y));
    }
    // distant icebergs on the horizon
    float az = std::atan2(d.x, -d.z);
    float hb = 0.025f + 0.07f * std::max(0.f, fbm(V2{az * 4.f, 1.3f}, 3) - 0.38f) * 3.f;
    if (bergs && d.y > -0.01f && d.y < hb) {
        float side = 0.5f + 0.5f * std::sin(az * 40 + fbm(V2{az * 9, 2}) * 6);
        c = mix(V3{0.65f, 0.78f, 0.95f}, V3{1.1f, 1.08f, 1.05f}, 0.4f + 0.5f * side);
    }
    return c;
}

static V3 shadeObj(const St& s, V3 p, V3 rd, int m, bool cheap) {
    V3 n = normalAt(s, map, p);
    float sh = cheap ? 1.f : softShadow(s, map, p + n * 0.004f, KEY, 12.f, 4.f);
    float ao = cheap ? 1.f : ambOcc(s, map, p, n);
    V3 base{0.5f, 0.5f, 0.5f}; float spec = 0.2f, gloss = 30, wrap = 0.2f;
    switch (m) {
        case M_BLACK: base = {0.03f, 0.035f, 0.05f}; spec = 0.35f; gloss = 25; break;
        case M_LID: base = {0.02f, 0.02f, 0.03f}; spec = 0.1f; break;
        case M_WHITE: {
            base = {0.86f, 0.86f, 0.83f}; wrap = 0.5f;
            V3 l = pToLocal(s.P, p);
            V3 hp = l - V3{0, 0.6f, 0}; hp = rotY3(hp, -s.P.hYaw); hp = rotX3(hp, -s.P.hPitch); hp = hp + V3{0, 0.6f, 0};
            for (int sgn : {-1, 1}) { float dd = len(hp - V3{sgn * 0.1f, 0.71f, 0.14f}); base = mix(base, V3{1.0f, 0.45f, 0.5f}, 0.55f * (1 - sstep(0.02f, 0.045f, dd))); }
            break;
        }
        case M_ORANGE: base = {1.0f, 0.42f, 0.06f}; spec = 0.3f; gloss = 40; break;
        case M_EYE: base = {0.95f, 0.95f, 0.95f}; spec = 0.6f; gloss = 120; break;
        case M_PUPIL: base = {0.01f, 0.01f, 0.015f}; spec = 1.5f; gloss = 300; break;
        case M_SNOW: {
            base = {0.8f, 0.88f, 1.0f}; wrap = 0.4f; spec = 0.15f; gloss = 20;
            float g = hash((uint32_t)(p.x * 900) * 31u ^ (uint32_t)(p.z * 900) * 17u) / 4294967296.f;
            if (g > 0.996f && n.y > 0.7f) base = base * 3.f;
            if (p.y < 0.08f) base = mix(base, V3{0.45f, 0.75f, 0.95f}, sstep(0.08f, -0.1f, p.y));
            break;
        }
        case M_FISH: {
            V3 q = p - s.F.pos; q = rotY3(q, -s.F.yaw); q = rotZ3(q, -s.F.pitch); q = rotX3(q, -s.F.roll);
            base = mix(V3{1.0f, 0.78f, 0.25f}, V3{1.0f, 0.38f, 0.05f}, sstep(-0.03f, 0.04f, q.y));
            spec = 0.6f; gloss = 60; break;
        }
        case M_FIN: base = {1.0f, 0.5f, 0.15f}; wrap = 0.8f; spec = 0.3f; break;
        case M_DROP: base = {0.6f, 0.82f, 1.0f}; spec = 1.2f; gloss = 80; wrap = 0.6f; break;
    }
    V3 c = light3(base, n, rd, sh, ao, KEY, KEYC, spec, gloss, wrap);
    if (m == M_SNOW) c = c + base * V3{0.5f, 0.62f, 0.8f} * (0.45f * ao);  // snow bounce light keeps shadows airy
    // sky reflection on glossy bits
    if (m == M_EYE || m == M_PUPIL || m == M_DROP || m == M_BLACK) {
        float fr = std::pow(clampf(1 + dot(n, rd), 0, 1), 4.f);
        c = c + sky(reflect3(rd, n)) * ((m == M_BLACK ? 0.08f : 0.15f) + 0.4f * fr);
    }
    return c;
}

static float waveH(const St& s, float x, float z, float fade) {
    float t = (float)s.t;
    float hgt = fade * 0.008f * std::sin(x * 7 + t * 1.7f) + fade * 0.006f * std::sin(z * 9 - t * 2.1f + x * 3) + fade * fade * 0.004f * std::sin((x + z) * 17 + t * 3);
    for (auto& r : s.rip) {
        float d = std::sqrt(sq(x - r.x) + sq(z - r.z)), front = 0.55f * r.age + 0.03f;
        float env = std::exp(-sq((d - front) / (0.12f + 0.1f * r.age))) * std::exp(-r.age * 1.1f);
        hgt += 0.025f * r.amp * env * std::sin((d - front) * 45);
    }
    return hgt;
}

static V3 render(const St& s, V3 ro, V3 rd) {
    int m; float th = march(s, map, ro, rd, 14.f, m);
    float tw = rd.y < 0 ? -ro.y / rd.y : 1e9f;
    if (th > 0 && (th < tw || (ro + rd * th).y > 0)) return shadeObj(s, ro + rd * th, rd, m, false);
    if (tw > 1e8f) return sky(rd);
    // water surface
    V3 p = ro + rd * tw;
    float e = 0.01f;
    float fade = std::exp(-std::max(0.f, tw - 1.5f) * 2.2f);
    float h0 = waveH(s, p.x, p.z, fade);
    V3 n = norm(V3{-(waveH(s, p.x + e, p.z, fade) - h0) / e, 1, -(waveH(s, p.x, p.z + e, fade) - h0) / e});
    float fr = 0.03f + 0.97f * std::pow(clampf(1 + dot(rd, n), 0, 1), 5.f);
    V3 rr = reflect3(rd, n);
    V3 refl;
    int mr; float tr = march(s, map, p + n * 0.01f, rr, 5.f, mr);
    refl = tr > 0 ? shadeObj(s, p + rr * tr, rr, mr, true) : sky(norm(V3{rr.x, std::max(rr.y, 0.05f), rr.z}), false);
    // looking into the water: deep teal + whatever is just below
    V3 deep = V3{0.02f, 0.18f, 0.28f} + V3{0.05f, 0.3f, 0.3f} * std::exp(-tw * 0.15f);
    V3 rd2 = norm(V3{rd.x, rd.y * 1.6f, rd.z});
    int mu; float tu = march(s, map, p, rd2, 1.2f, mu);
    if (tu > 0) { float a = std::exp(-tu * 4.f); deep = mix(deep, shadeObj(s, p + rd2 * tu, rd2, mu, true) * V3{0.5f, 0.85f, 0.9f}, a); }
    // contact foam around the floe
    V3 q = p - FLOE_C; float r = std::sqrt(q.x * q.x + q.z * q.z), a = std::atan2(q.z, q.x);
    float R = 0.97f + 0.07f * std::sin(3 * a + 1) + 0.04f * std::sin(7 * a + 2) + 0.02f * std::sin(13 * a);
    float foam = (1 - sstep(0.0f, 0.06f, r - R - 0.02f)) * (0.6f + 0.4f * noise(V2{p.x * 30, p.z * 30}));
    for (auto& rp : s.rip) { float d = std::sqrt(sq(p.x - rp.x) + sq(p.z - rp.z)); foam += 0.8f * rp.amp * std::exp(-rp.age * 3.f) * (1 - sstep(0.f, 0.08f + 0.1f * rp.amp, d - 0.3f * rp.age)); }
    V3 c = mix(deep, refl, fr);
    c = c + KEYC * (std::pow(clampf(dot(n, norm(KEY - rd)), 0, 1), 300.f) * 1.5f);
    c = mix(c, V3{0.95f, 0.98f, 1.f} * 1.1f, clampf(foam, 0, 1) * 0.85f);
    return c;
}

static V3 pixel(const St& s, float x, float y) {
    V3 rd = camRay(s.cam, x, y);
    V3 c = render(s, s.cam.ro, rd);
    float vig = 1 - 0.18f * (x * x * 1.5f + y * y * 0.4f);
    return c * vig;
}

int main(int argc, char** argv) { return runFrames(argc, argv, 1, 1, prep, pixel); }
