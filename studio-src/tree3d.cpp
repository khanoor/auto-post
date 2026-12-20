// Test: 3D CGI "seed to tree" growth, 12 s vertical. Procedural branching tree grown segment by segment.
#include "rm3d.hpp"
#include <vector>

constexpr double END = 12.0, CRACK = 1.2, GROW0 = 1.4, LEAF0 = 4.6, BLOOM0 = 8.6;
struct Seg { V3 a, b; float r0, r1; double t0, dur; int depth; bool tip; };
struct Leaf { V3 c; float r; double t0; float seed; };
struct Flower { V3 c; double t0; int leaf; };
struct St { double t; std::vector<Seg> segs; std::vector<Leaf> leaves; std::vector<Flower> flowers; V3 bmin, bmax; float seedWob, seedOpen; Cam cam; float sway; V3 tip; float sprout; };

static const V3 KEY = norm(V3{0.6f, 0.7f, 0.35f});
static const V3 KEYC = V3{1.0f, 0.9f, 0.75f} * 2.2f;
static inline float E(double a, double b, double t) { return (float)ease(a, b, t); }
static inline float S(double a, double b, double t) { return (float)ss(a, b, t); }

// full-grown tree, built once
static std::vector<Seg> FULL;
static void build(V3 a, V3 dir, float L, float r, int depth, double t0, uint32_t id) {
    double dur = 1.1 - 0.15 * depth;
    bool tip = depth == 3;
    FULL.push_back({a, a + dir * L, r, r * 0.68f, t0, dur, depth, tip});
    if (tip) return;
    V3 b = a + dir * L;
    int kids = depth == 0 ? 3 : 3;
    for (int k = 0; k < kids; k++) {
        float yaw = k * 2.399f + depth * 1.1f + 0.3f * (rnd(id, k) - 0.5f);
        float tilt = (depth == 0 ? 0.55f : 0.42f) + 0.15f * (float)rnd(id + 7, k);
        V3 side = norm(rotY3(V3{1, 0, 0}, yaw));
        V3 nd = norm(dir * std::cos(tilt) + side * std::sin(tilt) + V3{0, 0.15f, 0});
        build(b, nd, L * (0.72f + 0.08f * (float)rnd(id + 3, k)), r * 0.62f, depth + 1, t0 + dur * 0.8, id * 7 + k + 1);
    }
}

