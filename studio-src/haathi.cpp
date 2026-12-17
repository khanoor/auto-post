// "Motu Haathi ka Gubbara" - claymation style (ray-marched clay, on twos, boil jitter, lumpy normals).
#include "rm3d.hpp"
#include "timeline8.hpp"
using namespace tl;

struct Ele { V3 pos; float yaw, sqY, a0, curl, earF, lid, headDn, cheek, legKick; V3 eyeLook; };
struct Ball { V3 c; float r; bool on, flat, yellow; V3 knot; bool string; V3 s0, s1; };
struct Bird { V3 pos; float yaw, flap; bool on, carry; };
struct Blob { V3 c; float r; int m; };
struct St { double t; int pose; Ele E; Ball B; Bird D; std::vector<Blob> bits; Cam cam; float flick; V3 tip; };

enum { M_SKIN, M_EAR_IN, M_EYE, M_PUPIL, M_NAIL, M_RED, M_YEL, M_STR, M_BIRD, M_BEAK, M_GROUND, M_BACK, M_CLOUD, M_SUN, M_TRUNKW, M_LEAF, M_FLOWER, M_DUST, M_PINK };

static inline float S(double a, double b, double t) { return (float)ss(a, b, t); }
static inline float E(double a, double b, double t) { return (float)ease(a, b, t); }

static V3 eToWorld(const Ele& e, V3 q) { return e.pos + rotY3(V3{q.x, q.y * e.sqY, q.z}, e.yaw); }
static V3 eToLocal(const Ele& e, V3 p) { V3 q = rotY3(p - e.pos, -e.yaw); q.y /= e.sqY; return q; }

static void trunkPts(const Ele& e, V3* pts, int n) {
    pts[0] = {0, 0.47f, 0.31f};
    for (int i = 1; i < n; i++) { float a = e.a0 + (i - 1) * e.curl; pts[i] = pts[i - 1] + V3{0, -std::cos(a), std::sin(a)} * 0.062f; }
}

