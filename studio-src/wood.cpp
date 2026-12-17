// "Mendhak ki Chhatri" - 20 s woodblock-print reel: flat inks, key-block outlines, bokashi gradation,
// seigaiha wave pattern, diagonal rain strokes, washi paper fibres.
#include "common.hpp"
#include "timeline3.hpp"
using namespace tl;

constexpr float F = 0.19f;  // frog scale
constexpr float A_ = 1080.f / 1920.f;
const V3 INK{0.05f, 0.05f, 0.09f};
const V2 SEAT{-0.15f, -0.42f}, LOTUS{0.13f, -0.62f};

struct St {
    double t;
    V2 frog; float ang, flip, close, rain, sun, tongue, croak, eye, flying, gust, bounce;
};

static St prep(int f) {
    St s{}; double t = f / 24.0; s.t = t;
    s.rain = (float)(1 - ss(RAIN_OFF0, RAIN_OFF1, t));
    s.sun = (float)ease(SUN0, SUN1, t);
    s.gust = (float)(ss(GUST0, GUST0 + .3, t) * (1 - ss(LIFT0 + .8, LIFT0 + 1.6, t)));
    s.flip = (float)(spring(FLIP, 0.6, t) - spring(FLIPBACK, 0.7, t));
    s.flip = clampf(s.flip, -0.2f, 1.15f);
    s.close = (float)ease(CLOSE0, CLOSE1, t);
    double tt = (t - TONGUE) / (TONGUE_END - TONGUE);
    s.tongue = (tt > 0 && tt < 1) ? (float)std::sin(tt * PI) : 0.f;
    auto pk = [&](double c) { double x = (t - c) / 0.5; return x > 0 && x < 1 ? std::sin(x * PI) : 0.0; };
    s.croak = (float)std::max(pk(CROAK1), pk(CROAK2));
    auto blink = [&](double b) { double x = std::fabs(t - b) / 0.08; return x < 1 ? x : 1.0; };
    s.eye = (float)std::min({blink(BLINK1), blink(BLINK2), blink(BLINK3)});
    // flight path: seat -> up and across (umbrella inside out) -> parachute down to the lotus
    V2 p = SEAT;
    s.flying = 0;
    if (t > LIFT0 && t < LAND) {
        s.flying = 1;
        double u = (t - LIFT0) / (FLIPBACK - LIFT0);
        if (t < FLIPBACK) {
            double e = ease(0, 1, u);
            p = {(float)(SEAT.x + 0.10 * std::sin(e * PI * 1.0) + 0.22 * e), (float)(SEAT.y + 0.62 * std::sin(e * PI * 0.5) + 0.05 * std::sin(u * 9))};
        } else {
            double v = ease(FLIPBACK, LAND, t);
            V2 top{SEAT.x + 0.22f, SEAT.y + 0.62f};
            p = {(float)(top.x + (LOTUS.x - top.x) * v + 0.08 * std::sin(v * PI * 3)), (float)(top.y + (LOTUS.y + 0.03f - top.y) * v)};
        }
    } else if (t >= LAND) p = LOTUS + V2{0, 0.03f};
    s.bounce = t > LAND ? (float)(std::exp(-(t - LAND) * 6) * std::sin((t - LAND) * 25)) : 0.f;
    p.y += 0.02f * s.bounce;
    s.frog = p;
    s.ang = s.flying ? (float)(0.22 * std::sin((t - LIFT0) * 3.1)) : (float)(-0.06 * s.gust);
    return s;
}

static inline float cover(float d) { return clampf(0.5f - d * 960.f, 0, 1); }
struct Ink {
    V3 c;
    void fill(float d, V3 col, float line = 0.0028f) {
        c = mix(c, col, cover(d));
        if (line > 0) c = mix(c, INK, cover(std::fabs(d) - line * 0.5f));
    }
    void line(float d, float w, V3 col = INK) { c = mix(c, col, cover(d - w * 0.5f)); }
};
static float ell(V2 q, V2 c, V2 r) { V2 d = q - c; float k = len(V2{d.x / r.x, d.y / r.y}); return (k - 1) * std::min(r.x, r.y); }

