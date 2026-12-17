// Spider Chef: a fuzzy eight-legged cook makes rice. Ray-marched SDF scene.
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

struct M { V r0, r1, r2; };  // rows
static inline V mul(const M& m, V v) { return {dot(m.r0, v), dot(m.r1, v), dot(m.r2, v)}; }
static inline V mulT(const M& m, V v) { return m.r0 * v.x + m.r1 * v.y + m.r2 * v.z; }
static inline M mm(const M& a, const M& b) {
    V c0{b.r0.x, b.r1.x, b.r2.x}, c1{b.r0.y, b.r1.y, b.r2.y}, c2{b.r0.z, b.r1.z, b.r2.z};
    return {{dot(a.r0, c0), dot(a.r0, c1), dot(a.r0, c2)}, {dot(a.r1, c0), dot(a.r1, c1), dot(a.r1, c2)}, {dot(a.r2, c0), dot(a.r2, c1), dot(a.r2, c2)}};
}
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
static inline float sdTaper(V p, V a, V b, float ra, float rb, float* hh = nullptr) {
    V pa = p - a, ba = b - a;
    float h = clampf(dot(pa, ba) / dot(ba, ba), 0, 1);
    if (hh) *hh = h;
    return len(pa - ba * h) - mixf(ra, rb, h);
}
static inline float sdCyl(V p, float r, float h) {
    float dx = std::sqrt(p.x * p.x + p.z * p.z) - r, dy = std::fabs(p.y) - h;
    return std::min(std::max(dx, dy), 0.f) + std::sqrt(std::max(dx, 0.f) * std::max(dx, 0.f) + std::max(dy, 0.f) * std::max(dy, 0.f));
}
static inline float sdTorus(V p, float R, float r) { float q = std::sqrt(p.x * p.x + p.z * p.z) - R; return std::sqrt(q * q + p.y * p.y) - r; }
static inline float sdBox(V p, V b) { V q = vabs(p) - b; return len(vmax(q, 0)) + std::min(std::max(q.x, std::max(q.y, q.z)), 0.f); }
static inline float smin(float a, float b, float k) { float h = clampf(.5f + .5f * (b - a) / k, 0, 1); return mixf(b, a, h) - k * h * (1 - h); }
static inline float boxDist(V p, V mn, V mx) {
    V c = (mn + mx) * .5f, e = (mx - mn) * .5f;
    V q = vabs(p - c) - e;
    return len(vmax(q, 0));
}

// ---------------- materials ----------------
enum { M_COUNTER = 1, M_WALL, M_STEEL, M_BODY, M_LEG, M_EYE, M_HAT, M_WATER, M_RICE, M_GRAIN, M_CUP, M_SPOON, M_KNOB, M_IRON, M_ABDOMEN, M_SHELF, M_JAR0, M_JAR1, M_JAR2, M_FANG, M_RAWRICE, M_POT };

// ---------------- frame state ----------------
struct Leg { V hip, knee, tip; V mn, mx; };
struct GrainS { V a, b; };
struct Ripple { float x, z, age; };
struct Puff { V c; float r, k; };
struct Frame {
    double t;
    V C; M B, Bt; float eyeScale, hatTilt;
    Leg leg[8]; V smn, smx;
    V cupC; float cupTh, cupFill; M cupR;
    V spB, spE, spU, spW, spV;
    V lidC; M lidR;
    bool cooked; float stirW, stirAmt, simmer;
    std::vector<GrainS> grains; V gmn, gmx;
    std::vector<Ripple> ripples;
    std::vector<Puff> puffs;
    V cam, tgt;
};

static const float LEG_ANG[4] = {32, 68, 108, 145};
static const float LEG_REACH[4] = {12.5f, 14.5f, 14.5f, 13.f};
static const float L1 = 11.5f, L2 = 12.5f;
static const float BS = 1.35f;  // head/body scale vs legs
static inline int LI(int i, int s) { return (s > 0 ? 4 : 0) + i; }

static V restFoot(int i, int s) {
    float a = deg(i == 0 ? 52.f : LEG_ANG[i]);  // front feet plant beside the pot, not in it
    float reach = i == 0 ? 14.5f : LEG_REACH[i];
    return {s * std::sin(a) * reach, 0.45f, 15.5f - std::cos(a) * reach};
}
static V hipLocal(int i, int s) {
    float a = deg(LEG_ANG[i]);
    return {s * std::sin(a) * 3.1f * BS, -0.3f * BS, -std::cos(a) * 3.5f * BS};
}
static void solveLeg(Leg& L, V hip, V tip, V outward) {
    V d = tip - hip;
    float dl = len(d);
    float maxl = L1 + L2 - 0.05f;
    if (dl > maxl) { tip = hip + d * (maxl / dl); d = tip - hip; dl = maxl; }
    V u = d * (1 / dl);
    V pole = norm(v3(0, 1, 0) + outward * 0.6f);
    V p = norm(pole - u * dot(pole, u));
    float a = (L1 * L1 - L2 * L2 + dl * dl) / (2 * dl);
    float h = std::sqrt(std::max(0.f, L1 * L1 - a * a));
    L.hip = hip; L.tip = tip; L.knee = hip + u * a + p * h;
    V mn{std::min({hip.x, L.knee.x, tip.x}), std::min({hip.y, L.knee.y, tip.y}), std::min({hip.z, L.knee.z, tip.z})};
    V mx{std::max({hip.x, L.knee.x, tip.x}), std::max({hip.y, L.knee.y, tip.y}), std::max({hip.z, L.knee.z, tip.z})};
    L.mn = mn - v3(1.3f, 1.3f, 1.3f); L.mx = mx + v3(1.3f, 1.3f, 1.3f);
}
static inline V lerpV(V a, V b, double t) { return a + (b - a) * (float)t; }

static const std::vector<tl::Grain>& GRAINS() { static auto g = tl::grains(); return g; }
static const std::vector<tl::Rattle>& RATTLES() { static auto r = tl::rattles(); return r; }

// Lid knob grip in lid-local space
static const V KNOB_GRIP{0, 2.05f, 0};

