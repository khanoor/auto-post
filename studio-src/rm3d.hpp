// Small reusable 3D ray-marching core for the 3D-animated and claymation styles.
// A scene supplies:  Hit map(const St&, V3 p)  and  V3 shade(const St&, V3 p, V3 n, V3 rd, int mat, float ao, float sh)
#pragma once
#include "common.hpp"

static inline V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
static inline V3 v3(float a, float b, float c) { return {a, b, c}; }
static inline V3 vabs(V3 a) { return {std::fabs(a.x), std::fabs(a.y), std::fabs(a.z)}; }
static inline V3 vmax0(V3 a) { return {std::max(a.x, 0.f), std::max(a.y, 0.f), std::max(a.z, 0.f)}; }
static inline V3 reflect3(V3 d, V3 n) { return d - n * (2 * dot(d, n)); }
static inline V3 rotY3(V3 p, float a) { float c = std::cos(a), s = std::sin(a); return {c * p.x + s * p.z, p.y, -s * p.x + c * p.z}; }
static inline V3 rotX3(V3 p, float a) { float c = std::cos(a), s = std::sin(a); return {p.x, c * p.y - s * p.z, s * p.y + c * p.z}; }
static inline V3 rotZ3(V3 p, float a) { float c = std::cos(a), s = std::sin(a); return {c * p.x - s * p.y, s * p.x + c * p.y, p.z}; }

// primitives
static inline float sSphere(V3 p, float r) { return len(p) - r; }
static inline float sEll(V3 p, V3 r) { float k0 = len(V3{p.x / r.x, p.y / r.y, p.z / r.z}), k1 = len(V3{p.x / (r.x * r.x), p.y / (r.y * r.y), p.z / (r.z * r.z)}); return k1 > 1e-6f ? k0 * (k0 - 1) / k1 : -std::min({r.x, r.y, r.z}); }
static inline float sBox(V3 p, V3 b, float r = 0) { V3 q = vabs(p) - b; return len(vmax0(q)) + std::min(std::max(q.x, std::max(q.y, q.z)), 0.f) - r; }
static inline float sCapsule(V3 p, V3 a, V3 b, float ra, float rb) {
    V3 pa = p - a, ba = b - a; float h = clampf(dot(pa, ba) / dot(ba, ba), 0, 1);
    return len(pa - ba * h) - mixf(ra, rb, h);
}
static inline float sTorus(V3 p, float R, float r) { float q = std::sqrt(p.x * p.x + p.z * p.z) - R; return std::sqrt(q * q + p.y * p.y) - r; }
static inline float sCyl(V3 p, float r, float h) { float dx = std::sqrt(p.x * p.x + p.z * p.z) - r, dy = std::fabs(p.y) - h; return std::min(std::max(dx, dy), 0.f) + std::sqrt(std::max(dx, 0.f) * std::max(dx, 0.f) + std::max(dy, 0.f) * std::max(dy, 0.f)); }
static inline float smin3(float a, float b, float k) { float h = clampf(.5f + .5f * (b - a) / k, 0, 1); return mixf(b, a, h) - k * h * (1 - h); }
static inline float noise3(V3 p) {
    int ix = (int)std::floor(p.x), iy = (int)std::floor(p.y), iz = (int)std::floor(p.z);
    float fx = p.x - ix, fy = p.y - iy, fz = p.z - iz;
    fx = fx * fx * (3 - 2 * fx); fy = fy * fy * (3 - 2 * fy); fz = fz * fz * (3 - 2 * fz);
    auto H = [](int x, int y, int z) { return hash((uint32_t)x * 73856093u ^ (uint32_t)y * 19349663u ^ (uint32_t)z * 83492791u) / 4294967296.f; };
    float a = mixf(mixf(H(ix, iy, iz), H(ix + 1, iy, iz), fx), mixf(H(ix, iy + 1, iz), H(ix + 1, iy + 1, iz), fx), fy);
    float b = mixf(mixf(H(ix, iy, iz + 1), H(ix + 1, iy, iz + 1), fx), mixf(H(ix, iy + 1, iz + 1), H(ix + 1, iy + 1, iz + 1), fx), fy);
    return mixf(a, b, fz);
}