static Ele animE(double t) {
    Ele e{{-0.25f, 0, 0}, 0.55f, 1, 0.25f, 0.12f, 0, 0, 0, 0, 0, {0.3f, -0.2f, 0}};
    e.sqY = 1 + 0.02f * (float)std::sin(t * 5);
    // sniff the flat balloon on the ground
    if (t < PICK) { float k = S(SNIFF0, SNIFF0 + 0.4, t); e.a0 = mixf(0.25f, 0.75f, k) + 0.08f * k * (float)std::sin(t * 25); e.curl = mixf(0.12f, 0.02f, k); e.headDn = 0.12f * k; e.eyeLook = {0.2f, -0.6f, 0}; }
    // raise trunk, blow puffs
    if (t >= PICK) { float k = E(PICK, PICK + 0.4, t); e.a0 = mixf(0.75f, 1.45f, k); e.curl = mixf(0.02f, 0.03f, k); e.eyeLook = {0.6f, 0.f, 0}; }
    for (int i = 0; i < 4; i++) {
        double p = PUFF[i]; float big = i == 3 ? 1.6f : 1.f;
        if (t >= p - 0.35 && t < p) { float u = (float)((t - (p - 0.35)) / 0.35); e.sqY += 0.06f * big * u; e.cheek = 0.3f * u; }       // breathe in
        if (t >= p && t < p + 0.3) { float u = (float)((t - p) / 0.3); e.sqY += 0.06f * big * (1 - u) - 0.05f * big * std::sin(u * (float)PI); e.cheek = 1.f * big * (1 - u); }
    }
    if (t >= PUFF[3] && t < TIE) { e.lid = -0.4f; e.earF = 0.5f; }                        // eyes wide: whoa!
    // tie and lift off
    if (t >= TIE) { float k = E(TIE, LIFT0, t); e.a0 = mixf(1.45f, 2.7f, k); e.curl = mixf(0.03f, 0.25f, k); e.eyeLook = {0.1f, 0.8f, 0}; }
    if (t >= LIFT0) {
        float k = E(LIFT0, LIFT1, t);
        e.pos.y = 0.95f * k + 0.04f * (float)std::sin(t * 3) * k;
        e.pos.x = -0.25f + 0.15f * k;
        e.legKick = k; e.earF = 0.6f * k * (0.5f + 0.5f * (float)std::sin(t * 18)); e.lid = -0.3f;
    }
    if (t >= BIRD_IN0 && t < POP) e.eyeLook = {0.7f, 0.6f, 0};
    // pop: hang, look at camera, fall, land
    if (t >= POP) {
        e.a0 = 2.7f; e.curl = 0.25f; e.lid = -0.5f; e.eyeLook = {-0.3f, 0, 0};
        if (t >= POP + 0.25) e.yaw = mixf(0.55f, 0.15f, S(POP + 0.2, POP + 0.4, t));   // looks at us
        float y0 = 0.95f + 0.04f * (float)std::sin(POP * 3);
        e.pos.y = y0; e.pos.x = -0.1f; e.legKick = 1;
        if (t >= FALL0) { float u = (float)(t - FALL0); e.pos.y = std::max(0.f, y0 - 0.5f * 7.6f * u * u); }
        if (t >= LAND) { float u = (float)(t - LAND); e.sqY = 1 - 0.32f * std::exp(-u * 6) * std::cos(u * 20); e.legKick = 0; e.a0 = mixf(2.7f, 0.2f, S(LAND, LAND + 0.25, t)); e.curl = 0.1f; e.lid = 0.2f; }
    }
    // sad
    if (t >= SAD0 && t < BIRD_BACK1) { float k = S(SAD0, SAD0 + 0.4, t); e.earF = -0.5f * k; e.lid = 0.45f * k; e.headDn = 0.15f * k; e.eyeLook = {0, -0.6f, 0}; e.yaw = 0.15f; }
    if (t >= BIRD_BACK0 + 0.6 && t < BIRD_BACK1) { float k = S(BIRD_BACK0 + 0.6, BIRD_BACK0 + 1.0, t); e.lid = mixf(0.45f, -0.2f, k); e.headDn *= 1 - k; e.earF = mixf(-0.5f, 0.2f, k); e.eyeLook = {-0.5f, 0.4f, 0}; e.yaw = mixf(0.15f, 0.35f, k); }
    // gets the tiny balloon, one small puff
    if (t >= BIRD_BACK1) { float k = E(BIRD_BACK1, BIRD_BACK1 + 0.4, t); e.yaw = 0.35f; e.a0 = mixf(0.2f, 1.45f, k); e.curl = 0.03f; e.lid = -0.2f; e.eyeLook = {0.6f, 0, 0}; e.earF = 0.2f; }
    if (t >= TINYPUFF && t < TINYPUFF + 0.3) e.cheek = 0.6f * (1 - (float)((t - TINYPUFF) / 0.3));
    // happy dance
    if (t >= DANCE0) {
        float u = (float)(t - DANCE0), k = S(DANCE0, DANCE0 + 0.3, t);
        e.a0 = mixf(1.45f, 2.6f, k); e.curl = mixf(0.03f, 0.25f, k);
        e.pos.y = 0.12f * std::fabs(std::sin(u * 6.f)) * k;
        e.yaw = 0.35f + 0.35f * std::sin(u * 3.f) * k;
        e.earF = 0.2f + 0.6f * (0.5f + 0.5f * std::sin(u * 12)) * k;
        e.lid = mixf(-0.2f, 0.22f, k);   // happy squint
        e.eyeLook = {0.2f, 0.3f, 0};
        if (e.pos.y < 0.01f) e.sqY = 0.9f;
    }
    return e;
}