static Frame build(double t) {
    using namespace tl;
    Frame F; F.t = t;
    // ---- body ----
    V C{0, 15.0f, 15.5f};
    float pitch = 0;
    C.y += 0.15f * (float)std::sin(2 * PI * 0.8 * t);
    double pour = ss(0.2, 0.8, t) * (1 - ss(2.7, 3.2, t));
    double stir = ss(3.2, 3.7, t) * (1 - ss(6.4, 7.0, t));
    pitch += (float)(8 * pour + 10 * stir);
    C.z -= (float)(1.0 * pour + 1.2 * stir);
    C.x += (float)(0.5 * stir * std::sin(stirAngle(t)));
    // startle when the lid first jumps
    double x = t - STARTLE, st = 0;
    if (x > 0) st = x < 0.12 ? ss(0, 0.12, x) : std::exp(-(x - 0.12) * 2.2);
    C.z += (float)(1.8 * st); C.y += (float)(1.1 * st); pitch -= (float)(12 * st);
    // tremble while it rattles, then decides
    double tense = ss(9.4, 9.7, t) * (1 - ss(10.2, 10.4, t));
    C.x += (float)(0.12 * tense * std::sin(t * 70));
    double look = ss(LOOK0, LOOK1, t) * (1 - ss(12.75, 13.05, t));
    pitch += (float)(16 * look); C.z -= (float)(1.4 * look); C.y -= (float)(0.6 * look);
    double joy = ss(12.9, 13.1, t);
    pitch -= (float)(6 * joy);
    float hop = 0;
    for (int k = 0; k < 3; k++) {
        double u = (t - HOP_T[k]) / HOP_D;
        if (u > 0 && u < 1) hop += (float)(HOP_A[k] * 4 * u * (1 - u));
    }
    C.y += hop;
    F.C = C;
    F.B = rotX(-deg(pitch));
    F.Bt = {{F.B.r0.x, F.B.r1.x, F.B.r2.x}, {F.B.r0.y, F.B.r1.y, F.B.r2.y}, {F.B.r0.z, F.B.r1.z, F.B.r2.z}};
    F.eyeScale = 1 + 0.22f * (float)st;
    // hat lags behind body motion
    float wob = 0;
    for (int k = 0; k < 3; k++) { double u = t - (HOP_T[k] + HOP_D); if (u > 0) wob += (float)(0.18 * std::exp(-u * 5) * std::sin(u * 22)); }
    if (x > 0) wob += (float)(0.2 * std::exp(-x * 4) * std::sin(x * 25));
    F.hatTilt = wob;

    // ---- cup ----
    double th = CUP_TILT * ease(TILT0, TILT1, t) * (1 - ease(UNTILT0, UNTILT1, t));
    V cupPour{(float)CUP_X, (float)CUP_Y, (float)CUP_Z};
    V cupStart{7.4f, 16.8f, 0.4f};
    V cupDown{11.5f, 1.6f, -7.5f};
    V cc = lerpV(cupStart, cupPour, ease(0, 0.4, t));
    if (t > CUPDOWN0) {
        double u = ease(CUPDOWN0, CUPDOWN1, t);
        cc = lerpV(cupPour, cupDown, u) + v3(0, (float)(3 * std::sin(PI * u)), 0);
    }
    F.cupC = cc; F.cupTh = (float)(th * PI / 180);
    F.cupR = rotZ(F.cupTh);
    F.cupFill = (float)mixf(1.0f, -1.35f, (float)ss(POUR0, POUR1, t));
    V cupGrip = F.cupC + mul(F.cupR, v3(2.45f, 0.5f, 0));

    // ---- spoon ----
    V Ea{-11.5f, 15.5f, 5.5f};
    V da = norm(v3(-0.25f, 0.95f, -0.15f));
    double wave = ss(12.95, 13.2, t);
    Ea = Ea + v3((float)(1.2 * wave * std::sin(2 * PI * 2.2 * t)), hop * 0.7f, 0);
    da = norm(da + v3((float)(0.35 * wave * std::sin(2 * PI * 2.2 * t - 0.6)), 0, 0));
    V Ba = Ea + da * 12;
    double w = stirAngle(t);
    V Bs{3.6f * (float)std::cos(w), 5.4f, 3.6f * (float)std::sin(w)};
    V Es = Bs + norm(v3(-0.42f, 0.85f, 0.32f)) * 12;
    double sin_ = ease(SP_IN0, SP_IN1, t), sout = ease(STIR1, SP_OUT1, t);
    double inPot = sin_ * (1 - sout);
    // arc the bowl up over the rim on the way in and out
    V B = lerpV(Ba, Bs, inPot) + v3(0, (float)(6 * std::sin(PI * inPot) * (inPot < 1 ? 1 : 0)), 0);
    V E = lerpV(Ea, Es, inPot);
    F.spB = B; F.spE = E;
    F.spU = norm(B - E);
    F.spW = norm(cross(F.spU, v3(0, 0, 1)));
    F.spV = cross(F.spW, F.spU);
    F.stirW = (float)w;
    F.stirAmt = (float)(ss(STIR0, STIR0 + 0.4, t) * (1 - ss(STIR1, STIR1 + 0.8, t)));

    // ---- lid ----
    M Raside = mm(rotY(deg(-25)), rotZ(deg(70)));
    V Laside{15.0f, 15.5f + 0.25f * (float)std::sin(t * 2.1), 7.0f};
    V Lpot{0, 12.35f, 0};
    M Rreveal = mm(rotY(deg(-30)), rotZ(deg(62)));
    V Lreveal{12.5f, 21.f, 3.5f};
    V Lc; M Lr;
    float ang0 = 70, yaw0 = -25;
    if (t < LID_ON0) { Lc = Laside; Lr = Raside; }
    else if (t < LID_ON1) {
        double u = ease(LID_ON0, LID_ON1, t);
        Lc = lerpV(Laside, Lpot, u) + v3(0, (float)(4 * std::sin(PI * u)), 0);
        Lr = mm(rotY(deg(yaw0 * (float)(1 - u))), rotZ(deg(ang0 * (float)(1 - u))));
    } else if (t < LIFT0) {
        Lc = Lpot; float roll = 0, yo = 0;
        for (auto& r : RATTLES()) {
            double u = (t - r.t) / r.d;
            if (u > 0 && u < 1) { yo += (float)(r.a * 4 * u * (1 - u)); roll += (float)(r.roll * std::sin(PI * u)); }
        }
        // a small settle bounce when first placed
        double s0 = t - LID_ON1;
        if (s0 > 0 && s0 < 0.12) yo += (float)(0.25 * std::sin(PI * s0 / 0.12));
        Lc.y += yo; Lr = rotZ(roll);
    } else {
        double u = ease(LIFT0, LIFT1, t);
        Lc = lerpV(Lpot, Lreveal, u) + v3(0, (float)(3 * std::sin(PI * u)), 0);
        Lr = mm(rotY(deg(-30 * (float)u)), rotZ(deg(62 * (float)u)));
        if (t > JOY0 - 0.1) {
            Lc.y += hop * 1.2f;
            Lr = mm(Lr, rotX((float)(0.15 * wave * std::sin(2 * PI * 2.2 * t + 1.0))));
        }
    }
    F.lidC = Lc; F.lidR = Lr;
    V knob = Lc + mul(Lr, KNOB_GRIP);
    F.cooked = t > LID_ON1 + 0.4;

    // ---- legs ----
    for (int s = -1; s <= 1; s += 2)
        for (int i = 0; i < 4; i++) {
            V hip = C + mul(F.B, hipLocal(i, s));
            V tip = restFoot(i, s);
            if (i == 0 && s > 0) {  // R0: cup, then rest
                if (t < CUPDOWN1) tip = cupGrip;
                else { double u = ease(CUPDOWN1, R0REST1, t); tip = lerpV(cupGrip, restFoot(0, 1), u) + v3(0, (float)(3 * std::sin(PI * u)), 0); }
            } else if (i == 0 && s < 0) {  // L0: spoon
                tip = E;
            } else if (i == 1 && s > 0) {  // R1: lid
                if (t < LID_ON1 + 0.15) tip = knob;
                else if (t < R1GRAB0) {
                    double u = ease(R1REST0, R1REST1, t);
                    V k0 = Lpot + KNOB_GRIP;
                    tip = lerpV(k0, restFoot(1, 1), u) + v3(0, (float)(3 * std::sin(PI * u)), 0);
                } else {
                    double u = ease(R1GRAB0, R1GRAB1, t);
                    tip = lerpV(restFoot(1, 1), knob, u) + v3(0, (float)(3 * std::sin(PI * u)), 0);
                }
            } else if (i == 1 && s < 0) {  // L1: impatient taps
                double u = (t - TAP0) / TAP_P;
                if (t > TAP0 && t < TAP1) tip.y += (float)(1.3 * std::pow(std::sin(PI * (u - std::floor(u))), 2));
            }
            V outward = norm(v3(hip.x - C.x, 0, hip.z - C.z));
            solveLeg(F.leg[LI(i, s)], hip, tip, outward);
        }
    V mn = C - v3(7, 6, 6), mx = C + v3(7, 9, 15);
    for (auto& L : F.leg) {
        mn = {std::min(mn.x, L.mn.x), std::min(mn.y, L.mn.y), std::min(mn.z, L.mn.z)};
        mx = {std::max(mx.x, L.mx.x), std::max(mx.y, L.mx.y), std::max(mx.z, L.mx.z)};
    }
    F.smn = mn; F.smx = mx;

    // ---- grains in flight + ripples ----
    F.gmn = v3(1e9f, 1e9f, 1e9f); F.gmx = v3(-1e9f, -1e9f, -1e9f);
    for (auto& g : GRAINS()) {
        if (t >= g.t0 && t < g.thit) {
            double d = t - g.t0;
            V p{(float)(g.px + g.vx * d), (float)(g.py + g.vy * d - 0.5 * G * d * d), (float)(g.pz + g.vz * d)};
            V vel = norm(v3((float)g.vx, (float)(g.vy - G * d), (float)g.vz));
            GrainS q{p - vel * 0.24f, p + vel * 0.24f};
            F.grains.push_back(q);
            F.gmn = {std::min(F.gmn.x, p.x), std::min(F.gmn.y, p.y), std::min(F.gmn.z, p.z)};
            F.gmx = {std::max(F.gmx.x, p.x), std::max(F.gmx.y, p.y), std::max(F.gmx.z, p.z)};
        }
        double age = t - g.thit;
        if (age > 0 && age < 1.0) {
            double d = g.thit - g.t0;
            F.ripples.push_back({(float)(g.px + g.vx * d), (float)(g.pz + g.vz * d), (float)age});
        }
    }
    F.gmn = F.gmn - v3(.6f, .6f, .6f); F.gmx = F.gmx + v3(.6f, .6f, .6f);
    F.simmer = (float)ss(4.5, 7.5, t);

    // ---- steam ----
    // simmer wisps before the lid
    for (int k = 0; k < 60; k++) {
        double s0 = 4.3 + k * 0.12, age = t - s0, life = 2.2;
        if (age < 0 || age > life || s0 > LID_ON1 - 0.1) continue;
        double a = rnd(k, 31) * 2 * PI, r = 5.5 * std::sqrt(rnd(k, 32));
        double cutoff = (t > LID_ON1 - 0.2) ? 1 - ss(LID_ON1 - 0.2, LID_ON1 + 0.4, t) : 1;
        float rr = (float)(1.5 + 3.0 * age / life);
        V c{(float)(r * std::cos(a) + 1.5 * age), (float)(WATER_Y + 2 + 5.5 * age), (float)(r * std::sin(a))};
        F.puffs.push_back({c, rr, (float)(0.05 * ss(4.3, 6.0, s0) * std::sin(PI * age / life) * cutoff)});
    }
    // leaks under the rattling lid
    int k = 0;
    for (auto& r : RATTLES()) {
        double age = t - r.t, life = 1.3;
        k++;
        if (age < 0 || age > life || r.t > LIFT0) continue;
        double a = (0.15 + 0.7 * rnd(k, 41)) * PI + PI;  // toward the camera side
        V dir{(float)std::cos(a), 0, (float)std::sin(a)};
        V c = v3(0, 12.4f, 0) + dir * (float)(9.3 + 4 * age) + v3(0, (float)(5 * age), 0);
        F.puffs.push_back({c, (float)(0.8 + 3.2 * age / life), (float)(0.22 * (0.5 + r.a) * std::pow(1 - age / life, 1.5))});
    }
    // the reveal plume, then lingering steam from the rice
    for (int j = 0; j < 46; j++) {
        double s0 = j < 16 ? LIFT0 + 0.08 + j * 0.045 : LIFT0 + 0.8 + (j - 16) * 0.12;
        double life = j < 16 ? 2.4 : 2.4;
        double age = t - s0;
        if (age < 0 || age > life) continue;
        double a = rnd(j, 51) * 2 * PI, r = 5.0 * std::sqrt(rnd(j, 52));
        double big = j < 16 ? 1 : 0.2;
        V c{(float)(r * std::cos(a) + 3.0 * age), (float)(10.5 + (j < 16 ? 13 : 7) * age), (float)(r * std::sin(a) - 1.5 * age)};
        F.puffs.push_back({c, (float)((j < 16 ? 3 : 2) + (j < 16 ? 7 : 4) * age / life), (float)(0.085 * big * std::pow(1 - age / life, 1.6) * ss(0, 0.15, age))});
    }

    // ---- camera ----
    double cu = ease(0, 15, t);
    F.cam = lerpV(v3(0, 30, -55), v3(0, 28.5f, -47), cu);
    F.tgt = lerpV(v3(0, 14.5f, 8), v3(0, 13.5f, 6), cu);
    double rv = ss(11.3, 12.6, t);
    F.cam = F.cam + v3(0, -1.0f, 2.5f) * (float)rv;
    F.tgt = F.tgt + v3(0, -1.2f, 0) * (float)rv;
    return F;
}