// umbrella in frog-local units, origin at the top of the shaft
static void umbrella(Ink& k, V2 q, float flip, float close, float sc) {
    float R = 1.05f * mixf(1.f, 0.22f, close), H = 0.55f * mixf(1.f, 1.6f, close);
    float f = clampf(flip, 0, 1);
    float xr = q.x / R, x2 = xr * xr;
    float lo = mixf(0.f, H * x2, f), hi = mixf(H * (1 - x2), H, f);
    if (flip < 0) { hi = H * (1 - x2) * (1 - flip); }
    float d = std::max({lo - q.y, q.y - hi, std::fabs(q.x) - R}) * sc;
    bool inside = f > 0.5f;
    V3 red = inside ? V3{0.55f, 0.06f, 0.05f} : V3{0.85f, 0.10f, 0.07f};
    // bokashi on the canopy: darker toward the edge
    red = red * (1.0f - 0.25f * x2);
    k.fill(d, red);
    if (cover(d) > 0) {
        V2 apex = inside ? V2{0, lo * 0 + 0.f} : V2{0, hi};
        if (!inside) apex = {0, H * (1 - f)};
        for (int i = -3; i <= 3; i++) {
            float ex = R * i / 3.3f;
            V2 e{ex, inside ? H : mixf(0.f, H * (ex / R) * (ex / R), f)};
            float rib = std::max(sdSeg(q, apex, e) * sc, d);
            k.line(rib, inside ? 0.0035f : 0.0018f, inside ? INK : V3{0.35f, 0.03f, 0.03f});
        }
    }
}

static void frogDraw(Ink& k, const St& s, V2 p) {
    V2 q = rot(p - s.frog, -s.ang) * (1 / F);
    if (std::fabs(q.x) > 2.0f || q.y < -1.2f || q.y > 3.4f) return;
    float t = (float)s.t;
    V3 g{0.10f, 0.50f, 0.10f}, gl{0.55f, 0.75f, 0.30f};
    // umbrella shaft + canopy (behind the frog)
    V2 top{0.45f, 2.0f - 0.1f * s.close};
    k.line(sdSeg(q, {0.45f, 0.75f}, top) * F, 0.004f, {0.35f, 0.20f, 0.08f});
    umbrella(k, q - top, s.flip, s.close, F);
    // legs: tucked when sitting, dangling when flying
    float fl = s.flying;
    for (int sd = -1; sd <= 1; sd += 2) {
        V2 lc{mixf(0.48f, 0.30f, fl) * sd, mixf(0.12f, -0.12f, fl)};
        k.fill(ell(q, lc, {mixf(0.26f, 0.12f, fl), mixf(0.14f, 0.32f, fl)}) * F, g);
        k.fill(ell(q, lc + V2{0.12f * sd, mixf(-0.1f, -0.30f, fl)}, {0.16f, 0.06f}) * F, g);
    }
    // body, belly, head
    k.fill(ell(q, {0, 0.45f}, {0.55f, 0.42f}) * F, g);
    k.fill(ell(q, {0, 0.38f}, {0.34f, 0.26f}) * F, {0.85f, 0.85f, 0.55f}, 0.0f);
    // spots
    for (auto sp : {V2{-0.30f, 0.62f}, V2{0.32f, 0.50f}, V2{-0.12f, 0.75f}}) k.fill(sdCircle(q - sp, 0.06f) * F, {0.10f, 0.35f, 0.10f}, 0);
    k.fill(ell(q, {0, 0.88f}, {0.52f, 0.32f}) * F, g);
    // throat sac when croaking
    if (s.croak > 0.02f) k.fill(ell(q, {0, 0.66f}, {0.22f + 0.12f * s.croak, 0.10f + 0.16f * s.croak}) * F, {0.95f, 0.85f, 0.55f});
    // arm holding the shaft
    k.line(sdSeg(q, {0.25f, 0.55f}, {0.45f, 0.95f}) * F, 0.010f, g);
    k.fill(sdCircle(q - V2{0.45f, 0.95f}, 0.09f) * F, g);
    // eyes on top of the head
    for (int sd = -1; sd <= 1; sd += 2) {
        V2 ec{0.27f * sd, 1.15f};
        k.fill(sdCircle(q - ec, 0.19f) * F, g);
        float op = std::max(s.eye, 0.08f);
        V2 eq = q - ec; eq.y /= op;
        k.fill(sdCircle(eq, 0.13f) * F * op, {1.0f, 0.97f, 0.88f});
        V2 look = s.flying ? V2{0, -0.04f} : V2{0.03f * (float)std::sin(t * 0.7f), 0.03f};
        if (s.t > SUN0 && s.t < CLOSE0) look = {0.05f, 0.05f};
        k.fill(sdCircle(eq - look * (1 / 1.f), 0.065f) * F * op, INK, 0);
    }
    // mouth: wide line, open "O" while flying
    if (s.flying > 0.5f) k.fill(ell(q, {0, 0.80f}, {0.10f, 0.08f}) * F, {0.45f, 0.08f, 0.1f});
    else k.line(std::max(std::fabs(sdCircle(q - V2{0, 1.05f}, 0.30f)), q.y - 0.86f) * F, 0.0025f);
    // tongue catching a raindrop
    if (s.tongue > 0.01f) {
        V2 tip = V2{0, 0.82f} + (V2{-0.55f, 1.9f} - V2{0, 0.82f}) * s.tongue;
        k.line(sdSeg(q, {0, 0.82f}, tip) * F, 0.008f, {0.9f, 0.35f, 0.45f});
        k.fill(sdCircle(q - tip, 0.07f) * F, {0.9f, 0.35f, 0.45f});
    }
    // cheek blush (woodblock pink)
    for (int sd = -1; sd <= 1; sd += 2) k.fill(ell(q, {0.32f * sd, 0.78f}, {0.08f, 0.04f}) * F, {0.95f, 0.55f, 0.55f}, 0);
}