static St prep(int frame) {
    St s; s.t = frame / 24.0; double t = s.t; s.pose = frame / 2;
    s.E = animE(t);
    // stop-motion boil: tiny pose-to-pose wobble
    float j = 0.004f;
    s.E.pos = s.E.pos + V3{j * (float)(rnd(s.pose, 1) - 0.5), 0, j * (float)(rnd(s.pose, 2) - 0.5)};
    s.E.yaw += 0.01f * (float)(rnd(s.pose, 3) - 0.5);
    s.flick = 1 + 0.03f * (float)(rnd(s.pose, 4) - 0.5);
    V3 tp[7]; trunkPts(s.E, tp, 7);
    V3 tipL = tp[6], dirL = norm(tp[6] - tp[5]);
    s.tip = eToWorld(s.E, tipL);
    V3 tipDir = rotY3(dirL, s.E.yaw);
    // balloon
    Ball& B = s.B; B = {{0, 0, 0}, 0, true, false, false, {0, 0, 0}, false, {}, {}};
    auto growR = [&](double tt) {
        float r = 0.045f; const float sz[4] = {0.10f, 0.15f, 0.20f, 0.34f};
        for (int i = 0; i < 4; i++) if (tt >= PUFF[i]) r = mixf(i ? sz[i - 1] : 0.045f, sz[i], (float)spring(PUFF[i], 0.5, tt));
        return r;
    };
    if (t < PICK) { B.flat = true; B.c = {0.3f, 0.015f, 0.32f}; B.r = 0.07f; }
    else if (t < TIE) { B.r = growR(t); B.c = s.tip + tipDir * (B.r * 0.95f + 0.02f); B.knot = s.tip + tipDir * 0.012f; }
    else if (t < POP) {
        float k = E(TIE, LIFT0, t);
        V3 tied = s.tip + tipDir * (0.34f * 0.95f + 0.02f);
        V3 up = s.tip + V3{0.05f + 0.04f * (float)std::sin(t * 2.1), 0.62f, 0.02f};
        B.r = 0.34f; B.c = mix(tied, up, k); B.knot = B.c - V3{0, B.r * 1.02f, 0};
        B.string = k > 0.05f; B.s0 = s.tip; B.s1 = B.knot;
        if (t > PECK) B.r *= 1 + 0.06f * S(PECK, POP, t);   // stretch before the pop
    } else if (t < BIRD_BACK1) B.on = false;
    else {
        B.yellow = true;
        if (t < TINYPUFF) { B.r = 0.04f; B.c = s.tip + tipDir * 0.04f; }
        else {
            B.r = mixf(0.04f, 0.12f, (float)spring(TINYPUFF, 0.5, t));
            V3 atTip = s.tip + tipDir * (B.r + 0.02f);
            V3 up = s.tip + V3{0.03f * (float)std::sin(t * 4), 0.3f, 0};
            float k = E(DANCE0, DANCE0 + 0.5, t);
            B.c = mix(atTip, up, k); B.knot = B.c - V3{0, B.r, 0} * k - tipDir * (B.r * (1 - k));
            B.string = k > 0.05f; B.s0 = s.tip; B.s1 = B.knot;
        }
    }
    // bird
    Bird& D = s.D; D = {{3, 3, 0}, 0, 0, false, false};
    D.flap = (float)std::sin(t * 30);
    if (t >= BIRD_IN0 && t < POP + 0.8) {
        D.on = true;
        V3 hover = B.c + V3{B.r + 0.11f, 0.02f, 0.08f};
        V3 from{1.6f, 2.2f, 0.2f};
        if (t < BIRD_IN1) D.pos = mix(from, hover, E(BIRD_IN0, BIRD_IN1, t)) + V3{0, 0.03f * (float)std::sin(t * 9), 0};
        else D.pos = hover + V3{0, 0.02f * (float)std::sin(t * 9), 0};
        if (t >= BIRD_IN1 && t < POP) D.pos.y += 0.0f;
        if (t >= PECK - 0.3 && t < POP) { float u = S(PECK - 0.3, POP, t); D.pos.x -= 0.07f * u; }
        D.yaw = (float)PI;   // facing left
        if (t >= POP) { float u = (float)(t - POP); D.pos = V3{0.85f, 2.0f, 0.25f} + V3{0.9f * u, 0.4f * u, 0}; D.yaw = 0.2f; }  // startled, flies off
    }
    if (t >= BIRD_BACK0) {
        D.on = true; D.carry = t < BIRD_BACK1;
        V3 give = s.tip + V3{-0.02f, 0.03f, 0.12f} + V3{0.11f, 0.02f, 0};
        if (t < BIRD_BACK1) { D.pos = mix(V3{-1.4f, 1.6f, 0.3f}, give, E(BIRD_BACK0, BIRD_BACK1 - 0.3, t)); D.yaw = 0; }
        else if (t < DANCE0) { D.pos = give + V3{0.12f, 0.12f * S(BIRD_BACK1, BIRD_BACK1 + 0.5, t), 0}; D.yaw = (float)PI; }
        else { D.pos = B.c + V3{0, B.r + 0.06f, 0}; D.yaw = (float)PI * 0.5f + 0.4f * (float)std::sin(t * 3); D.flap *= 0.5f; }
        if (t >= BIRD_BACK0 && t < BIRD_BACK1) D.pos.y += 0.03f * (float)std::sin(t * 9);
    }
    if (D.carry) { B.on = true; B.flat = false; B.yellow = true; B.r = 0.04f; B.c = D.pos + V3{0.09f, -0.04f, 0}; }
    // pop shreds and landing dust
    if (t >= POP && t < POP + 1.2) {
        float u = (float)(t - POP);
        V3 c0 = s.tip + V3{0.05f, 0.62f, 0.02f};
        for (int i = 0; i < 14; i++) {
            float a = (float)(i * (2 * PI / 14) + rnd(i, 7) * 0.3), b = (float)(rnd(i, 8) - 0.5);
            V3 v{std::cos(a) * 1.4f, 0.5f + std::sin(a) * 1.2f, b * 0.8f};
            V3 c = c0 + v * u + V3{0, -2.5f * u * u, 0};
            s.bits.push_back({c, 0.05f * (1 - u / 1.4f), M_RED});
        }
        if (u < 0.25f) for (int i = 0; i < 10; i++) {   // white clay "pop" burst
            float a = (float)(i * (2 * PI / 10));
            float r = 0.2f + 1.6f * u;
            s.bits.push_back({c0 + V3{std::cos(a) * r, std::sin(a) * r, 0.05f}, 0.045f * (1 - u * 3.5f), M_CLOUD});
        }
    }
    if (t >= LAND && t < LAND + 1.0) {
        float u = (float)(t - LAND);
        for (int i = 0; i < 8; i++) {
            float a = (float)(i * 0.785 + 0.3);
            V3 c = s.E.pos + V3{std::cos(a) * (0.3f + 0.45f * u), 0.05f + 0.12f * u, std::sin(a) * (0.25f + 0.35f * u)};
            s.bits.push_back({c, (0.08f + 0.06f * u) * (1 - u), M_DUST});
        }
    }
    // camera follows the elephant up
    float lift = clampf(s.E.pos.y / 0.95f, 0, 1);
    if (t >= POP && t < FALL0) lift = 1;
    lift = lift * lift * (3 - 2 * lift);
    V3 ro{0.05f + 0.1f * lift, 0.72f + 1.0f * lift, 3.5f};
    V3 ta{0.02f + 0.1f * lift, 0.5f + 1.2f * lift, 0};
    s.cam = lookAt(ro, ta, 2.4f - 0.35f * lift);
    return s;
}