static St prep(int f) {
    if (FULL.empty()) build({0, 0.02f, 0}, norm(V3{0.04f, 1, 0.02f}), 1.05f, 0.11f, 0, GROW0, 1);
    St s{}; double t = f / 24.0; s.t = t;
    float thick = 0.3f + 0.7f * E(GROW0, BLOOM0, t);   // the trunk keeps thickening as the tree ages
    s.sway = 0.02f * std::sin((float)t * 1.3f) * S(LEAF0, LEAF0 + 2, t);
    s.bmin = {1e9f, 1e9f, 1e9f}; s.bmax = {-1e9f, -1e9f, -1e9f};
    float H = 0.05f;
    for (size_t i = 0; i < FULL.size(); i++) {
        const Seg& F = FULL[i];
        float g = clampf((float)((t - F.t0) / F.dur), 0, 1);
        if (g <= 0) continue;
        g = g * g * (3 - 2 * g);
        float h = F.a.y;   // sway grows with height
        V3 sw{s.sway * h * h, 0, s.sway * 0.5f * h * h};
        V3 a = F.a + sw, b = mix(F.a, F.b, g); b = b + V3{s.sway * b.y * b.y, 0, s.sway * 0.5f * b.y * b.y};
        float young = std::min(1.f, g * 2.f);
        if (i == 0) s.tip = b;
        H = std::max(H, b.y);
        Seg c{a, b, F.r0 * thick * young, F.r1 * thick * young, F.t0, F.dur, F.depth, F.tip};
        s.segs.push_back(c);
        for (V3 q : {a, b}) { s.bmin = {std::min(s.bmin.x, q.x), std::min(s.bmin.y, q.y), std::min(s.bmin.z, q.z)}; s.bmax = {std::max(s.bmax.x, q.x), std::max(s.bmax.y, q.y), std::max(s.bmax.z, q.z)}; }
        // leaf clusters on the tips (and the depth-2 joints), springing out once the twig is done
        if (F.depth >= 2) {
            double lt = std::max(LEAF0, F.t0 + F.dur * 0.7) + 0.15 * rnd((uint32_t)i, 9);
            float u = (float)((t - lt) / 0.9);
            if (u > 0) {
                float sp = u >= 1 ? 1.f : 1 - std::exp(-5 * u) * std::cos(9 * u);
                float r = (F.tip ? 0.3f : 0.22f) * sp;
                V3 c2 = b + norm(F.b - F.a) * (0.08f * sp);
                s.leaves.push_back({c2, r, lt, (float)rnd((uint32_t)i, 4)});
                for (int k = 0; k < 7; k++) {   // blossoms pop on the outside of each cluster
                    double ft = BLOOM0 + 0.9 * rnd((uint32_t)i, 20 + k);
                    if (t > ft && F.tip) {
                        V3 dir = norm(V3{(float)rnd((uint32_t)i, 30 + k) - 0.5f, 0.6f + 0.4f * (float)rnd((uint32_t)i, 40 + k), (float)rnd((uint32_t)i, 50 + k) - 0.5f});
                        s.flowers.push_back({c2 + dir * (r * 0.92f), ft, (int)s.leaves.size() - 1});
                    }
                }
                s.bmin = s.bmin - V3{0.4f, 0.4f, 0.4f}; s.bmax = s.bmax + V3{0.4f, 0.4f, 0.4f};
            }
        }
    }
    if (s.sprout > 0) { s.bmin = s.bmin - V3{0.25f, 0.1f, 0.25f}; s.bmax = s.bmax + V3{0.25f, 0.15f, 0.25f}; }
    if (s.segs.empty()) s.bmin = s.bmax = {0, -5, 0};
    s.bmin = s.bmin - V3{0.15f, 0.15f, 0.15f}; s.bmax = s.bmax + V3{0.15f, 0.15f, 0.15f};
    s.seedWob = (t > 0.5 && t < CRACK) ? 0.15f * std::sin((float)t * 30) * S(0.5, 0.8, t) : 0.f;
    s.seedOpen = E(CRACK, CRACK + 0.6, t);
    // two sprout leaves on the young stem, shrinking away once the real canopy arrives
    s.sprout = S(GROW0 + 0.4, GROW0 + 1.0, t) * (1 - S(LEAF0 - 0.6, LEAF0 + 0.4, t));
    // camera: starts close on the seed, then keeps the growing tree framed while slowly orbiting
    float Hc = H + (s.leaves.empty() ? 0.f : 0.3f);
    float dist = 0.9f + 1.6f * Hc, ang = 0.4f + 0.55f * (float)(t / END);
    float ty = 0.06f + 0.5f * Hc;
    V3 ro{dist * std::sin(ang), 0.25f + 0.45f * Hc, dist * std::cos(ang)};
    s.cam = lookAt(ro, {0, ty, 0}, 1.7f);
    return s;
}

static float leafD(const Leaf& L, V3 p, float sway) {
    V3 q = p - L.c;
    float d = sEll(q, {L.r * 1.15f, L.r * 0.85f, L.r * 1.1f});
    if (d < 0.12f) d += 0.05f * L.r / 0.3f * (noise3(p * 9.f + V3{L.seed * 10, sway * 20, 0}) - 0.5f) + 0.025f * (noise3(p * 22.f) - 0.5f);
    return d;
}

static Hit map(const St& s, V3 p) {
    Hit h{p.y + 0.0f, 0};   // ground
    float mound = sEll(p - V3{0, -0.02f, 0}, {0.55f, 0.1f, 0.55f});
    U(h, smin3(p.y, mound, 0.12f) + 0.006f * noise3(p * 30.f), 1);
    // seed: two halves that split open
    {
        V3 q = rotZ3(p - V3{0, 0.07f, 0}, s.seedWob);
        float open = s.seedOpen;
        for (int sg : {-1, 1}) {
            V3 hq = rotZ3(q - V3{sg * 0.07f * open, -0.02f * open, 0}, -sg * 0.9f * open);
            float half = std::max(sEll(hq, {0.06f, 0.08f, 0.055f}), (open > 0.01f ? -sg * hq.x : -1.f));
            U(h, half, 2);
        }
    }
    if (p.x < s.bmin.x || p.y < s.bmin.y || p.z < s.bmin.z || p.x > s.bmax.x || p.y > s.bmax.y || p.z > s.bmax.z) {
        float dx = std::max({s.bmin.x - p.x, p.x - s.bmax.x, 0.f}), dy = std::max({s.bmin.y - p.y, p.y - s.bmax.y, 0.f}), dz = std::max({s.bmin.z - p.z, p.z - s.bmax.z, 0.f});
        float db = std::sqrt(dx * dx + dy * dy + dz * dz);
        if (db > 0.05f) { h.d = std::min(h.d, db); return h; }
    }
    float bark = 1e9f;
    for (const Seg& g : s.segs) {
        // cheap bound first: distance to the segment's bounding sphere
        V3 mc = (g.a + g.b) * 0.5f; float br = len(g.b - g.a) * 0.5f + g.r0 + 0.05f;
        float bd = len(p - mc) - br;
        bark = bd > 0.05f ? std::min(bark, bd) : smin3(bark, sCapsule(p, g.a, g.b, g.r0, g.r1), 0.03f);
    }
    bark += 0.004f * noise3(V3{p.x * 60, p.y * 8, p.z * 60});
    U(h, bark, 3);
    if (s.sprout > 0.01f) for (int sg : {-1, 1}) {
        V3 q = rotZ3(p - s.tip - V3{sg * 0.09f * s.sprout, -0.02f, 0}, sg * 0.35f);
        U(h, sEll(q, V3{0.1f, 0.018f, 0.055f} * s.sprout), 4);
    }
    static thread_local std::vector<char> near; near.assign(s.leaves.size(), 0);
    for (size_t i = 0; i < s.leaves.size(); i++) {
        const Leaf& L = s.leaves[i]; if (L.r <= 0.005f) continue;
        float bd = len(p - L.c) - L.r * 1.2f - 0.08f;
        if (bd > 0.05f) { h.d = std::min(h.d, bd); h.m = h.d == bd ? 4 : h.m; continue; }
        near[i] = 1; U(h, leafD(L, p, s.sway), 4);
    }
    for (const Flower& F : s.flowers) {
        if (!near[F.leaf]) continue;
        float a = std::min(1.f, (float)(s.t - F.t0) / 0.35f);
        float r = 0.055f * (a < 1 ? 1 - std::exp(-6 * a) * std::cos(10 * a) : 1.f);
        U(h, sSphere(p - F.c, r), 5);
    }
    return h;
}