// ---------------- scene SDF ----------------
struct Hit { float d; int m; };
static inline void U(Hit& h, float d, int m) { if (d < h.d) { h.d = d; h.m = m; } }

static float riceH(float x, float z, float* tint) {
    float r2 = x * x + z * z;
    float base = 8.4f + 1.4f * std::max(0.f, 1 - r2 / 72.25f);
    float best = 0, bt = 0;
    for (int layer = 0; layer < 2; layer++) {
        const float cs = 0.72f;
        float ox = layer * 0.36f, oz = layer * 0.36f;
        int ix = (int)std::floor((x + ox) / cs), iz = (int)std::floor((z + oz) / cs);
        for (int dx = -1; dx <= 1; dx++)
            for (int dz = -1; dz <= 1; dz++) {
                int cx = ix + dx, cz = iz + dz;
                uint32_t sd = (uint32_t)(cx * 7919 + cz * 104729 + layer * 31337);
                float jx = (cx + 0.2f + 0.6f * (float)tl::rnd(sd, 1)) * cs - ox, jz = (cz + 0.2f + 0.6f * (float)tl::rnd(sd, 2)) * cs - oz;
                float a = (float)tl::rnd(sd, 3) * 3.14159f;
                float ca = std::cos(a), sa = std::sin(a);
                float u = (x - jx) * ca + (z - jz) * sa, v = -(x - jx) * sa + (z - jz) * ca;
                float e = (u / 0.40f) * (u / 0.40f) + (v / 0.17f) * (v / 0.17f);
                if (e < 1) {
                    float hgt = 0.22f * std::sqrt(1 - e) * (0.75f + 0.5f * (float)tl::rnd(sd, 4)) + layer * 0.03f;
                    if (hgt > best) { best = hgt; bt = (float)tl::rnd(sd, 5); }
                }
            }
    }
    if (tint) *tint = bt;
    return base + best;
}