// ---- SDF ----
static void elephant(const St& s, V3 p, Hit& h) {
    const Ele& e = s.E;
    V3 l = eToLocal(e, p);
    Hit g{1e9f, -1};
    float body = sEll(l - V3{0, 0.33f, -0.06f}, {0.24f, 0.21f, 0.29f});
    V3 hl = l - V3{0, 0.45f, 0.15f}; hl = rotX3(hl, -e.headDn); hl = hl + V3{0, 0.45f, 0.15f};
    float headR = 0.17f;
    float head = sSphere(hl - V3{0, 0.5f, 0.22f}, headR);
    for (int sg : {-1, 1}) head = smin3(head, sSphere(hl - V3{sg * 0.085f, 0.45f, 0.3f}, 0.06f + 0.035f * e.cheek), 0.05f);
    float d = smin3(body, head, 0.08f);
    // trunk
    V3 tp[7]; trunkPts(e, tp, 7);
    for (int i = 0; i < 6; i++) {
        V3 a = tp[i], b = tp[i + 1];
        a = rotX3(a - V3{0, 0.45f, 0.15f}, e.headDn) + V3{0, 0.45f, 0.15f};
        if (i == 0) b = rotX3(b - V3{0, 0.45f, 0.15f}, e.headDn) + V3{0, 0.45f, 0.15f};
        d = smin3(d, sCapsule(l, a, b, 0.058f - i * 0.0045f, 0.058f - (i + 1) * 0.0045f), 0.03f);
    }
    // legs
    const V3 legs[4] = {{-0.13f, 0, 0.1f}, {0.13f, 0, 0.1f}, {-0.13f, 0, -0.2f}, {0.13f, 0, -0.2f}};
    for (int i = 0; i < 4; i++) {
        float kick = e.legKick * 0.06f * std::sin((float)s.t * 14 + i * 1.7f);
        V3 top = legs[i] + V3{0, 0.25f, 0}, bot = legs[i] + V3{0, 0.04f - 0.02f * e.legKick, kick};
        d = smin3(d, sCapsule(l, top, bot, 0.075f, 0.07f), 0.04f);
        U(g, sEll(l - (bot + V3{0, -0.005f, 0.06f}), {0.025f, 0.02f, 0.015f}) , M_NAIL);
        for (int sg : {-1, 1}) U(g, sEll(l - (bot + V3{sg * 0.03f, -0.005f, 0.055f}), {0.02f, 0.018f, 0.013f}), M_NAIL);
    }
    // tail
    d = smin3(d, sCapsule(l, {0, 0.38f, -0.33f}, {0, 0.2f + 0.03f * std::sin((float)s.t * 6), -0.42f}, 0.018f, 0.014f), 0.02f);
    U(g, d, M_SKIN);
    // ears: flat discs hinged at the front edge
    for (int sg : {-1, 1}) {
        V3 q = hl - V3{sg * 0.14f, 0.52f, 0.2f};
        q = rotY3(q, sg * (0.25f + e.earF));
        q = rotZ3(q, sg * -0.15f);
        V3 c{sg * 0.035f, -0.01f, -0.09f};
        float ear = sEll(q - c, {0.025f, 0.15f, 0.12f});
        V3 qi = q - c - V3{sg * 0.012f, 0, 0};
        U(g, ear, M_SKIN);
        U(g, std::max(sEll(qi, {0.02f, 0.11f, 0.085f}), -ear - 0.002f), M_EAR_IN);
    }
    // eyes
    for (int sg : {-1, 1}) {
        V3 ec{sg * 0.075f, 0.575f, 0.355f};
        float eye = sSphere(hl - ec, 0.038f);
        U(g, eye, M_EYE);
        V3 pc = ec + V3{e.eyeLook.x * 0.012f, e.eyeLook.y * 0.012f, 0.028f};
        U(g, sSphere(hl - pc, 0.021f), M_PUPIL);
        // eyelid: a skin cap that comes down over the eye
        float lidY = 0.04f - 0.075f * clampf(e.lid, -0.5f, 1.f);
        if (e.lid > -0.45f) U(g, std::max(sSphere(hl - ec, 0.043f), -(hl.y - ec.y - lidY)), M_SKIN);
        U(g, sEll(hl - (ec + V3{sg * 0.035f, -0.055f, -0.015f}), {0.03f, 0.018f, 0.01f}), M_PINK);
    }
    U(h, g.d, g.m);
}