static V3 skyCol(V3 d) {
    float g = clampf(d.y * 1.4f + 0.1f, 0, 1);
    V3 c = mix(V3{0.9f, 0.85f, 0.75f}, V3{0.2f, 0.45f, 0.9f}, std::pow(g, 0.5f));
    float sun = std::max(0.f, dot(d, KEY));
    return c + V3{1.0f, 0.85f, 0.6f} * (std::pow(sun, 400.f) * 6 + std::pow(sun, 8.f) * 0.25f);
}

static V3 pixel(const St& s, float x, float y) {
    V3 ro = s.cam.ro, rd = camRay(s.cam, x, y);
    int m; float t = march(s, map, ro, rd, 40.f, m);
    if (t < 0) return skyCol(rd);
    V3 p = ro + rd * t, n = normalAt(s, map, p);
    float sh = softShadow(s, map, p + n * 0.01f, KEY, 14.f, 8.f, hash((uint32_t)(x * 9e3f) ^ (uint32_t)(y * 7e4f)) / 4294967296.f);
    float ao = ambOcc(s, map, p, n);
    V3 base; float spec = 0.1f, gloss = 16;
    if (m <= 1) {
        float soil = sstep(0.9f, 0.4f, std::sqrt(p.x * p.x + p.z * p.z));
        V3 grass = mix(V3{0.08f, 0.28f, 0.04f}, V3{0.18f, 0.4f, 0.07f}, noise3(p * 6.f));
        base = mix(grass, V3{0.36f, 0.24f, 0.15f} * (0.8f + 0.4f * noise3(p * 25.f)), soil);
    } else if (m == 2) { base = {0.45f, 0.28f, 0.14f}; spec = 0.3f; gloss = 30; }
    else if (m == 3) { base = mix(V3{0.35f, 0.24f, 0.16f}, V3{0.45f, 0.62f, 0.25f}, sstep(0.9f, 1.8f, p.y) * 0.3f + (s.t < 3 ? 0.7f * (1 - S(2, 3.5, s.t)) : 0.f)); base = base * (0.8f + 0.3f * noise3(V3{p.x * 40, p.y * 4, p.z * 40})); }
    else if (m == 4) { base = mix(V3{0.15f, 0.42f, 0.1f}, V3{0.42f, 0.7f, 0.18f}, noise3(p * 7.f)); spec = 0.15f; gloss = 20; }
    else { base = {1.0f, 0.3f, 0.5f}; spec = 0.3f; gloss = 40; }
    V3 c = light3(base, n, rd, sh, ao, KEY, KEYC, spec, gloss, m == 4 ? 0.5f : 0.2f);
    if (m == 4) c = c + V3{0.25f, 0.45f, 0.08f} * (0.25f * std::pow(clampf(dot(rd, KEY), 0, 1), 2.f));   // light through the leaves
    float fog = 1 - std::exp(-t * 0.012f);
    return mix(c, skyCol(rd), fog);
}

int main(int argc, char** argv) { return runFrames(argc, argv, 1, 1, prep, pixel); }
