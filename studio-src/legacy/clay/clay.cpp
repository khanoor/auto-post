// "Tug": a claymation reel. A clay chick, a clay worm, a pressed-clay garden.
// Technique from style #370: pressed superellipsoid slabs with flattened tops, thumbprint ridges
// carried in each body's own material coordinates, a waxy broad highlight, poses held on twos.
// Usage: ./render WIDTH HEIGHT FIRST COUNT  -> packed RGB24 frames on stdout.
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <thread>
#include <vector>
#include "timeline.hpp"

// ---------------- math ----------------
struct V { float x, y, z; };
static inline V v3(float a, float b, float c) { return {a, b, c}; }
static inline V operator+(V a, V b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
static inline V operator-(V a, V b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
static inline V operator-(V a) { return {-a.x, -a.y, -a.z}; }
static inline V operator*(V a, float s) { return {a.x * s, a.y * s, a.z * s}; }
static inline V operator*(float s, V a) { return a * s; }
static inline V operator*(V a, V b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
static inline V operator/(V a, V b) { return {a.x / b.x, a.y / b.y, a.z / b.z}; }
static inline float dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline V cross(V a, V b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
static inline float len(V a) { return std::sqrt(dot(a, a)); }
static inline V norm(V a) { float l = len(a); return l > 1e-9f ? a * (1 / l) : v3(0, 1, 0); }
static inline float mixf(float a, float b, float t) { return a + (b - a) * t; }
static inline V mix(V a, V b, float t) { return a + (b - a) * t; }
static inline float clampf(float x, float a, float b) { return x < a ? a : x > b ? b : x; }
static inline float sstep(float a, float b, float x) { float t = clampf((x - a) / (b - a), 0, 1); return t * t * (3 - 2 * t); }
static inline V vmax(V a, float m) { return {std::max(a.x, m), std::max(a.y, m), std::max(a.z, m)}; }
static inline V vabs(V a) { return {std::fabs(a.x), std::fabs(a.y), std::fabs(a.z)}; }
static inline V reflect(V d, V n) { return d - n * (2 * dot(d, n)); }
static inline float deg(float d) { return d * (float)tl::PI / 180.f; }
static inline float fract(float x) { return x - std::floor(x); }

struct M { V r0, r1, r2; };
static inline V mul(const M& m, V v) { return {dot(m.r0, v), dot(m.r1, v), dot(m.r2, v)}; }
static inline V mulT(const M& m, V v) { return m.r0 * v.x + m.r1 * v.y + m.r2 * v.z; }
static inline M rotX(float a) { float c = std::cos(a), s = std::sin(a); return {{1, 0, 0}, {0, c, -s}, {0, s, c}}; }
static inline M rotY(float a) { float c = std::cos(a), s = std::sin(a); return {{c, 0, s}, {0, 1, 0}, {-s, 0, c}}; }
static inline M rotZ(float a) { float c = std::cos(a), s = std::sin(a); return {{c, -s, 0}, {s, c, 0}, {0, 0, 1}}; }

// ---------------- noise ----------------
static inline float h3(int x, int y, int z) { return tl::hash((uint32_t)x * 73856093u ^ (uint32_t)y * 19349663u ^ (uint32_t)z * 83492791u) / 4294967296.0f; }
static float vnoise(V p) {
    int ix = (int)std::floor(p.x), iy = (int)std::floor(p.y), iz = (int)std::floor(p.z);
    float fx = p.x - ix, fy = p.y - iy, fz = p.z - iz;
    fx = fx * fx * (3 - 2 * fx); fy = fy * fy * (3 - 2 * fy); fz = fz * fz * (3 - 2 * fz);
    float a = mixf(h3(ix, iy, iz), h3(ix + 1, iy, iz), fx), b = mixf(h3(ix, iy + 1, iz), h3(ix + 1, iy + 1, iz), fx);
    float c = mixf(h3(ix, iy, iz + 1), h3(ix + 1, iy, iz + 1), fx), d = mixf(h3(ix, iy + 1, iz + 1), h3(ix + 1, iy + 1, iz + 1), fx);
    return mixf(mixf(a, b, fy), mixf(c, d, fy), fz);
}
static float fbm(V p) { float s = 0, a = .5f; for (int i = 0; i < 4; i++) { s += a * vnoise(p); p = p * 2.03f + v3(1.7f, 9.2f, 3.1f); a *= .5f; } return s; }

// ---------------- SDF primitives ----------------
static inline float sdEll(V p, V r) {
    float k0 = len(p / r), k1 = len(p / (r * r));
    return k1 > 1e-6f ? k0 * (k0 - 1) / k1 : -std::min(r.x, std::min(r.y, r.z));
}
// pressed clay slab: superellipsoid (exponent k) — rounder than a box, flatter than an egg
static inline float sdSlab(V p, V r, float k) {
    V q = vabs(p / r);
    float s = std::pow(std::pow(q.x, k) + std::pow(q.y, k) + std::pow(q.z, k), 1 / k);
    return (s - 1) * std::min(r.x, std::min(r.y, r.z)) * 0.9f;
}
static inline float sdTaper(V p, V a, V b, float ra, float rb, float* hh = nullptr) {
    V pa = p - a, ba = b - a;
    float h = clampf(dot(pa, ba) / std::max(dot(ba, ba), 1e-6f), 0, 1);
    if (hh) *hh = h;
    return len(pa - ba * h) - mixf(ra, rb, h);
}
static inline float sdCyl(V p, float r, float h) {
    float dx = std::sqrt(p.x * p.x + p.z * p.z) - r, dy = std::fabs(p.y) - h;
    return std::min(std::max(dx, dy), 0.f) + std::sqrt(std::max(dx, 0.f) * std::max(dx, 0.f) + std::max(dy, 0.f) * std::max(dy, 0.f));
}
static inline float sdTorus(V p, float R, float r) { float q = std::sqrt(p.x * p.x + p.z * p.z) - R; return std::sqrt(q * q + p.y * p.y) - r; }
static inline float smin(float a, float b, float k) { float h = clampf(.5f + .5f * (b - a) / k, 0, 1); return mixf(b, a, h) - k * h * (1 - h); }
static inline float boxDist(V p, V mn, V mx) { V c = (mn + mx) * .5f, e = (mx - mn) * .5f; return len(vmax(vabs(p - c) - e, 0)); }

// ---------------- materials ----------------
enum { M_GROUND = 1, M_SKY, M_CLOUD, M_SUN, M_CHICK, M_ORANGE, M_EYEW, M_PUPIL, M_WORM, M_STEM, M_PETAL, M_PEBBLE, M_BELLY };
struct Hit { float d; int m; V uv; };
static inline void U(Hit& h, float d, int m, V uv) { if (d < h.d) { h.d = d; h.m = m; h.uv = uv; } }

// ---------------- characters ----------------
struct Chick {
    V P; float yaw, lean, flip, s, beak, wing, eyeOpen; float lookX, lookY; V tuft;  // head-tuft tip, chick-local
};
static const V TAIL_BASE{0, 3.0f, -2.55f}, TAIL_REST{0, 3.75f, -3.85f}, BEAK_HOLD{0, 3.42f, 3.95f};
static const V TUFT_BASE{0, 6.1f, 0.2f}, TUFT_REST{0, 7.05f, 0.05f};
static V chickToWorld(const Chick& c, V l) {
    float sq = std::sqrt(c.s);
    V v{l.x / sq, l.y * c.s, l.z / sq};
    V cc{0, 3.4f * c.s, 0};
    v = cc + mul(rotX(-c.flip), v - cc);
    V pv{0, 0.3f, 0};
    v = pv + mul(rotX(c.lean), v - pv);
    return c.P + mul(rotY(c.yaw), v);
}
static V worldToChick(const Chick& c, V p) {
    V v = mulT(rotY(c.yaw), p - c.P);
    V pv{0, 0.3f, 0};
    v = pv + mulT(rotX(c.lean), v - pv);
    float sq = std::sqrt(c.s);
    V cc{0, 3.4f * c.s, 0};
    v = cc + mulT(rotX(-c.flip), v - cc);
    return {v.x * sq, v.y / c.s, v.z * sq};
}

constexpr int WN = 22;
struct Worm { bool on; V pt[WN + 1]; float r; V head, fwd, side, up; V mn, mx; };
static void makeWorm(Worm& w, V hole, V head, V headDir) {
    w.on = head.y > -1.2f;
    if (!w.on) return;
    V P0 = hole - v3(0, 3.0f, 0), P1 = hole + v3(0, std::min(2.2f, std::max(0.6f, head.y * 0.7f)), 0);
    V P2 = head - headDir * std::min(2.0f, std::max(0.8f, len(head - hole) * 0.35f)), P3 = head;
    float L = 0;
    for (int i = 0; i <= WN; i++) {
        float u = (float)i / WN, a = 1 - u;
        w.pt[i] = P0 * (a * a * a) + P1 * (3 * a * a * u) + P2 * (3 * a * u * u) + P3 * (u * u * u);
        if (i) L += len(w.pt[i] - w.pt[i - 1]);
    }
    float visible = std::max(1.f, L - 3.0f);
    w.r = clampf(0.78f * std::sqrt(4.5f / std::max(visible, 4.5f)), 0.3f, 0.78f);  // volume stays put
    w.head = head;
    w.fwd = norm(headDir);
    w.side = norm(cross(v3(0, 1, 0), w.fwd));
    if (len(cross(v3(0, 1, 0), w.fwd)) < 0.2f) w.side = v3(1, 0, 0);
    w.up = cross(w.fwd, w.side);
    V mn = w.pt[0], mx = w.pt[0];
    for (auto& p : w.pt) { mn = {std::min(mn.x, p.x), std::min(mn.y, p.y), std::min(mn.z, p.z)}; mx = {std::max(mx.x, p.x), std::max(mx.y, p.y), std::max(mx.z, p.z)}; }
    w.mn = mn - v3(1.2f, 1.2f, 1.2f); w.mx = mx + v3(1.2f, 1.2f, 1.2f);
}

// ---------------- frame state ----------------
// Staging: hole A is in front and to the right, so the chick faces us three-quarters while it pulls
// back and away; the worm stretches diagonally across the frame.
static const V HOLE_A{5.0f, 0, -2.5f};
static const V FDIR = norm(v3(4.5f, 0, -5.5f));   // from the chick toward hole A
static const V S1 = HOLE_A - FDIR * 5.2f;
static const V PC = S1 - FDIR * 7.5f;
static const V PC2 = PC - FDIR * 3.0f;
static const V HOLE_B = PC2 - FDIR * 3.9f + v3(FDIR.z, 0, -FDIR.x) * 1.3f;  // just behind the chick
static const V CAM{0, 9.5f, -28};
static float yawTo(V from, V to) { return std::atan2(to.x - from.x, to.z - from.z); }
static const float YAW_F = std::atan2(FDIR.x, FDIR.z);

struct Frame { double t; int step; Chick c; Worm w[2]; float flick; V cam, tgt; };

static float landPulse(double x, float a) { return x > 0 ? (float)(-a * std::exp(-x * 8) * std::cos(x * 24)) : 0; }
static float bump(double a, double b, double t) { return (float)(tl::ss(a, a + (b - a) * 0.4, t) * (1 - tl::ss(a + (b - a) * 0.6, b, t))); }

static Frame build(int frame) {
    using namespace tl;
    double t = twos(frame);
    Frame F; F.t = t; F.step = frame / 2;
    Chick c{};
    c.yaw = deg(90); c.s = 1; c.beak = 0.04f; c.wing = 0.12f; c.eyeOpen = 1; c.tuft = TUFT_REST;
    // ---- entrance hops ----
    const V W[4] = {v3(-13, 0, 2.0f), v3(-8, 0, 1.8f), v3(-3.2f, 0, 1.6f), S1};
    c.P = W[0];
    for (int k = 0; k < 3; k++) {
        double u = (t - HOP_T[k]) / HOP_D;
        if (t >= HOP_T[k]) c.P = W[k + 1];
        if (u > 0 && u < 1) {
            c.P = W[k] + (W[k + 1] - W[k]) * (float)u + v3(0, (float)(2.8 * 4 * u * (1 - u)), 0);
            c.s += 0.16f * (float)std::sin(PI * u);
            c.lean = deg(-10 * (float)std::sin(PI * u));
            c.wing = 0.12f + 0.6f * (float)std::sin(PI * u);
        }
        c.s -= 0.2f * bump(HOP_T[k] - 0.14, HOP_T[k] + 0.02, t);
        c.s += landPulse(t - (HOP_T[k] + HOP_D), 0.26f);
    }
    // ---- turn to the hole, peer, surprise, lunge ----
    c.yaw = mixf(deg(90), YAW_F, (float)ease(TURN0, TURN1, t));
    float peer = (float)(ss(PEER0, PEER1, t) * (1 - ss(SURPRISE - 0.05, SURPRISE + 0.1, t)));
    c.lean += deg(20) * peer; c.lookY -= 0.6f * peer;
    float sur = (float)(ss(SURPRISE, SURPRISE + 0.1, t) * (1 - ss(LUNGE0 - 0.1, LUNGE0, t)));
    c.lean -= deg(10) * sur; c.eyeOpen += 0.25f * sur; c.s += 0.1f * sur; c.lookY += 0.2f * sur;
    float lunge = (float)(ss(LUNGE0, GRAB, t) * (1 - ss(GRAB + 0.1, GRAB + 0.3, t)));
    c.lean += deg(26) * lunge;
    c.beak += 0.55f * bump(LUNGE0, GRAB, t);
    // ---- tug of war ----
    double D = tugDist(t);
    bool tugging = t >= GRAB && t < SNAP;
    if (t >= GRAB) c.P = S1 - FDIR * (float)D;
    if (tugging) {
        c.lean -= deg(22) * (float)ss(GRAB, GRAB + 0.3, t);
        double pulling = 0;
        for (int i = 1; i < NTUG; i++) if (t > TUG[i - 1].t && t <= TUG[i].t && TUG[i].d > TUG[i - 1].d) pulling = 1;
        c.s -= 0.07f * (float)pulling;                   // straining low
        float strain = (float)ss(7.2, 8.4, t);
        c.yaw += deg(2.5f * strain * (float)std::sin(t * 61));
        c.s += 0.03f * strain * (float)std::sin(t * 47);
        c.eyeOpen = 0.55f + 0.2f * (float)(1 - strain);  // squeezing with effort
        c.wing = 0.12f + 0.35f * strain;
    }
    // ---- snap: backflip and splat ----
    if (t >= SNAP) {
        double u = ease(SNAP, LAND1, t);
        c.P = PC + (PC2 - PC) * (float)u + v3(0, (float)(4.5 * std::sin(PI * clamp01((t - SNAP) / (LAND1 - SNAP)))), 0);
        c.flip = (float)(2 * PI * u);
        c.lean = 0;
        c.s = 1 + 0.12f * (float)std::sin(PI * u);
        c.eyeOpen = 1.25f; c.beak = 0.45f * (float)(1 - ss(LAND1, LAND1 + 0.4, t)); c.wing = 0.9f * (float)(1 - ss(LAND1 - 0.1, LAND1 + 0.2, t)) + 0.12f;
        c.s += landPulse(t - LAND1, 0.45f);
        if (t > LAND1) { c.eyeOpen = 0.35f + 0.65f * (float)ss(LAND1 + 0.3, LAND1 + 0.7, t); }
        // dazed head shake, then a huff
        float sh = (float)(ss(SHAKE0, SHAKE0 + 0.05, t) * (1 - ss(SHAKE1 - 0.1, SHAKE1, t)));
        c.yaw += deg(18 * sh * (float)std::sin(2 * PI * 5 * (t - SHAKE0)));
        float huff = (float)(ss(HUFF0, HUFF0 + 0.1, t) * (1 - ss(HUFF1, HUFF1 + 0.2, t)));
        c.wing = std::max(c.wing, 0.12f + 0.75f * huff * (float)std::fabs(std::sin(2 * PI * 4 * t)));
        float glare = (float)(ss(HUFF0, HUFF0 + 0.2, t) * (1 - ss(JUMP0, JUMP0 + 0.05, t)));
        c.lean += deg(7) * glare; c.eyeOpen = std::min(c.eyeOpen, 1.f - 0.35f * glare); c.lookY -= 0.15f * glare;
        c.s -= 0.06f * huff * (float)std::fabs(std::sin(2 * PI * 4 * t));
    }
    // ---- the tail tug: eyes widen first, then a leap that turns it around ----
    float feel = (float)(ss(12.35, 12.55, t) * (1 - ss(JUMP0, JUMP0 + 0.1, t)));
    c.eyeOpen += 0.5f * feel; c.lookX += 0.45f * feel;
    if (t >= JUMP0) {
        double u = clamp01((t - JUMP0) / (JUMP1 - JUMP0));
        c.P = PC2 + v3(0, (float)(5.2 * 4 * u * (1 - u)), 0);
        c.s = 1 + 0.2f * (float)std::sin(PI * u);
        { float yb = yawTo(PC2, HOLE_B); while (yb < YAW_F) yb += 2 * (float)PI; c.yaw = mixf(YAW_F, yb, (float)ease(JUMP0, JUMP1 - 0.1, t)); }
        c.beak = 0.6f * (float)(1 - ss(JUMP0 + 0.25, JUMP0 + 0.45, t)) + 0.04f;
        c.wing = 0.12f + 0.95f * (float)std::sin(PI * u);
        c.eyeOpen = 1.3f; c.lean = 0; c.lookX = 0;
        c.s += landPulse(t - JUMP1, 0.35f);
        float stare = (float)(ss(JUMP1 + 0.1, JUMP1 + 0.4, t) * (1 - ss(LOOKCAM - 0.05, LOOKCAM + 0.1, t)));
        c.lean += deg(14) * stare; c.lookY -= 0.55f * stare; c.eyeOpen = mixf(c.eyeOpen, 0.85f, (float)ss(JUMP1, JUMP1 + 0.4, t));
        // slowly turn to the lens, deadpan
        float tc = (float)ease(LOOKCAM - 0.05, LOOKCAM + 0.3, t);
        { float yc = yawTo(PC2, CAM); while (yc > c.yaw) yc -= 2 * (float)PI; if (c.yaw - yc > (float)PI) yc += 2 * (float)PI; c.yaw = mixf(c.yaw, yc, tc); }
        c.lookY += 0.1f * tc;
        float bl = bump(BLINK, BLINK + 0.17, t);
        c.eyeOpen = mixf(c.eyeOpen, 0.05f, bl);
    }

    // ---- worm A ----
    V holeTop = HOLE_A + v3(0, 0.2f, 0);
    V toChick = norm(v3(-FDIR.x, 0.9f, -FDIR.z));
    V headA = HOLE_A - v3(0, 4, 0), dirA{0, 1, 0};
    if (t >= WORM_UP0 && t < SNAP) {
        double u = ease(WORM_UP0, WORM_UP1, t);
        headA = holeTop + v3(0, (float)(-1.2 + 4.2 * u), 0);
        double wig = ss(WORM_UP1, WORM_UP1 + 0.1, t) * (1 - ss(LUNGE0, GRAB, t));
        headA = headA + v3((float)(0.55 * wig * std::sin(2 * PI * 2.6 * t)), 0, (float)(0.3 * wig * std::cos(2 * PI * 2.6 * t)));
        dirA = norm(mix(v3(0, 1, 0), toChick, (float)(0.6 * ss(WORM_UP1, SURPRISE, t))));
        V bk = chickToWorld(c, BEAK_HOLD);
        double meet = ss(LUNGE0 + 0.15, GRAB, t);
        headA = mix(headA, bk, (float)meet);
        if (t >= GRAB) { headA = bk; dirA = norm(bk - (holeTop + v3(0, 1.5f, 0))); }
    } else if (t >= SNAP && t < WA_UP0) {
        double x = t - SNAP;
        V from = chickToWorld(c, BEAK_HOLD);
        // fly home with an elastic overshoot, then sink
        V home = holeTop + v3(0, 2.4f, 0);
        float k = (float)(1 - std::exp(-x * 22) * std::cos(x * 30));
        V bk0 = PC + mul(rotY(YAW_F), v3(0, 3.42f, 3.95f));
        headA = mix(bk0, home, std::min(1.f, k));
        headA.y -= (float)(5.0 * ss(SNAP + 0.25, SNAP + 0.45, t));
        dirA = norm(mix(norm(bk0 - holeTop), v3(0, 1, 0), (float)ss(SNAP, SNAP + 0.2, t)));
        (void)from;
    } else if (t >= WA_UP0) {
        double u = ease(WA_UP0, WA_UP1, t);
        headA = holeTop + v3((float)(0.6 * ss(WA_UP1, WA_UP1 + 0.1, t) * std::sin(2 * PI * 3.2 * t)), (float)(-1.2 + 4.0 * u), 0);
        dirA = norm(v3((float)(0.35 * std::sin(2 * PI * 3.2 * t - 0.7)), 1, -0.4f));
    }
    makeWorm(F.w[0], holeTop, headA, dirA);

    // ---- worm B: sneaks up behind, pulls the tail ----
    V holeBTop = HOLE_B + v3(0, 0.2f, 0);
    Chick cRest = c; cRest.P = PC2; cRest.yaw = YAW_F; cRest.lean = 0; cRest.flip = 0; cRest.s = 1;
    V tailW = chickToWorld(cRest, TUFT_REST);
    V pullTo = tailW + v3(0, 3.0f, 0) - FDIR * 0.7f;
    V headB = HOLE_B - v3(0, 4, 0), dirB{0, 1, 0};
    if (t >= WB_UP0 && t < WB_DOWN1) {
        double u = ease(WB_UP0, WB_UP1, t);
        headB = holeBTop + v3(0, (float)(-1.2 + 7.6 * u), 0);
        double r = ease(WB_UP1, WB_GRAB, t);
        headB = mix(headB, tailW + v3(0, 0.35f, 0), (float)r);
        V arcTop = holeBTop + v3(0, 7.5f, 0);
        dirB = norm(mix(v3(0, 1, 0), norm(tailW - arcTop) + v3(0, 0.3f, 0), (float)r));
        if (t >= WB_GRAB) { headB = mix(tailW, pullTo, (float)ease(WB_GRAB, WB_PULL1, t)); }
        if (t >= WB_LET) {
            double d = ease(WB_LET, WB_DOWN1, t);
            headB = mix(pullTo, holeBTop - v3(0, 4.5f, 0), (float)d);
            dirB = norm(mix(dirB, v3(0, -1, 0), (float)d));
        }
    }
    makeWorm(F.w[1], holeBTop, headB, dirB);
    // tail follows the worm's bite, springs back on release
    if (t >= WB_GRAB && t < WB_LET) { c.tuft = worldToChick(c, headB + dirB * 0.25f); c.lookY += 0.7f * (float)ss(WB_GRAB + 0.2, WB_GRAB + 0.45, t); }
    else if (t >= WB_LET) {
        double x = t - WB_LET;
        V stretched = worldToChick(cRest, pullTo);
        c.tuft = TUFT_REST + (stretched - TUFT_REST) * (float)(std::exp(-x * 9) * std::cos(x * 34));
    }
    F.c = c;
    F.flick = 1 + 0.03f * (float)(rnd(F.step, 77) - 0.5);
    float pan = (float)ease(0, 2.2, t);
    F.cam = CAM + v3(-2.0f * (1 - pan), 0, 0);
    F.tgt = v3(-2.0f * (1 - pan), 4.6f, 5);
    // push in on the chick after the splat; pull back at the end to reveal the worm in the foreground
    float push = (float)(ease(9.4, 11.0, t) * (1 - ease(13.75, 14.15, t)));
    F.cam = F.cam + v3(-2.6f, -1.3f, 7.5f) * push;
    F.tgt = F.tgt + v3(-2.6f, -0.3f, 0) * push;
    return F;
}

// ---------------- scene ----------------
static void chick(const Frame& F, V p, Hit& h) {
    const Chick& c = F.c;
    if (len(p - (c.P + v3(0, 4.5f, 0))) - 11.5f > h.d) return;
    V l = worldToChick(c, p);
    float k = std::min(c.s, 1 / std::sqrt(c.s)) * 0.85f;
    float lump = (vnoise(l * 1.3f + v3(0, 0, (float)(F.step % 3) * 0.02f)) - 0.5f) * 0.12f;
    float body = sdSlab(l - v3(0, 3.4f, 0), v3(3.0f, 3.2f, 2.9f), 2.35f) + lump;
    body = std::max(body, l.y - (3.4f + 3.0f));  // the pressed, flattened crown
    int bm = (l.z > 1.2f && l.y < 3.0f) ? M_BELLY : M_CHICK;
    U(h, body * k, bm, l);
    // tufts
    float tf = std::min(len(l - v3(0.42f, 6.6f, -0.1f)) - 0.36f, len(l - v3(-0.38f, 6.55f, 0.05f)) - 0.34f);
    float stretch = len(c.tuft - TUFT_BASE);
    float tr = clampf(0.5f * std::sqrt(1.0f / std::max(stretch, 1.0f)), 0.2f, 0.5f);  // thins as it stretches
    tf = std::min(tf, sdTaper(l, TUFT_BASE, c.tuft, tr + 0.08f, tr * 0.7f));
    tf = smin(tf, len(l - c.tuft) - tr * 0.95f, 0.2f);
    U(h, smin(tf, body, 0.25f) * k, M_CHICK, l);
    // tail
    U(h, smin(sdTaper(l, TAIL_BASE, TAIL_REST, 0.62f, 0.24f), body, 0.3f) * k * 0.9f, M_CHICK, l);
    // wings
    for (int s = -1; s <= 1; s += 2) {
        V q = l - v3(s * 2.85f, 3.35f, -0.2f);
        q = mul(rotZ(s * c.wing), q);
        U(h, sdEll(q - v3(s * 0.15f, -0.65f, 0), v3(0.5f, 1.35f, 1.25f)) * k, M_CHICK, l);
    }
    // eyes
    for (int s = -1; s <= 1; s += 2) {
        V ec{s * 1.05f, 4.35f, 2.35f};
        float eo = clampf(c.eyeOpen, 0.05f, 1.4f);
        U(h, sdEll(l - ec, v3(0.78f * std::min(1.2f, 0.85f + 0.15f * eo), 0.86f * eo + 0.04f, 0.6f)) * k, M_EYEW, l);
        if (eo > 0.25f) {
            V pc = ec + v3(c.lookX * 0.32f, c.lookY * 0.36f * std::min(1.f, eo), 0.42f);
            U(h, (len(pc - l) - 0.4f * std::min(1.f, eo + 0.2f)) * k, M_PUPIL, l);
        }
    }
    // beak, two halves
    {
        V q = l - v3(0, 3.55f, 2.7f);
        q = mul(rotX(c.beak * 0.6f), q);
        float up = sdEll(q - v3(0, 0, 0.6f), v3(0.72f, 0.33f, 0.88f));
        V r = l - v3(0, 3.28f, 2.65f);
        r = mul(rotX(-c.beak * 0.6f), r);
        float lo = sdEll(r - v3(0, 0, 0.48f), v3(0.58f, 0.26f, 0.72f));
        U(h, std::min(up, lo) * k, M_ORANGE, l);
    }
    // legs and three-toed feet
    for (int s = -1; s <= 1; s += 2) {
        float d = sdTaper(l, v3(s * 0.95f, 1.2f, 0.1f), v3(s * 1.0f, 0.35f, 0.4f), 0.26f, 0.22f);
        for (int tt = -1; tt <= 1; tt++) d = smin(d, sdTaper(l, v3(s * 1.0f, 0.24f, 0.35f), v3(s * 1.0f + tt * 0.55f, 0.2f, 1.55f - std::fabs((float)tt) * 0.2f), 0.24f, 0.17f), 0.15f);
        U(h, d * k, M_ORANGE, l);
    }
}

static void worm(const Worm& w, V p, Hit& h, int id) {
    if (!w.on || boxDist(p, w.mn, w.mx) > h.d) return;
    float best = 1e9f, arc = 0, bArc = 0;
    for (int i = 0; i < WN; i++) {
        float hh;
        float seg = len(w.pt[i + 1] - w.pt[i]);
        float d = sdTaper(p, w.pt[i], w.pt[i + 1], w.r, w.r, &hh);
        if (d < best) { best = d; bArc = arc + hh * seg; }
        arc += seg;
    }
    float ring = 0.07f * w.r * std::sin(bArc * 7.0f / std::max(0.4f, w.r / 0.78f));
    float d = best - ring;
    d = smin(d, len(p - w.head) - w.r * 1.12f, 0.3f);
    V uv{bArc, (float)id * 10, 0};
    U(h, d * 0.9f, M_WORM, uv + v3(0, p.y * 0.2f, 0));
    for (int s = -1; s <= 1; s += 2) {
        V ec = w.head + w.up * (w.r * 0.62f) + w.side * (s * w.r * 0.48f) + w.fwd * (w.r * 0.55f);
        U(h, len(p - ec) - w.r * 0.42f, M_EYEW, p);
        U(h, len(p - (ec + w.fwd * (w.r * 0.28f))) - w.r * 0.22f, M_PUPIL, p);
    }
}

static const V FLOWERS[4] = {{8.5f, 0, 13}, {-9, 0, 15}, {2.5f, 0, 19}, {7.8f, 0, -4}};
static const V PEBBLES[4] = {{-2, 0, 12}, {9.5f, 0, 6.5f}, {-9.5f, 0, 2.5f}, {5.5f, 0, -1.5f}};

static void set(const Frame& F, V p, Hit& h) {
    // ground: one big pressed slab of green clay with two holes
    if (p.y < 2.5f) {
        float g = p.y - 0.25f * (fbm(p * 0.18f) - 0.5f) - 0.08f * vnoise(p * 1.1f);
        for (V H : {HOLE_A, HOLE_B}) {
            V q = p - H;
            float pit = std::sqrt(q.x * q.x + q.z * q.z) - 1.15f;
            g = std::max(g, -std::max(pit, -(p.y + 3.5f)) * 0.9f);
            g = smin(g, sdTorus(q - v3(0, 0.15f, 0), 1.5f, 0.42f), 0.35f);
        }
        U(h, g * 0.85f, M_GROUND, p);
    } else U(h, p.y - 2.2f, M_GROUND, p);
    // painted card backdrop, clay clouds and sun pressed onto it
    U(h, 27 - p.z, M_SKY, p);
    if (boxDist(p, v3(-15, 11, 24.6f), v3(12, 27, 28)) < h.d) {  // conservative bound
        const V cl[3] = {{-8, 15.5f, 26.2f}, {3.5f, 18.5f, 26.2f}, {-3, 22, 26.2f}};
        const V cr[3] = {{4.2f, 1.6f, 0.9f}, {3.4f, 1.3f, 0.9f}, {3.0f, 1.1f, 0.9f}};
        for (int i = 0; i < 3; i++) {
            V q = p - cl[i];
            float d = sdSlab(q, cr[i], 2.4f);
            d = smin(d, sdSlab(q - v3(cr[i].x * 0.35f, cr[i].y * 0.55f, 0), cr[i] * 0.6f, 2.4f), 0.4f);
            d = smin(d, sdSlab(q - v3(-cr[i].x * 0.4f, cr[i].y * 0.35f, 0), cr[i] * 0.5f, 2.4f), 0.4f);
            U(h, d, M_CLOUD, q);
        }
        V s = p - v3(6.0f, 22.5f, 26.3f);
        U(h, sdSlab(s, v3(2.6f, 2.6f, 0.8f), 2.2f), M_SUN, s);
    }
    // flowers and pebbles
    if (p.y - 7.2f < h.d) {
        for (int i = 0; i < 4; i++) {
            V b = FLOWERS[i];
            float ht = 3.6f + 1.2f * (float)tl::rnd(i, 3);
            if (len(p - (b + v3(0, ht * 0.6f, 0))) - ht > h.d) continue;
            float sw = 0.15f * (float)std::sin(F.step * 0.35 + i);
            V top = b + v3(sw, ht, 0);
            U(h, sdTaper(p, b, top, 0.24f, 0.18f), M_STEM, p);
            U(h, sdEll(p - (b + v3(0.6f, 0.6f, 0)), v3(0.8f, 0.22f, 0.45f)), M_STEM, p);
            U(h, len(p - top - v3(0, 0, -0.35f)) - 0.48f, M_ORANGE, p);
            for (int k = 0; k < 6; k++) {
                float a = k * 1.047f;
                V pc = top + v3(std::cos(a) * 0.95f, std::sin(a) * 0.95f, 0);
                U(h, sdEll(p - pc, v3(0.62f, 0.62f, 0.22f)), M_PETAL, v3((float)i, 0, 0));
            }
        }
        for (int i = 0; i < 4; i++) {
            V q = p - PEBBLES[i];
            U(h, sdSlab(q - v3(0, 0.35f, 0), v3(0.9f, 0.55f, 0.75f), 2.2f), M_PEBBLE, q);
        }
    }
}

static Hit map(const Frame& F, V p) {
    Hit h{1e9f, 0, {0, 0, 0}};
    set(F, p, h);
    chick(F, p, h);
    worm(F.w[0], p, h, 0);
    worm(F.w[1], p, h, 1);
    return h;
}

// ---------------- lighting ----------------
static const V KEY = norm(v3(-0.55f, 0.8f, -0.45f));
static const V KEYC = v3(1.0f, 0.88f, 0.72f) * 2.3f;
static const V FILL = norm(v3(0.75f, 0.35f, -0.55f));
static const V FILLC = v3(0.5f, 0.62f, 0.85f) * 0.5f;
static const V RIM = norm(v3(0.3f, 0.5f, 0.85f));
static const V RIMC = v3(1.0f, 0.85f, 0.7f) * 0.7f;

static V calcNormal(const Frame& F, V p, float e) {
    const V k0{1, -1, -1}, k1{-1, -1, 1}, k2{-1, 1, -1}, k3{1, 1, 1};
    return norm(k0 * map(F, p + k0 * e).d + k1 * map(F, p + k1 * e).d + k2 * map(F, p + k2 * e).d + k3 * map(F, p + k3 * e).d);
}
static float shadow(const Frame& F, V ro, V rd) {
    float res = 1, t = 0.08f;
    for (int i = 0; i < 48 && t < 60; i++) {
        float d = map(F, ro + rd * t).d;
        res = std::min(res, 7 * d / t);
        if (res < 0.002f) return 0;
        t += clampf(d, 0.06f, 3.0f);
    }
    return clampf(res, 0, 1);
}
static float ao(const Frame& F, V p, V n) {
    float occ = 0, sc = 1;
    for (int i = 1; i <= 5; i++) {
        float hh = 0.1f + 0.45f * i;
        occ += (hh - map(F, p + n * hh).d) * sc; sc *= 0.7f;
    }
    return clampf(1 - 0.3f * occ, 0, 1);
}

// thumbprint ridges and drag marks carried in material coordinates (after style #370)
static void thumb(V uv, float scale, float boil, V& n, V& col, float amt) {
    V a = uv * scale + v3(boil, boil * 0.7f, 0);
    float pore = vnoise(a * 34), crumb = vnoise(a * 11), whorl = vnoise(a * 1.17f);
    float xx = fract((a.x + a.z * .42f) * .57f + whorl * .066f) - .5f;
    float yy = fract((a.y - a.x * .27f) * .63f + vnoise(a) * .073f) - .5f;
    float r = std::sqrt(xx * xx + .63f * yy * yy + .0007f);
    float ridges = sstep(.48f, .27f, r) * sstep(-.6f, .26f, whorl) * std::sin(r * 161.f + 1.48f * crumb + xx * 3);
    float drag = sstep(.52f, .8f, crumb - .21f * pore);
    float d = vnoise(a * 21 + v3(0, 0, 9));
    n = norm(n + (v3(xx, yy, .12f) * (ridges * .5f) + v3(d - .5f, crumb - .5f, pore - .5f) * .18f) * amt);
    col = col * (1 + .041f * whorl + .046f * crumb + .048f * pore - .123f * drag + .025f * ridges);
}

static V shade(const Frame& F, V p, V rd, V n, const Hit& hit) {
    V v = -rd;
    float boil = (float)(tl::rnd(F.step, 5) - 0.5) * 0.04f;  // hand-touched between exposures
    V albedo{0.5f, 0.5f, 0.5f};
    float spec = 0.21f, gloss = 0.44f, scatter = 0.16f, wrap = 0.3f;
    switch (hit.m) {
        case M_GROUND: {
            float rr = std::min(len(v3(p.x - HOLE_A.x, 0, p.z - HOLE_A.z)), len(v3(p.x - HOLE_B.x, 0, p.z - HOLE_B.z)));
            albedo = mix(v3(0.30f, 0.56f, 0.20f), v3(0.42f, 0.64f, 0.24f), fbm(p * 0.25f));
            float pit = sstep(0.35f, -0.4f, p.y) * sstep(1.6f, 1.1f, rr);
            albedo = mix(albedo, v3(0.30f, 0.18f, 0.09f), sstep(1.85f, 1.35f, rr) * 0.75f);
            albedo = mix(albedo, v3(0.07f, 0.04f, 0.02f), pit);
            thumb(hit.uv, 0.35f, boil, n, albedo, 0.8f);
            spec = 0.12f; gloss = 0.3f; break;
        }
        case M_SKY: {
            float g = sstep(0, 30, p.y);
            albedo = mix(v3(0.75f, 0.86f, 0.93f), v3(0.42f, 0.66f, 0.88f), g);
            float brush = vnoise(v3(p.x * 0.35f, p.y * 2.2f, 0)) * 0.6f + vnoise(v3(p.x * 1.4f, p.y * 6, 1)) * 0.4f;
            albedo = albedo * (0.92f + 0.14f * brush);
            spec = 0.02f; gloss = 0.1f; scatter = 0; wrap = 0.6f; break;
        }
        case M_CLOUD: albedo = v3(0.96f, 0.95f, 0.92f); thumb(hit.uv, 0.4f, boil, n, albedo, 0.25f); break;
        case M_SUN: albedo = v3(1.0f, 0.78f, 0.2f); thumb(hit.uv, 0.4f, boil, n, albedo, 0.3f); break;
        case M_CHICK: albedo = v3(0.98f, 0.74f, 0.12f); thumb(hit.uv, 0.42f, boil, n, albedo, 1); break;
        case M_BELLY: albedo = v3(1.0f, 0.84f, 0.40f); thumb(hit.uv, 0.42f, boil, n, albedo, 1); break;
        case M_ORANGE: albedo = v3(0.96f, 0.40f, 0.07f); thumb(hit.uv, 0.6f, boil, n, albedo, 0.8f); break;
        case M_EYEW: albedo = v3(0.97f, 0.96f, 0.92f); thumb(hit.uv, 0.8f, boil, n, albedo, 0.3f); spec = 0.25f; gloss = 0.6f; break;
        case M_PUPIL: albedo = v3(0.02f, 0.02f, 0.025f); spec = 0.5f; gloss = 0.9f; scatter = 0; break;
        case M_WORM: albedo = v3(0.93f, 0.46f, 0.54f); thumb(hit.uv * v3(1.6f, 1, 1), 0.5f, boil, n, albedo, 0.8f); break;
        case M_STEM: albedo = v3(0.16f, 0.42f, 0.14f); thumb(p, 0.6f, boil, n, albedo, 0.7f); break;
        case M_PETAL: {
            const V pc[4] = {{0.92f, 0.22f, 0.28f}, {0.62f, 0.38f, 0.86f}, {0.98f, 0.98f, 0.95f}, {0.98f, 0.55f, 0.75f}};
            albedo = pc[(int)hit.uv.x & 3]; thumb(p, 0.7f, boil, n, albedo, 0.7f); break;
        }
        case M_PEBBLE: albedo = v3(0.62f, 0.58f, 0.54f); thumb(hit.uv, 0.6f, boil, n, albedo, 0.9f); break;
    }
    float sh = shadow(F, p + n * 0.05f, KEY);
    float oc = ao(F, p, n);
    float ndv = std::max(0.f, dot(n, v));
    float wk = std::max(0.f, (dot(n, KEY) + wrap) / (1 + wrap));
    V hemi = mix(v3(0.24f, 0.30f, 0.16f), v3(0.55f, 0.62f, 0.72f), 0.5f + 0.5f * n.y) * 0.5f;
    V key = KEYC * F.flick;
    V col = albedo * (key * (wk * sh) + FILLC * std::max(0.f, dot(n, FILL)) + RIMC * std::max(0.f, dot(n, RIM)) * 0.5f + hemi * oc);
    // light through the clay's skin
    float back = std::pow(std::max(0.f, dot(-v, KEY) * -1 + 0.2f), 2) * (1 - ndv);
    col = col + albedo * albedo * (scatter * (0.5f + back) * oc);
    // waxy broad highlight
    V hv = norm(KEY + v);
    float pw = 4 + 60 * gloss * gloss;
    float sp = std::pow(std::max(0.f, dot(n, hv)), pw) * (pw + 2) / 30.f;
    float fr = spec + (1 - spec) * std::pow(1 - ndv, 5) * 0.4f;
    col = col + key * (sp * fr * sh);
    return col;
}

static V render(const Frame& F, V ro, V rd) {
    float t = 1;
    Hit h{0, 0, {0, 0, 0}};
    bool hit = false;
    for (int i = 0; i < 220 && t < 200; i++) {
        h = map(F, ro + rd * t);
        if (h.d < 0.001f * t) { hit = true; break; }
        t += h.d * 0.8f;
    }
    if (!hit) return v3(0.6f, 0.75f, 0.9f);
    V p = ro + rd * t;
    V n = calcNormal(F, p, 0.0007f * t + 0.001f);
    return shade(F, p, rd, n, h);
}

static inline float aces(float x) { x *= 0.65f; return clampf((x * (2.51f * x + 0.03f)) / (x * (2.43f * x + 0.59f) + 0.14f), 0, 1); }

int main(int argc, char** argv) {
    if (argc < 5) { std::fprintf(stderr, "usage: render W H FIRST COUNT\n"); return 2; }
    int W = std::stoi(argv[1]), H = std::stoi(argv[2]), first = std::stoi(argv[3]), count = std::stoi(argv[4]);
    const int S = 4;  // 2x2 samples; stop-motion has no motion blur
    const float jx[S] = {-0.25f, 0.25f, -0.25f, 0.25f}, jy[S] = {-0.25f, -0.25f, 0.25f, 0.25f};
    int nth = std::max(1u, std::thread::hardware_concurrency());
    std::vector<uint8_t> out((size_t)W * H * 3), held;
    int heldStep = -1;
    for (int f = first; f < first + count; f++) {
        Frame F = build(f);
        if (F.step == heldStep) { std::fwrite(held.data(), 1, held.size(), stdout); std::fflush(stdout); continue; }  // second exposure
        std::atomic<int> row{0};
        auto work = [&]() {
            V fw = norm(F.tgt - F.cam), rt = norm(cross(v3(0, 1, 0), fw)), up = cross(fw, rt);
            for (int y; (y = row++) < H;) {
                for (int x = 0; x < W; x++) {
                    V acc{0, 0, 0};
                    for (int s = 0; s < S; s++) {
                        float th = 0.48f;
                        float sx = (2 * (x + 0.5f + jx[s]) / W - 1) * th * W / H;
                        float sy = (1 - 2 * (y + 0.5f + jy[s]) / H) * th;
                        acc = acc + render(F, F.cam, norm(fw + rt * sx + up * sy));
                    }
                    acc = acc * (1.f / S);
                    float u = (x + 0.5f) / W - 0.5f, v = (y + 0.5f) / H - 0.5f;
                    acc = acc * (1 - 0.5f * (u * u * 1.6f + v * v));
                    float gr = ((float)tl::rnd((uint32_t)(x + y * 4099), (uint32_t)F.step) - 0.5f) * 0.016f;
                    float rgb[3] = {acc.x, acc.y, acc.z};
                    for (int c = 0; c < 3; c++) {
                        float lin = aces(rgb[c]);
                        float srgb = lin <= 0.0031308f ? lin * 12.92f : 1.055f * std::pow(lin, 1 / 2.4f) - 0.055f;
                        out[((size_t)y * W + x) * 3 + c] = (uint8_t)(clampf(srgb + gr, 0, 1) * 255 + 0.5f);
                    }
                }
            }
        };
        std::vector<std::thread> th;
        for (int i = 0; i < nth; i++) th.emplace_back(work);
        for (auto& t : th) t.join();
        std::fwrite(out.data(), 1, out.size(), stdout);
        std::fflush(stdout);
        held = out; heldStep = F.step;
        std::fprintf(stderr, "frame %d\n", f);
    }
    return 0;
}