static void bird(const Bird& b, V3 p, Hit& h, bool carry) {
    V3 q = rotY3(p - b.pos, -b.yaw);
    float body = sEll(q, {0.075f, 0.06f, 0.06f});
    float head = sSphere(q - V3{0.06f, 0.05f, 0}, 0.045f);
    U(h, smin3(body, head, 0.03f), M_BIRD);
    U(h, sEll(q - V3{0.11f, 0.045f, 0}, {0.03f, 0.012f, 0.014f}), M_BEAK);
    for (int sg : {-1, 1}) {
        U(h, sSphere(q - V3{0.085f, 0.07f, sg * 0.028f}, 0.012f), M_PUPIL);
        V3 w = q - V3{-0.005f, 0.03f, sg * 0.055f};
        w = rotX3(w, sg * (0.3f + 0.7f * b.flap));
        U(h, sEll(w - V3{0, 0, sg * 0.05f}, {0.045f, 0.01f, 0.06f}), M_BIRD);
    }
    U(h, sEll(rotZ3(q - V3{-0.085f, 0.01f, 0}, -0.4f), {0.04f, 0.012f, 0.03f}), M_BIRD);
    (void)carry;
}

static Hit map(const St& s, V3 p) {
    Hit h{1e9f, -1};
    // clay ground with gentle lumps
    U(h, p.y + 0.01f * noise3(p * 5.f) - 0.008f, M_GROUND);
    // painted backdrop, clay clouds and sun
    {
        float bd = p.z + 2.4f;
        if (p.y > -0.01f) { if (bd < h.d) { h.d = bd; h.m = M_BACK; } }
        const V3 cl[4] = {{-0.9f, 2.1f, -2.4f}, {-0.55f, 2.2f, -2.4f}, {0.75f, 1.6f, -2.4f}, {1.05f, 1.68f, -2.4f}};
        float c = 1e9f;
        for (int i = 0; i < 4; i++) c = smin3(c, sEll(p - cl[i], {0.28f, 0.17f, 0.08f}), 0.12f);
        U(h, c, M_CLOUD);
        U(h, sEll(p - V3{0.95f, 2.75f, -2.4f}, {0.26f, 0.26f, 0.05f}), M_SUN);
    }
    // trees and flowers on the set
    {
        const V3 tr[2] = {{-1.15f, 0, -1.1f}, {1.35f, 0, -1.5f}};
        for (int i = 0; i < 2; i++) {
            U(h, sCapsule(p, tr[i], tr[i] + V3{0, 0.65f, 0}, 0.07f, 0.05f), M_TRUNKW);
            float cr = sSphere(p - (tr[i] + V3{0, 0.85f, 0}), 0.32f);
            cr = smin3(cr, sSphere(p - (tr[i] + V3{0.2f, 0.72f, 0.05f}), 0.2f), 0.1f);
            cr = smin3(cr, sSphere(p - (tr[i] + V3{-0.2f, 0.74f, 0.02f}), 0.2f), 0.1f);
            U(h, cr, M_LEAF);
        }
        const V3 fl[5] = {{-0.75f, 0, 0.55f}, {-0.6f, 0, 0.75f}, {0.95f, 0, 0.6f}, {-0.95f, 0, -0.2f}, {0.75f, 0, -0.5f}};
        for (int i = 0; i < 5; i++) {
            float ht = 0.12f + 0.04f * (i % 2);
            U(h, sCapsule(p, fl[i], fl[i] + V3{0, ht, 0}, 0.01f, 0.01f), M_LEAF);
            U(h, sEll(p - (fl[i] + V3{0, ht, 0}), {0.04f, 0.02f, 0.04f}), M_FLOWER);
            U(h, sSphere(p - (fl[i] + V3{0, ht + 0.015f, 0}), 0.016f), M_YEL);
        }
    }
    // elephant (bounding sphere first)
    V3 ec = s.E.pos + V3{0, 0.4f, 0};
    float db = len(p - ec) - 0.72f;
    if (db > 0.05f) U(h, db, M_SKIN); else elephant(s, p, h);
    // balloon
    const Ball& B = s.B;
    if (B.on) {
        int m = B.yellow ? M_YEL : M_RED;
        if (B.flat) U(h, sEll(p - B.c, {0.07f, 0.014f, 0.055f}), m);
        else {
            U(h, sEll(p - B.c, {B.r * 0.95f, B.r * 1.08f, B.r * 0.95f}), m);
            if (B.r > 0.06f) U(h, sSphere(p - (B.c - V3{0, B.r * 1.08f, 0}), 0.018f), m);
        }
        if (B.string) {
            V3 a = B.s0, b = B.s1, mid = (a + b) * 0.5f + V3{0.04f * (float)std::sin(s.t * 3), 0, 0};
            U(h, std::min(sCapsule(p, a, mid, 0.006f, 0.006f), sCapsule(p, mid, b, 0.006f, 0.006f)), M_STR);
        }
    }
    if (s.D.on) { float dd = len(p - s.D.pos) - 0.2f; if (dd > 0.05f) U(h, dd, M_BIRD); else bird(s.D, p, h, s.D.carry); }
    for (auto& b : s.bits) U(h, b.m == M_RED || b.m == M_CLOUD ? sEll(p - b.c, {b.r, b.r * 0.4f, b.r * 0.8f}) : sSphere(p - b.c, b.r), b.m);
    return h;
}