struct Hit { float d; int m; };
static inline void U(Hit& h, float d, int m) { if (d < h.d) { h.d = d; h.m = m; } }

struct Cam { V3 ro, fw, rt, up; float zoom; };
static Cam lookAt(V3 ro, V3 ta, float zoom) {
    V3 fw = norm(ta - ro), rt = norm(cross(fw, V3{0, 1, 0})), up = cross(rt, fw);
    return {ro, fw, rt, up, zoom};
}
static inline V3 camRay(const Cam& c, float x, float y) { return norm(c.fw * c.zoom + c.rt * x + c.up * y); }

template <class S, class MapF>
static float march(const S& s, MapF map, V3 ro, V3 rd, float tmax, int& mat) {
    float t = 0.01f; Hit h{1e9f, -1};
    for (int i = 0; i < 240; i++) {
        h = map(s, ro + rd * t);
        if (h.d < 0.0015f * t) { mat = h.m; return t; }
        t += h.d * 0.9f;
        if (t > tmax) { mat = -1; return -1; }
    }
    if (h.d < 0.03f) { mat = h.m; return t; }  // ran out of steps grazing a surface: count it as a hit
    mat = -1; return -1;
}
template <class S, class MapF>
static V3 normalAt(const S& s, MapF map, V3 p, float e = 0.003f) {
    V3 n{map(s, p + V3{e, 0, 0}).d - map(s, p - V3{e, 0, 0}).d, map(s, p + V3{0, e, 0}).d - map(s, p - V3{0, e, 0}).d, map(s, p + V3{0, 0, e}).d - map(s, p - V3{0, 0, e}).d};
    return norm(n);
}
template <class S, class MapF>
static float softShadow(const S& s, MapF map, V3 ro, V3 rd, float k = 10.f, float tmax = 12.f, float jit = 0.f) {
    float r = 1, t = 0.02f + 0.03f * jit;
    for (int i = 0; i < 72 && t < tmax; i++) {
        float h = map(s, ro + rd * t).d;
        r = std::min(r, k * h / t);
        if (r < 0.01f) return 0;
        t += clampf(h, 0.01f, 0.3f);
    }
    return clampf(r, 0, 1);
}
template <class S, class MapF>
static float ambOcc(const S& s, MapF map, V3 p, V3 n) {
    float o = 0, w = 1;
    for (int i = 1; i <= 4; i++) { float h = 0.06f * i; o += w * (h - map(s, p + n * h).d); w *= 0.6f; }
    return clampf(1 - 2.2f * o, 0, 1);
}
// warm key + cool fill + rim, a broad diffuse, a specular lobe of chosen size
static V3 light3(V3 base, V3 n, V3 rd, float sh, float ao, V3 key, V3 keyC, float spec, float gloss, float wrap = 0.2f) {
    float dk = clampf((dot(n, key) + wrap) / (1 + wrap), 0, 1) * sh;
    V3 fillD = norm(V3{-key.x, 0.4f, -key.z});
    float df = clampf(dot(n, fillD) * 0.5f + 0.5f, 0, 1);
    float rim = std::pow(clampf(1 + dot(n, rd), 0, 1), 3.f);
    V3 h = norm(key - rd);
    float sp = std::pow(clampf(dot(n, h), 0, 1), gloss) * spec * sh;
    float sky = 0.5f + 0.5f * n.y;
    V3 c = base * (keyC * dk + V3{0.35f, 0.45f, 0.65f} * (0.35f * df * ao) + V3{0.55f, 0.6f, 0.7f} * (0.25f * sky * ao)) + keyC * sp + V3{0.9f, 0.85f, 0.8f} * (rim * 0.25f * ao);
    return c;
}