static V3 pixel(const St& s, float x, float y) {
    V2 p{x, y};
    float t = (float)s.t;
    // washi paper: long fibres + speckle
    float fib = 0.94f + 0.05f * noise(V2{x * 70.f, y * 900.f}) + 0.04f * noise(V2{x * 600.f, y * 600.f});
    Ink k;
    // sky bokashi: indigo band at the top fades to paper; warms when the sun rises
    float b = sstep(0.98f, 0.05f, y);
    V3 top = mix(V3{0.03f, 0.07f, 0.30f}, V3{0.85f, 0.25f, 0.10f}, s.sun * 0.7f);
    V3 paper = mix(V3{0.80f, 0.78f, 0.70f}, V3{0.98f, 0.88f, 0.70f}, s.sun);
    k.c = mix(top, paper, b);
    // red sun disc
    V2 sc{0.22f, 0.32f + 0.30f * s.sun};
    if (s.sun > 0) k.fill(sdCircle(p - sc, 0.11f), V3{0.85f, 0.05f, 0.03f}, 0);
    // distant hills, flat blue-grey with key line
    float hill = y - (-0.12f + 0.08f * std::sin(x * 4.f + 0.5f) + 0.04f * std::sin(x * 11.f));
    k.fill(hill * 0.9f, {0.45f, 0.55f, 0.62f});
    float hill2 = y - (-0.20f + 0.05f * std::sin(x * 6.f - 1.f));
    k.fill(hill2 * 0.9f, {0.28f, 0.42f, 0.40f});
    // water: graded indigo with seigaiha waves
    float wl = -0.25f;
    if (y < wl + 0.01f) {
        float wb = sstep(wl, -1.f, y);
        V3 wc = mix(V3{0.22f, 0.45f, 0.70f}, V3{0.02f, 0.06f, 0.30f}, wb);
        // seigaiha: rows of overlapping circles, lower rows in front
        float sh = 0.045f, sw = 0.10f, R = 0.056f;
        float yy = y + t * 0.004f;
        int row = (int)std::floor(yy / sh);
        float best = -1;
        for (int j = row + 2; j >= row - 1; j--) {
            float off = (j & 1) ? sw * 0.5f : 0.f, xc = std::round((x - off - t * 0.01f) / sw) * sw + off + t * 0.01f;
            float d = len(V2{x - xc, yy - j * sh});
            if (d < R) best = d;
        }
        if (best >= 0) {
            float ring = std::fabs(std::fmod(best / R * 4.f, 1.f) - 0.5f);
            float l = sstep(0.36f, 0.48f, ring);
            wc = mix(wc, mix(V3{0.80f, 0.88f, 0.95f}, V3{0.45f, 0.55f, 0.80f}, wb), l * 0.8f);
        }
        k.fill(y - wl, wc, 0.0025f);
    }
    // reeds at the sides
    for (int i = 0; i < 7; i++) {
        float rx = (i < 4 ? -0.56f + i * 0.035f : 0.46f + (i - 4) * 0.04f);
        float bend = 0.04f * std::sin(t * 1.5f + i) * (1 + 2 * s.gust);
        V2 a{rx, -0.85f}, c{rx + bend, -0.10f - 0.08f * (i % 3)};
        k.line(sdSeg(p, a, c), 0.005f, {0.15f, 0.30f, 0.12f});
        k.fill(ell(p, c + V2{0, 0.05f}, {0.012f, 0.05f}), {0.45f, 0.28f, 0.12f});
    }
    // lily pads
    auto pad = [&](V2 c, V2 r) {
        float d = ell(p, c, r);
        V2 q = p - c; float notch = std::max(-q.y * 0.f + std::fabs(q.x - q.y * 0.f) * 0 + 1.f, 0.f);
        (void)notch;
        float wedge = std::max(std::fabs(q.x) - std::max(0.f, -q.y) * 0.6f - 0.002f, q.y);  // notch toward the viewer
        k.fill(std::max(d, -wedge), {0.12f, 0.42f, 0.08f});
    };
    pad({-0.40f, -0.70f}, {0.12f, 0.03f});
    pad({0.38f, -0.33f}, {0.09f, 0.022f});
    pad(SEAT + V2{0, -0.005f}, {0.27f, 0.06f});
    pad({0.30f, -0.88f}, {0.16f, 0.04f});
    pad(LOTUS + V2{0, -0.02f}, {0.24f, 0.055f});
    // lotus flower
    float lb = s.t > LAND ? 0.02f * (float)std::exp(-(s.t - LAND) * 4) * (float)std::sin((s.t - LAND) * 20) : 0.f;
    for (int i = -2; i <= 2; i++) {
        V2 base = LOTUS + V2{0, -0.005f};
        V2 q = rot(p - base, i * 0.42f);
        k.fill(ell(q, {0, 0.08f + lb}, {0.045f, 0.095f}), mix(V3{0.95f, 0.55f, 0.65f}, V3{0.98f, 0.85f, 0.85f}, sstep(0.10f, 0.0f, q.y)));
    }
    // frog + umbrella
    frogDraw(k, s, p);
    // wind: curling white strokes
    if (s.gust > 0.01f) {
        for (int i = 0; i < 4; i++) {
            float y0 = -0.05f + 0.13f * i, x0 = -0.9f + (float)(t - GUST0) * (0.9f + 0.15f * i);
            float u = x - x0;
            if (u > -0.35f && u < 0) {
                float d = std::fabs(y - y0 - 0.02f * std::sin(u * 18.f)) - 0.0035f * sstep(-0.35f, -0.05f, u);
                k.c = mix(k.c, V3{0.97f, 0.95f, 0.9f}, cover(d) * s.gust);
            }
            V2 curl = V2{x0, y0 + 0.03f};
            float cd = std::fabs(len(p - curl) - 0.028f) - 0.003f;
            if ((p - curl).x > -0.01f || (p - curl).y > 0) k.c = mix(k.c, V3{0.97f, 0.95f, 0.9f}, cover(cd) * s.gust);
        }
    }
    // rain: diagonal strokes in a sheared frame
    if (s.rain > 0.01f) {
        V2 q = rot(p, 0.22f);
        float cw = 0.016f; int ix = (int)std::floor(q.x / cw);
        for (int o = 0; o <= 1; o++) {
            int c = ix + o;
            if (h2(c, 3) > 0.55f) continue;
            float cx = (c + 0.5f) * cw;
            float y0 = std::fmod(h2(c, 7) * 7.f - t * (1.9f + 0.4f * h2(c, 9)), 2.6f);
            if (y0 < -1.3f) y0 += 2.6f;
            float yy = q.y - y0 * 1.f;
            float seg = std::max(std::fabs(q.x - cx) - 0.0011f, std::fabs(yy) - 0.07f);
            float a = cover(seg) * s.rain;
            k.c = mix(k.c, y < -0.25f ? V3{0.75f, 0.85f, 0.95f} : V3{0.12f, 0.16f, 0.35f}, a * 0.7f);
        }
    }
    V3 c = k.c * fib;
    // print border (cartouche-free frame)
    float fr = std::max(std::fabs(x) - (A_ - 0.03f), std::fabs(y) - 0.97f);
    c = mix(c, V3{0.85f, 0.80f, 0.68f} * fib, cover(-fr));
    c = mix(c, INK, cover(std::fabs(fr) - 0.002f));
    return c * 1.6f;
}

int main(int argc, char** argv) { return runFrames(argc, argv, 1, 1, prep, pixel); }