static V3 clayBump(V3 p, V3 n, float amt) {
    // lumpy, finger-pressed surface: perturb the normal with low-frequency noise
    V3 g{noise3(p * 28.f) - 0.5f, noise3(p * 28.f + V3{7, 3, 1}) - 0.5f, noise3(p * 28.f + V3{2, 9, 5}) - 0.5f};
    V3 g2{noise3(p * 90.f) - 0.5f, noise3(p * 90.f + V3{4, 1, 8}) - 0.5f, noise3(p * 90.f + V3{6, 2, 3}) - 0.5f};
    return norm(n + g * amt + g2 * (amt * 0.35f));
}

static const V3 KEY = norm(V3{-0.45f, 0.8f, 0.5f});
static const V3 KEYC = V3{1.0f, 0.9f, 0.75f} * 2.0f;

static V3 shade(const St& s, V3 p, V3 rd, int m) {
    V3 n = normalAt(s, map, p, 0.002f);
    V3 base{0.5f, 0.5f, 0.5f}; float spec = 0.12f, gloss = 14, wrap = 0.45f, bump = 0.35f;
    switch (m) {
        case M_SKIN: base = {0.42f, 0.55f, 0.72f}; break;
        case M_EAR_IN: base = {0.95f, 0.6f, 0.65f}; break;
        case M_PINK: base = {1.0f, 0.55f, 0.6f}; bump = 0.2f; break;
        case M_EYE: base = {0.95f, 0.94f, 0.9f}; spec = 0.4f; gloss = 60; bump = 0.08f; break;
        case M_PUPIL: base = {0.02f, 0.02f, 0.03f}; spec = 1.0f; gloss = 150; bump = 0.03f; break;
        case M_NAIL: base = {0.95f, 0.9f, 0.8f}; break;
        case M_RED: base = {0.95f, 0.08f, 0.1f}; spec = 0.35f; gloss = 40; bump = 0.18f; break;
        case M_YEL: base = {1.0f, 0.78f, 0.1f}; spec = 0.3f; gloss = 40; bump = 0.18f; break;
        case M_STR: base = {0.95f, 0.95f, 0.9f}; bump = 0.f; break;
        case M_BIRD: base = {1.0f, 0.75f, 0.12f}; break;
        case M_BEAK: base = {1.0f, 0.45f, 0.08f}; break;
        case M_GROUND: base = {0.3f, 0.62f, 0.22f}; bump = 0.5f; break;
        case M_BACK: { float k = clampf((p.y - 0.f) / 3.f, 0, 1); base = mix(V3{0.75f, 0.88f, 0.95f}, V3{0.35f, 0.6f, 0.92f}, k); bump = 0.25f; wrap = 1.0f; break; }
        case M_CLOUD: base = {0.97f, 0.97f, 0.97f}; wrap = 0.8f; break;
        case M_SUN: base = {1.0f, 0.82f, 0.2f}; wrap = 1.f; break;
        case M_TRUNKW: base = {0.5f, 0.3f, 0.15f}; bump = 0.6f; break;
        case M_LEAF: base = {0.2f, 0.55f, 0.2f}; bump = 0.6f; break;
        case M_FLOWER: base = {1.0f, 0.45f, 0.7f}; break;
        case M_DUST: base = {0.75f, 0.7f, 0.6f}; wrap = 0.8f; break;
    }
    // stable texture on moving characters: lump pattern rides in character space
    V3 tp = p;
    if (m == M_SKIN || m == M_EAR_IN || m == M_PINK || m == M_NAIL) tp = eToLocal(s.E, p);
    if (m == M_BIRD || m == M_BEAK) tp = p - s.D.pos;
    if (m == M_RED || m == M_YEL) tp = p - s.B.c;
    n = clayBump(tp, n, bump);
    float jit = hash((uint32_t)(p.x * 3000) * 31u ^ (uint32_t)(p.z * 3000) * 17u ^ (uint32_t)(p.y * 3000)) / 4294967296.f;
    float sh = softShadow(s, map, p + n * 0.004f, KEY, 7.f, 4.f, jit);
    float ao = ambOcc(s, map, p, n);
    V3 c = light3(base, n, rd, sh, ao, KEY, KEYC * s.flick, spec, gloss, wrap);
    c = c + base * V3{0.55f, 0.6f, 0.7f} * (0.35f * ao);   // soft studio bounce
    if (m == M_SUN) c = c + V3{1.0f, 0.7f, 0.2f} * 0.5f;
    return c;
}

static V3 pixel(const St& s, float x, float y) {
    V3 rd = camRay(s.cam, x, y);
    int m; float t = march(s, map, s.cam.ro, rd, 12.f, m);
    V3 c = t > 0 ? shade(s, s.cam.ro + rd * t, rd, m) : V3{0.6f, 0.75f, 0.9f};
    float vig = 1 - 0.22f * (x * x * 1.6f + y * y * 0.5f);
    return c * vig;
}

int main(int argc, char** argv) { return runFrames(argc, argv, 1, 2, prep, pixel); }