static float waterH(const Frame& F, float x, float z) {
    float h = (float)tl::WATER_Y;
    float r = std::sqrt(x * x + z * z), a = std::atan2(z, x);
    h += 0.10f * F.stirAmt * std::sin(r * 1.6f - a * 2 + F.stirW * 2) * sstep(0, 3, r);
    h -= 0.25f * F.stirAmt * std::max(0.f, 1 - r / 6);  // whirlpool dip
    for (auto& q : F.ripples) {
        float dx = x - q.x, dz = z - q.z, d = std::sqrt(dx * dx + dz * dz);
        float f = d - 7 * q.age;
        h += 0.09f * std::exp(-q.age * 3.5f) * std::exp(-f * f * 1.5f) * std::cos(6 * f);
    }
    h += 0.07f * F.simmer * (vnoise(v3(x * 0.9f, (float)F.t * 2.5f, z * 0.9f)) - 0.5f);
    return h;
}

static void spider(const Frame& F, V p, Hit& h) {
    if (boxDist(p, F.smn, F.smx) > h.d) return;
    V q = mul(F.Bt, p - F.C);  // body local
    // body and abdomen
    if (len(q - v3(0, 1, 4)) - 19 < h.d) {
        V qb = q * (1 / BS);
        float fz = (vnoise(p * 5.0f) - 0.5f) * 0.09f;
        float body = sdEll(qb, v3(3.6f, 2.9f, 4.0f)) * BS + fz;
        float abd = sdEll(qb - v3(0, 1.7f, 7.2f), v3(5.2f, 4.6f, 6.0f)) * BS + fz;
        float b2 = smin(body, abd, 0.8f);
        U(h, b2, abd < body ? M_ABDOMEN : M_BODY);
        float es = F.eyeScale;
        for (int s = -1; s <= 1; s += 2) {
            U(h, (len(qb - v3(s * 1.25f, 1.0f, -3.3f)) - 1.1f * es) * BS, M_EYE);
            U(h, (len(qb - v3(s * 2.35f, 1.5f, -2.7f)) - 0.5f * es) * BS, M_EYE);
            U(h, (len(qb - v3(s * 0.62f, 2.2f, -2.85f)) - 0.36f) * BS, M_EYE);
            U(h, sdEll(qb - v3(s * 0.75f, -1.35f, -3.45f), v3(0.65f, 0.95f, 0.65f)) * BS, M_FANG);
        }
        // chef hat (wobbles about its base)
        V hq = q - v3(0, 3.55f, 1.3f);
        hq = mul(rotZ(-F.hatTilt), hq);
        hq = mul(rotX(-0.22f), hq);
        if (len(hq - v3(0, 3, 0)) - 5 < h.d) {
            float band = sdCyl(hq - v3(0, 0.75f, 0), 1.95f, 0.75f) - 0.08f;
            float puff = len(hq - v3(0, 3.3f, 0)) - 2.15f;
            puff = smin(puff, len(hq - v3(1.25f, 2.85f, 0.1f)) - 1.55f, 0.5f);
            puff = smin(puff, len(hq - v3(-1.25f, 2.85f, 0)) - 1.55f, 0.5f);
            puff = smin(puff, len(hq - v3(0, 2.85f, 1.2f)) - 1.55f, 0.5f);
            puff = smin(puff, len(hq - v3(0.1f, 2.85f, -1.2f)) - 1.55f, 0.5f);
            puff = std::max(puff, -(hq.y - 1.4f));
            U(h, smin(band, puff, 0.3f), M_HAT);
        }
    }
    for (int l = 0; l < 8; l++) {
        const Leg& L = F.leg[l];
        if (boxDist(p, L.mn, L.mx) > h.d) continue;
        float d = sdTaper(p, L.hip, L.knee, 1.15f, 0.85f);
        d = smin(d, sdTaper(p, L.knee, L.tip, 0.85f, 0.42f), 0.3f);
        d = std::min(d, len(p - L.knee) - 0.98f);
        if (d < 0.6f) d += (vnoise(p * 6.0f) - 0.5f) * 0.14f;
        U(h, d, M_LEG);
    }
}

static void pot(const Frame& F, V p, Hit& h) {
    float rr = std::sqrt(p.x * p.x + p.z * p.z);
    if (std::max(rr - 12.3f, p.y - 12.6f) > h.d) return;
    // body
    float outer = sdCyl(p - v3(0, 1.2f + 5.25f, 0), 8.75f, 5.25f) - 0.25f;
    float inner = sdCyl(p - v3(0, 1.2f + 0.65f + 6, 0), 8.45f, 6.f);
    float d = std::max(outer, -inner);
    d = std::min(d, sdTorus(p - v3(0, 11.7f, 0), 8.7f, 0.32f));
    for (int s = -1; s <= 1; s += 2) {
        d = std::min(d, sdTaper(p, v3(s * 8.9f, 10.0f, 0), v3(s * 11.6f, 10.3f, 0), 0.55f, 0.5f));
    }
    U(h, d, M_POT);
    // contents
    if (rr < 8.5f) {
        if (!F.cooked) {
            float wh = waterH(F, p.x, p.z);
            U(h, std::max((p.y - wh) * 0.8f, rr - 8.45f), M_WATER);
        } else {
            if (p.y < 11.0f) {
                float rh = riceH(p.x, p.z, nullptr);
                U(h, std::max((p.y - rh) * 0.5f, rr - 8.45f), M_RICE);
            } else U(h, p.y - 10.2f, M_RICE);  // conservative bound above the rice
        }
    }
}

static void stove(V p, Hit& h) {
    float rr = std::sqrt(p.x * p.x + p.z * p.z);
    if (std::max(rr - 11.2f, p.y - 1.6f) > h.d) return;
    float d = sdTorus(p - v3(0, 0.55f, 0), 5.8f, 0.42f);
    for (int k = 0; k < 4; k++) {
        float a = k * 1.5708f + 0.785f, c = std::cos(a), s = std::sin(a);
        V q{c * p.x + s * p.z, p.y, -s * p.x + c * p.z};
        d = std::min(d, sdBox(q - v3(7.2f, 0.75f, 0), v3(3.6f, 0.4f, 0.3f)));
    }
    d = std::min(d, sdTorus(p - v3(0, 0.25f, 0), 10.5f, 0.3f));
    U(h, d, M_IRON);
}

static void cup(const Frame& F, V p, Hit& h) {
    if (len(p - F.cupC) - 3.5f > h.d) return;
    V q = mulT(F.cupR, p - F.cupC);  // inverse rotation
    float outer = sdCyl(q, 2.2f, 1.6f) - 0.05f;
    float inner = sdCyl(q - v3(0, 0.35f, 0), 1.95f, 1.6f);
    float d = std::max(outer, -inner);
    d = std::min(d, sdTorus(q - v3(0, 1.6f, 0), 2.07f, 0.13f));
    U(h, d, M_CUP);
    if (F.cupFill > -1.3f) {
        float top = F.cupFill, bot = -1.25f;
        float rice = sdCyl(q - v3(0, (top + bot) / 2, 0), 1.94f, (top - bot) / 2);
        U(h, rice, M_RAWRICE);
    }
}

static void spoon(const Frame& F, V p, Hit& h) {
    V mn{std::min(F.spB.x, F.spE.x) - 2, std::min(F.spB.y, F.spE.y) - 2, std::min(F.spB.z, F.spE.z) - 2};
    V mx{std::max(F.spB.x, F.spE.x) + 2, std::max(F.spB.y, F.spE.y) + 2, std::max(F.spB.z, F.spE.z) + 2};
    if (boxDist(p, mn, mx) > h.d) return;
    float d = sdTaper(p, F.spE, F.spB - F.spU * 1.2f, 0.42f, 0.3f);
    V q = p - (F.spB + F.spU * 0.2f);
    V l{dot(q, F.spW), dot(q, F.spV), dot(q, F.spU)};
    d = smin(d, sdEll(l, v3(1.05f, 0.42f, 1.5f)), 0.2f);
    U(h, d, M_SPOON);
}

static void lid(const Frame& F, V p, Hit& h) {
    if (len(p - F.lidC) - 10.5f > h.d) return;
    V q = mulT(F.lidR, p - F.lidC);
    float r2 = q.x * q.x + q.z * q.z;
    V qd = q - v3(0, 0.85f * std::max(0.f, 1 - r2 / 88.4f), 0);
    float d = sdCyl(qd, 9.2f, 0.12f) - 0.06f;
    d = smin(d, sdTorus(q, 9.25f, 0.28f), 0.2f);
    U(h, d, M_STEEL);
    float k = sdCyl(q - v3(0, 1.5f, 0), 0.95f, 0.38f) - 0.22f;
    k = smin(k, sdCyl(q - v3(0, 1.0f, 0), 0.45f, 0.3f), 0.2f);
    U(h, k, M_KNOB);
}

static void room(V p, Hit& h) {
    U(h, p.y, M_COUNTER);
    U(h, 45 - p.z, M_WALL);
    if (boxDist(p, v3(-25, 28.5f, 39), v3(25, 38, 46)) < h.d) {
        U(h, sdBox(p - v3(0, 30, 42.5f), v3(24, 0.55f, 2.6f)) - 0.05f, M_SHELF);
        U(h, sdCyl(p - v3(-10, 32.2f, 42.2f), 2.3f, 1.7f) - 0.2f, M_JAR0);
        U(h, sdCyl(p - v3(-4.2f, 31.9f, 42.2f), 1.9f, 1.4f) - 0.25f, M_JAR1);
        U(h, sdCyl(p - v3(9, 32.6f, 42), 2.6f, 2.1f) - 0.2f, M_JAR2);
        U(h, sdCyl(p - v3(-10, 34.2f, 42.2f), 2.0f, 0.35f) - 0.1f, M_SPOON);
        U(h, sdCyl(p - v3(9, 35.0f, 42), 2.2f, 0.35f) - 0.1f, M_SPOON);
    }
}

static Hit map(const Frame& F, V p) {
    Hit h{1e9f, 0};
    room(p, h);
    stove(p, h);
    pot(F, p, h);
    cup(F, p, h);
    spoon(F, p, h);
    lid(F, p, h);
    spider(F, p, h);
    if (!F.grains.empty() && boxDist(p, F.gmn, F.gmx) < h.d)
        for (auto& g : F.grains) U(h, sdTaper(p, g.a, g.b, 0.15f, 0.15f), M_GRAIN);
    return h;
}

// ---------------- lighting ----------------
static const V KEY = norm(v3(-0.55f, 0.78f, -0.40f));
static const V KEYC = v3(1.0f, 0.84f, 0.66f) * 2.5f;
static const V FILL = norm(v3(0.7f, 0.35f, -0.6f));
static const V FILLC = v3(0.42f, 0.55f, 0.78f) * 0.45f;
static const V RIM = norm(v3(0.25f, 0.55f, 0.85f));
static const V RIMC = v3(1.0f, 0.78f, 0.55f) * 0.9f;

static V env(V d) {
    V lo{0.28f, 0.17f, 0.09f}, mid{0.72f, 0.66f, 0.56f}, hi{0.32f, 0.30f, 0.30f};
    V c = mix(lo, mid, sstep(-0.25f, 0.1f, d.y));
    c = mix(c, hi, sstep(0.35f, 0.9f, d.y));
    float win = sstep(-0.3f, -0.6f, d.x) * sstep(0.0f, 0.15f, d.y) * sstep(0.75f, 0.55f, d.y) * sstep(0.5f, 0.1f, d.z);
    c = c + v3(2.6f, 2.35f, 2.0f) * win;
    return c;
}

static V calcNormal(const Frame& F, V p, float e) {
    const V k0{1, -1, -1}, k1{-1, -1, 1}, k2{-1, 1, -1}, k3{1, 1, 1};
    return norm(k0 * map(F, p + k0 * e).d + k1 * map(F, p + k1 * e).d + k2 * map(F, p + k2 * e).d + k3 * map(F, p + k3 * e).d);
}
static float shadow(const Frame& F, V ro, V rd) {
    float res = 1, t = 0.08f;
    for (int i = 0; i < 48 && t < 70; i++) {
        float d = map(F, ro + rd * t).d;
        res = std::min(res, 10 * d / t);
        if (res < 0.002f) return 0;
        t += clampf(d, 0.06f, 3.0f);
    }
    return clampf(res, 0, 1);
}
static float ao(const Frame& F, V p, V n) {
    float occ = 0, sc = 1;
    for (int i = 1; i <= 5; i++) {
        float hh = 0.12f + 0.5f * i;
        float d = map(F, p + n * hh).d;
        occ += (hh - d) * sc; sc *= 0.7f;
    }
    return clampf(1 - 0.32f * occ, 0, 1);
}

static V woodCol(V p) {
    float strip = std::floor(p.x / 4.2f);
    float var = (float)tl::rnd((uint32_t)(int)(strip + 500), 7);
    float g = vnoise(v3(p.x * 2.5f, 0, p.z * 0.18f)) * 0.6f + fbm(v3(p.x * 0.6f, 0, p.z * 0.05f + strip * 3)) * 0.8f;
    float lines = 0.5f + 0.5f * std::sin((p.x + g * 2.2f) * 7.5f);
    V base = mix(v3(0.42f, 0.25f, 0.13f), v3(0.55f, 0.36f, 0.2f), var);
    base = base * (0.82f + 0.25f * lines);
    float seam = sstep(0.06f, 0.0f, std::fabs(p.x / 4.2f - std::round(p.x / 4.2f)));
    return base * (1 - 0.45f * seam);
}
static V tileCol(V p) {
    float tw = 6.f, th = 3.f;
    float row = std::floor(p.y / th);
    float off = std::fmod(row, 2.f) * 0.5f * tw;
    float fx = std::fmod(p.x + off + 1000 * tw, tw), fy = std::fmod(p.y + 1000 * th, th);
    float gx = std::min(fx, tw - fx), gy = std::min(fy, th - fy);
    float grout = sstep(0.18f, 0.08f, std::min(gx, gy));
    V tile = v3(0.80f, 0.78f, 0.70f) * (0.94f + 0.08f * (float)tl::rnd((uint32_t)(int)(row * 97 + std::floor((p.x + off) / tw) + 5000), 9));
    return mix(tile, v3(0.42f, 0.38f, 0.33f), grout);
}

static V shade(const Frame& F, V p, V rd, V n, int m, float tHit) {
    V v = -rd;
    float ndv = std::max(0.f, dot(n, v));
    float sh = shadow(F, p + n * 0.04f, KEY);
    float oc = ao(F, p, n);
    float dk = std::max(0.f, dot(n, KEY)), df = std::max(0.f, dot(n, FILL)), dr = std::max(0.f, dot(n, RIM));
    V hemi = mix(v3(0.22f, 0.14f, 0.08f), v3(0.42f, 0.42f, 0.46f), 0.5f + 0.5f * n.y) * 0.55f;
    V albedo{0.5f, 0.5f, 0.5f};
    float spec = 0.04f, rough = 0.5f, metal = 0, sheen = 0, wrap = 0;
    V emit{0, 0, 0};
    switch (m) {
        case M_COUNTER: albedo = woodCol(p); spec = 0.05f; rough = 0.45f; break;
        case M_WALL: albedo = tileCol(p); spec = 0.06f; rough = 0.25f; break;
        case M_STEEL: albedo = v3(0.72f, 0.72f, 0.74f); metal = 1; rough = 0.18f; break;
        case M_POT: {
            float rr = std::sqrt(p.x * p.x + p.z * p.z);
            bool in = rr < 8.55f && p.y > 1.7f && p.y < 11.6f;
            albedo = in ? v3(0.88f, 0.85f, 0.78f) : v3(0.66f, 0.07f, 0.05f);
            if (!in && p.y > 11.35f) albedo = v3(0.12f, 0.12f, 0.13f);  // dark enamel rim
            if (std::fabs(p.x) > 8.9f && p.y > 9.3f) albedo = v3(0.12f, 0.12f, 0.13f);
            spec = 0.06f; rough = 0.12f; break;
        }
        case M_IRON: albedo = v3(0.05f, 0.05f, 0.055f); spec = 0.05f; rough = 0.5f; break;
        case M_BODY: case M_ABDOMEN: case M_LEG: case M_FANG: {
            V q = mul(F.Bt, p - F.C);
            float fur = fbm(p * 3.2f);
            albedo = v3(0.10f, 0.075f, 0.065f) * (0.75f + 0.6f * fur);
            if (m == M_ABDOMEN) {
                // orange chevrons down the back of the abdomen
                float z = q.z - 7.2f, xx = std::fabs(q.x);
                float chev = std::sin((z + xx * 0.9f) * 1.25f);
                float band = sstep(0.55f, 0.85f, chev) * sstep(3.6f, 1.0f, xx) * sstep(-0.5f, 1.5f, q.y);
                albedo = mix(albedo, v3(0.85f, 0.38f, 0.08f) * (0.8f + 0.4f * fur), band);
            }
            if (m == M_LEG) {
                // orange bands at the joints
                float best = 1e9f, hh = 0; int seg = 0;
                for (int l = 0; l < 8; l++) {
                    float h1, h2;
                    float d1 = sdTaper(p, F.leg[l].hip, F.leg[l].knee, 1.15f, 0.85f, &h1);
                    float d2 = sdTaper(p, F.leg[l].knee, F.leg[l].tip, 0.85f, 0.42f, &h2);
                    if (d1 < best) { best = d1; hh = h1; seg = 0; }
                    if (d2 < best) { best = d2; hh = h2; seg = 1; }
                }
                float bandPos = seg == 0 ? hh : 1 - hh;
                float L = seg == 0 ? L1 : L2;
                float band = sstep(1.6f, 1.0f, bandPos * L) * sstep(0.3f, 0.6f, bandPos * L);
                band = std::max(band, seg == 1 ? sstep(2.2f, 1.6f, hh * L2) * sstep(0.9f, 1.3f, hh * L2) : 0.f);
                albedo = mix(albedo, v3(0.80f, 0.36f, 0.08f) * (0.8f + 0.4f * fur), band);
            }
            if (m == M_FANG) albedo = v3(0.45f, 0.18f, 0.05f);
            spec = 0.03f; rough = 0.6f; sheen = 1; wrap = 0.35f;
            break;
        }
        case M_EYE: albedo = v3(0.01f, 0.01f, 0.012f); spec = 0.06f; rough = 0.04f; break;
        case M_HAT: albedo = v3(0.93f, 0.92f, 0.89f) * (0.9f + 0.15f * fbm(p * 1.5f)); spec = 0.02f; rough = 0.8f; wrap = 0.4f; break;
        case M_WATER: albedo = mix(v3(0.30f, 0.30f, 0.28f), v3(0.62f, 0.60f, 0.55f), F.simmer); spec = 0.02f; rough = 0.05f; break;
        case M_RICE: { float tint; riceH(p.x, p.z, &tint); albedo = v3(0.95f, 0.93f, 0.88f) * (0.92f + 0.1f * tint); spec = 0.04f; rough = 0.35f; wrap = 0.5f; break; }
        case M_GRAIN: case M_RAWRICE: albedo = v3(0.92f, 0.89f, 0.80f); spec = 0.04f; rough = 0.3f; wrap = 0.4f; break;
        case M_CUP: albedo = v3(0.10f, 0.42f, 0.52f); spec = 0.05f; rough = 0.15f; break;
        case M_SPOON: albedo = v3(0.66f, 0.45f, 0.25f) * (0.85f + 0.3f * vnoise(p * v3(3, 3, 0.4f))); spec = 0.04f; rough = 0.5f; break;
        case M_KNOB: albedo = v3(0.02f, 0.02f, 0.02f); spec = 0.05f; rough = 0.25f; break;
        case M_SHELF: albedo = woodCol(v3(p.x, 0, p.y * 4)) * 0.9f; break;
        case M_JAR0: albedo = v3(0.62f, 0.28f, 0.16f); spec = 0.05f; rough = 0.3f; break;
        case M_JAR1: albedo = v3(0.42f, 0.52f, 0.38f); spec = 0.05f; rough = 0.3f; break;
        case M_JAR2: albedo = v3(0.78f, 0.58f, 0.18f); spec = 0.05f; rough = 0.3f; break;
    }
    float wk = (dot(n, KEY) + wrap) / (1 + wrap);
    V col = albedo * (KEYC * (std::max(0.f, wk) * sh) + FILLC * df + RIMC * dr * 0.6f + hemi * oc);
    // stove glow: blue flame light spilling from under the pot
    {
        float rr = std::sqrt(p.x * p.x + p.z * p.z);
        float g = std::exp(-std::max(0.f, p.y - 0.2f) * 0.9f) * std::exp(-std::fabs(rr - 6.5f) * 0.35f);
        float fl = 0.85f + 0.15f * vnoise(v3((float)F.t * 9, 0, 0));
        V fc = v3(0.25f, 0.45f, 1.3f) * fl;
        col = col + albedo * fc * (g * 1.4f) * (n.y < -0.3f ? 2.5f : 0.6f);
        if (m == M_IRON) col = col + fc * (0.25f * sstep(1.0f, 0.3f, p.y) * sstep(7.5f, 5.8f, rr) * sstep(4.5f, 5.8f, rr));
    }
    // specular
    V r = reflect(rd, n);
    float fres = std::pow(1 - ndv, 5);
    if (metal > 0) {
        V e = env(r);
        V f0 = albedo;
        V F0 = f0 + (v3(1, 1, 1) - f0) * fres;
        float blur = 0.75f + 0.25f * fbm(p * 0.8f);  // brushed
        col = F0 * e * blur * (0.35f + 0.65f * std::max(sh, 0.3f)) * oc;
        float hk = std::max(0.f, dot(norm(KEY + v), n));
        col = col + KEYC * (std::pow(hk, 90.f) * 2.5f * sh);
        col = col + albedo * hemi * 0.15f;
    } else {
        float hk = std::max(0.f, dot(norm(KEY + v), n));
        float pw = 2 / (rough * rough * rough + 0.002f);
        float sp = std::pow(hk, std::min(pw, 4000.f)) * (pw + 8) / 25.f;
        float fr = spec + (1 - spec) * fres;
        col = col + KEYC * (sp * fr * sh * 0.6f);
        float envAmt = fr * (1 - rough) * (1 - rough);
        col = col + env(r) * (envAmt * oc * (m == M_WATER ? 0.9f : 0.6f));
    }
    if (sheen > 0) {
        float rim = std::pow(1 - ndv, 2.5f);
        col = col + v3(0.85f, 0.62f, 0.45f) * (rim * 0.55f * (0.4f + 0.6f * std::max(sh * dk, dr)));
    }
    return col + emit;
}

// steam: analytic density integral through soft spheres
static V steam(const Frame& F, V ro, V rd, float tHit, V col) {
    float tau = 0;
    for (auto& s : F.puffs) {
        if (s.k <= 0) continue;
        V oc = s.c - ro;
        float tc = dot(oc, rd);
        if (tc < 0 || tc - s.r > tHit) continue;
        float b2 = dot(oc, oc) - tc * tc, r2 = s.r * s.r;
        if (b2 >= r2) continue;
        float hh = std::sqrt(r2 - b2);
        float n = vnoise(v3(s.c.x * 0.3f + tc * 0.05f, s.c.y * 0.3f, (float)F.t * 0.3f));
        float clip = clampf((tHit - (tc - hh)) / (2 * hh), 0, 1);
        tau += s.k * (4.f / 3.f) * hh * hh * hh / r2 * (0.6f + 0.8f * n) * clip;
    }
    float a = 1 - std::exp(-tau);
    return mix(col, v3(0.92f, 0.88f, 0.84f) * 1.05f, a);
}

static V render(const Frame& F, V ro, V rd) {
    float t = 1;
    Hit h{0, 0};
    bool hit = false;
    for (int i = 0; i < 220 && t < 300; i++) {
        h = map(F, ro + rd * t);
        if (h.d < 0.0012f * t) { hit = true; break; }
        t += h.d * 0.85f;
    }
    V col;
    if (!hit) col = env(rd) * 0.5f;
    else {
        V p = ro + rd * t;
        V n = calcNormal(F, p, 0.0008f * t + 0.001f);
        col = shade(F, p, rd, n, h.m, t);
        col = mix(col, v3(0.10f, 0.08f, 0.07f), 1 - std::exp(-std::max(0.f, t - 70) * 0.004f));
    }
    return steam(F, ro, rd, hit ? t : 1e9f, col);
}

static inline float aces(float x) { x *= 0.62f; return clampf((x * (2.51f * x + 0.03f)) / (x * (2.43f * x + 0.59f) + 0.14f), 0, 1); }

int main(int argc, char** argv) {
    if (argc < 5) { std::fprintf(stderr, "usage: render W H FIRST COUNT\n"); return 2; }
    int W = std::stoi(argv[1]), H = std::stoi(argv[2]), first = std::stoi(argv[3]), count = std::stoi(argv[4]);
    const int S = 4;  // 2x2 spatial samples, each at its own shutter time (180 degrees)
    const float jx[S] = {-0.25f, 0.25f, -0.25f, 0.25f}, jy[S] = {-0.25f, -0.25f, 0.25f, 0.25f};
    const float jt[S] = {-0.1875f, 0.0625f, 0.1875f, -0.0625f};
    int nth = std::max(1u, std::thread::hardware_concurrency());
    std::vector<uint8_t> out((size_t)W * H * 3);
    for (int f = first; f < first + count; f++) {
        std::vector<Frame> fr;
        for (int s = 0; s < S; s++) fr.push_back(build((f + 0.5 * jt[s] * 2) / tl::FPS));
        std::atomic<int> row{0};
        auto work = [&]() {
            for (int y; (y = row++) < H;) {
                for (int x = 0; x < W; x++) {
                    V acc{0, 0, 0};
                    for (int s = 0; s < S; s++) {
                        const Frame& F = fr[s];
                        V fw = norm(F.tgt - F.cam), rt = norm(cross(v3(0, 1, 0), fw)), up = cross(fw, rt);
                        float th = 0.45f;
                        float sx = (2 * (x + 0.5f + jx[s]) / W - 1) * th * W / H;
                        float sy = (1 - 2 * (y + 0.5f + jy[s]) / H) * th;
                        V rd = norm(fw + rt * sx + up * sy);
                        acc = acc + render(F, F.cam, rd);
                    }
                    acc = acc * (1.f / S);
                    float u = (x + 0.5f) / W - 0.5f, v = (y + 0.5f) / H - 0.5f;
                    float vig = 1 - 0.55f * (u * u * 1.6f + v * v);
                    acc = acc * vig;
                    float gr = ((float)tl::rnd((uint32_t)(x + y * 4099), (uint32_t)f) - 0.5f) * 0.018f;
                    float rgb[3] = {acc.x, acc.y, acc.z};
                    for (int c = 0; c < 3; c++) {
                        float lin = aces(rgb[c]);
                        float srgb = lin <= 0.0031308f ? lin * 12.92f : 1.055f * std::pow(lin, 1 / 2.4f) - 0.055f;
                        srgb = clampf(srgb + gr, 0, 1);
                        out[((size_t)y * W + x) * 3 + c] = (uint8_t)(srgb * 255 + 0.5f);
                    }
                }
            }
        };
        std::vector<std::thread> th;
        for (int i = 0; i < nth; i++) th.emplace_back(work);
        for (auto& t : th) t.join();
        std::fwrite(out.data(), 1, out.size(), stdout);
        std::fflush(stdout);
        std::fprintf(stderr, "frame %d\n", f);
    }
    return 0;
}
