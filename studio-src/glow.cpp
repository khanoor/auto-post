// "Jugnu ki Roshni" - 20 s glowing-night reel: additive firefly light, trails, light falling on silhouettes.
#include "common.hpp"

#include "timeline2.hpp"
using namespace tl;
constexpr float A = 1080.f / 1920.f;
constexpr int N = 36;
const V2 HEART_C{0.0f, 0.30f};
const V3 FCOL{0.85f, 1.0f, 0.32f};
constexpr float JS = 0.165f;  // Jugnu scale

static float appearT(int i) { return (float)(EMERGE0 + (EMERGE1 - EMERGE0) * rnd(i, 11)); }

static V2 jugnuPos(double t) {
    V2 p;
    if (t < FLY_IN1) { double u = ease(FLY_IN0, FLY_IN1, t); p = {(float)(0.75 - 0.70 * u), (float)(-0.02 + 0.06 * std::sin(t * 5.0) * (1 - u))}; }
    else p = {0.05f, -0.02f};
    if (t > FLY_IN1) p.y += 0.018f * (float)std::sin(t * 4.2) * (float)(1 - ss(SAD0, SAD1, t));
    V2 leaf{0.05f, -0.215f};
    p = p + (leaf - p) * (float)ease(SAD0, SAD1, t);
    V2 hc = HEART_C - V2{0.045f, 0.03f};
    p = p + (hc - p) * (float)ease(RISE0, RISE1, t);
    if (t > RISE1) p.y += 0.012f * (float)std::sin((t - RISE1) * 3.0);
    return p;
}

static V2 fPos(int i, double t) {
    float t0 = appearT(i);
    float x0 = (float)(rnd(i, 12) * 1.9 - 0.95) * A, ph = (float)(rnd(i, 13) * 6.28), sp = 0.7f + 0.6f * (float)rnd(i, 14);
    // A: emerge and wander up
    double ta = std::max(0.0, t - t0);
    V2 pa{x0 + 0.05f * std::sin((float)ta * 1.3f * sp + ph), -0.72f + std::min(0.55f, (float)ta * 0.16f * sp) + 0.03f * std::sin((float)ta * 2.1f + ph)};
    // B: orbit round Jugnu
    V2 jc = jugnuPos(std::min(t, (double)ORBIT1));
    float r = 0.12f + 0.20f * (float)rnd(i, 15), ang = (float)(t * (0.9 + 0.5 * rnd(i, 16)) * (i % 2 ? 1 : -1)) + ph;
    V2 pb = jc + V2{std::cos(ang) * r, std::sin(ang) * r * 0.65f + 0.06f};
    // C: heart
    float th = (float)(2 * PI * (i + 0.5) / N);
    float hx = 16 * std::pow(std::sin(th), 3.f), hy = 13 * std::cos(th) - 5 * std::cos(2 * th) - 2 * std::cos(3 * th) - std::cos(4 * th);
    float pulse = (float)(1 + 0.05 * std::sin((t - PULSE) * 2 * PI * 1.1) * ss(PULSE, PULSE + .5, t) + 0.10 * std::exp(-std::pow((t - BIGPULSE) * 4, 2)));
    V2 pc = HEART_C + V2{hx, hy + 2.f} * (0.30f / 16.f * pulse);
    pc = pc + V2{0.006f * std::sin((float)t * 3 + ph), 0.006f * std::cos((float)t * 2.6f + ph)};
    double stagger = 0.4 * rnd(i, 17);
    V2 p = pa + (pb - pa) * (float)ease(ORBIT0 - 0.6 + stagger, ORBIT0 + 0.6 + stagger, t);
    p = p + (pc - p) * (float)ease(HEART0 + stagger, HEART1 - 0.4 + stagger * 0.5, t);
    return p;
}
static float fBright(int i, double t) {
    float t0 = appearT(i);
    float on = (float)ss(t0, t0 + 0.5, t);
    float blink = 0.55f + 0.45f * std::sin((float)t * (2.f + 2.f * (float)rnd(i, 18)) + (float)rnd(i, 19) * 6.f);
    float heart = (float)ss(HEART0, HEART1, t);
    blink = mixf(blink, 0.9f + 0.1f * std::sin((float)t * 6 + i), heart);
    return on * blink * (1 + 0.8f * (float)std::exp(-std::pow((t - BIGPULSE) * 4, 2)));
}

struct Pt { V2 p; float b, core; };
struct St {
    double t;
    std::vector<Pt> pts;      // cores incl. trails
    std::vector<Pt> lights;   // light sources (heads only, incl. Jugnu)
    V2 j; float jTail, jFace, wing, sad, happy, blinkEye, flash; V2 look; bool sitting;
    V2 first; float firstB;
};

static St prep(int f) {
    St s; double t = f / 24.0; s.t = t;
    for (int i = 0; i < N; i++) {
        if (t < appearT(i)) continue;
        for (int k = 0; k < 7; k++) {
            double tk = t - k * 0.045;
            if (tk < appearT(i)) break;
            float b = fBright(i, tk) * std::pow(0.62f, (float)k);
            s.pts.push_back({fPos(i, tk), b, k == 0 ? 0.0075f : 0.0055f});
        }
        s.lights.push_back({fPos(i, t), fBright(i, t), 0});
    }
    // the first distant firefly (it becomes firefly 0's early cameo)
    s.firstB = (float)(std::exp(-std::pow((t - FIRST) * 5, 2)) + 0.8 * std::exp(-std::pow((t - FIRST - 0.45) * 5, 2))) * (t < EMERGE0 + .5 ? 1.f : 0.f);
    s.first = {0.30f, 0.32f};
    if (s.firstB > 0.01f) { s.pts.push_back({s.first, s.firstB, 0.008f}); s.lights.push_back({s.first, s.firstB, 0}); }

    s.j = jugnuPos(t);
    // Jugnu's tail: dim, three failed sputters, then ignition
    float tail = 0.10f;
    for (double tr : {TRY1, TRY2, TRY3}) {
        double x = t - tr;
        if (x > 0 && x < 0.55) tail += (float)(0.55 * std::sin(x / 0.55 * PI) * (0.6 + 0.4 * std::sin(x * 90)));
    }
    float ign = (float)ss(IGNITE, IGNITE + 0.35, t);
    tail = mixf(tail, 2.2f + 0.3f * (float)std::sin(t * 5), ign);
    tail *= 1 + 0.9f * (float)std::exp(-std::pow((t - BIGPULSE) * 4, 2));
    s.jTail = tail;
    s.flash = (float)(t > IGNITE ? std::exp(-(t - IGNITE) * 2.5) : 0);
    s.lights.push_back({s.j + V2{0.08f, -0.013f}, tail, 0});
    s.sitting = t > SAD1 - 0.15 && t < RISE0;
    s.wing = s.sitting ? 0.f : (float)std::fabs(std::sin(t * 38));
    s.sad = (float)(ss(TRY3 + 0.4, SAD0 + 0.3, t) * (1 - ss(ORBIT0 - 0.4, ORBIT0 + 0.2, t)));
    s.happy = (float)(ss(IGNITE + 0.1, IGNITE + 0.4, t));
    auto blink = [&](double b) { double x = std::fabs(t - b) / 0.08; return x < 1 ? x : 1.0; };
    s.blinkEye = (float)std::min({blink(1.6), blink(5.6), blink(9.0), blink(15.2), blink(19.2)});
    s.look = {-0.4f, 0.1f};
    if (t > TRY1 - .3 && t < SAD0) s.look = {-0.6f, -0.5f};  // looking back at its tail
    if (t > FIRST - .2 && t < EMERGE0 + .6) s.look = {0.6f, 0.6f};
    if (t > EMERGE0 + .6 && t < ORBIT0) s.look = {0.2f * (float)std::sin(t * 2.5), -0.3f};
    if (t > ORBIT0 && t < IGNITE) s.look = {0.7f * (float)std::sin(t * 3.4), 0.2f};
    if (t > IGNITE) s.look = {0.0f, -0.05f};
    return s;
}

static inline float cover(float d, float soft = 1.f) { return clampf(0.5f - d * (1920.f / 2.f) / soft, 0, 1); }

static float treeline(float x) { return -0.20f + 0.05f * std::sin(x * 7.f + 1) + 0.03f * std::sin(x * 17.f) + 0.015f * std::sin(x * 41.f); }
static float grassTop(float x) {
    float a = std::fabs(std::fmod(x * 26.f + 100.f, 1.f) * 2 - 1), b = std::fabs(std::fmod(x * 41.f + 100.3f, 1.f) * 2 - 1);
    return -0.66f + 0.085f * std::pow(1 - a, 3.f) + 0.06f * std::pow(1 - b, 3.f) + 0.02f * std::sin(x * 9.f);
}
static float bigTree(V2 p, float cx, float s) {
    V2 q = (p - V2{cx, 0}) * (1 / s);
    float trunk = sdBox(q - V2{0, -0.25f}, {0.05f, 0.45f});
    float can = std::min({sdCircle(q - V2{0, 0.30f}, 0.30f), sdCircle(q - V2{-0.2f, 0.12f}, 0.22f), sdCircle(q - V2{0.22f, 0.15f}, 0.22f), sdCircle(q - V2{0.05f, 0.55f}, 0.2f)});
    return std::min(trunk, can) * s;
}

static V3 pixel(const St& s, float x, float y) {
    V2 p{x, y};
    float t = (float)s.t;
    // light field (soft inverse-square) used both for halos and for lighting the silhouettes
    float L = 0;
    for (auto& l : s.lights) { V2 d = p - l.p; L += l.b * 0.0012f / (dot(d, d) + 0.0012f); }
    L = L / (1 + 0.35f * L);  // soft knee so a crowd does not wash the frame out
    float jd2 = sq(x - s.j.x - 0.08f) + sq(y - s.j.y + 0.013f);
    float jl = s.jTail * 0.006f / (jd2 + 0.006f);

    // sky + stars + moon
    float sy = clampf(y * 0.6f + 0.4f, 0, 1);
    V3 c = mix(V3{0.035f, 0.05f, 0.11f}, V3{0.006f, 0.009f, 0.03f}, sy);
    {
        V2 g = p * 46.f; int gx = (int)std::floor(g.x), gy = (int)std::floor(g.y);
        float r = h2(gx, gy);
        if (r > 0.91f && y > -0.1f) {
            V2 sp{gx + 0.2f + 0.6f * h2(gx + 7, gy), gy + 0.2f + 0.6f * h2(gx, gy + 7)};
            float d = len(g - sp), tw = 0.6f + 0.4f * std::sin(t * (1.5f + 3 * h2(gx, gy + 3)) + 6 * r);
            c = c + V3{0.9f, 0.9f, 1.1f} * (std::exp(-d * d * 30.f) * tw * (r - 0.91f) * 22.f);
        }
        V2 mc{0.16f, 0.80f};
        float md = len(p - mc);
        c = c + V3{0.25f, 0.28f, 0.45f} * (0.012f / (md * md + 0.012f)) * 0.35f;
        float moon = cover(md - 0.075f);
        float crater = 0.92f + 0.08f * noise(p * 60.f);
        c = mix(c, V3{1.6f, 1.55f, 1.35f} * crater, moon);
        // crescent shadow
        c = mix(c, V3{0.03f, 0.04f, 0.09f}, moon * cover(len(p - mc - V2{0.032f, 0.02f}) - 0.07f));
    }
    // mist band
    c = c + V3{0.05f, 0.07f, 0.12f} * (std::exp(-sq((y + 0.18f) * 7.f)) * (0.6f + 0.4f * noise(V2{x * 4 + t * 0.05f, y * 9})));
    // silhouettes lit by fireflies
    V3 alb{0.10f, 0.22f, 0.10f};
    auto sil = [&](float d, float amb) {
        float a = cover(d);
        if (a <= 0) return;
        V3 lit = V3{0.012f, 0.018f, 0.03f} * amb + (alb * (L * 0.5f) + V3{0.25f, 0.24f, 0.08f} * (jl * 0.6f)) * (FCOL * 1.f);
        float rim = sstep(-0.012f, 0.f, d) * 0.6f;  // edges catch more light
        lit = lit + (FCOL * (L + jl) * 0.12f) * rim;
        c = mix(c, lit, a);
    };
    sil((y - treeline(x)) * 0.9f, 1.2f);
    sil(bigTree(p - V2{0, -0.12f}, -0.66f, 0.85f), 0.8f);
    sil(bigTree(p - V2{0, -0.18f}, 0.70f, 0.75f), 0.8f);
    // the plant Jugnu sits on: stem + a leaf pointing right
    {
        float stem = sdSeg(p, {0.07f, -0.75f}, {0.045f, -0.40f}) - 0.006f;
        stem = std::min(stem, sdSeg(p, {0.045f, -0.40f}, {0.03f, -0.30f}) - 0.005f);
        V2 lq = rot(p - V2{0.03f, -0.30f}, -0.25f);
        // vesica leaf from the stem tip outwards
        float leaf = std::max(sdCircle(lq - V2{0.07f, -0.07f}, 0.10f), sdCircle(lq - V2{0.07f, 0.07f}, 0.10f));
        float d = std::min(stem, leaf);
        float a = cover(d);
        if (a > 0) {
            V3 g = V3{0.03f, 0.08f, 0.03f} + V3{0.22f, 0.45f, 0.12f} * (L * 0.5f + jl * 1.1f);
            float vein = cover(std::fabs(lq.y) - 0.0015f) * sstep(0.0f, 0.02f, lq.x) * 0.35f;
            c = mix(c, g * (1 + vein), a);
        }
    }
    sil((y - grassTop(x)) * 0.8f, 0.7f);

    // firefly cores + trails
    V3 glow{0, 0, 0};
    for (auto& q : s.pts) {
        V2 d = p - q.p; float d2 = dot(d, d);
        if (d2 > 0.0025f) continue;
        glow = glow + V3{1.2f, 1.25f, 0.8f} * (q.b * 3.f * std::exp(-d2 / (q.core * q.core)));
        glow = glow + FCOL * (q.b * 0.6f * std::exp(-d2 / (q.core * q.core * 9.f)));
    }
    // halo from the light field
    glow = glow + FCOL * (L * 0.16f);

    // Jugnu
    {
        V2 q = (p - s.j) * (1 / JS);
        q.x = -q.x;  // faces left
        if (std::fabs(q.x) < 1.6f && std::fabs(q.y) < 1.6f) {
            V3 dark{0.08f, 0.05f, 0.09f};
            V3 lightOn = FCOL * (0.12f * L + 0.10f * s.jTail) + V3{0.02f, 0.02f, 0.04f};
            auto paint = [&](float d, V3 col) { c = mix(c, col, cover(d * JS)); };
            // wings (behind), translucent
            for (int w = 0; w < 2; w++) {
                float lift = s.sitting ? 0.15f : 0.35f + 0.9f * s.wing;
                V2 wc{-0.05f + w * 0.18f, 0.32f + 0.1f * lift};
                V2 wq = rot(q - wc, 0.5f - w * 0.25f - 0.6f * lift * (s.sitting ? 0.f : 1.f));
                float wd = len(V2{wq.x / 0.42f, wq.y / 0.17f}) - 1.f;
                float a = cover(wd * 0.17f * JS) * 0.45f;
                c = mix(c, V3{0.55f, 0.65f, 0.9f} * (0.25f + 0.5f * (L + jl)), a);
            }
            // tail (glowing abdomen)
            V2 tq = rot(q - V2{-0.48f, -0.08f}, 0.25f);
            float td = len(V2{tq.x / 0.42f, tq.y / 0.30f}) - 1.f;
            float tdi = td * 0.30f;
            V3 tcol = mix(V3{0.35f, 0.32f, 0.15f}, V3{2.4f, 2.6f, 0.9f}, clampf(s.jTail / 1.5f, 0, 1)) * (0.6f + 0.4f * clampf(s.jTail, 0, 1.5f));
            tcol = tcol * (0.9f + 0.1f * std::sin(q.x * 40));  // segment stripes
            paint(tdi, tcol);
            // body + head
            float body = len(V2{(q.x + 0.02f) / 0.30f, (q.y - 0.02f) / 0.24f}) - 1.f;
            paint(body * 0.24f, dark + lightOn * 0.35f);
            V2 hc{0.36f, 0.12f};
            float head = sdCircle(q - hc, 0.30f);
            paint(head, V3{0.22f, 0.13f, 0.20f} + lightOn * 0.4f);
            // antennae
            float ant = std::min(sdSeg(q, hc + V2{0.05f, 0.27f}, hc + V2{0.12f, 0.62f}), sdSeg(q, hc + V2{0.16f, 0.24f}, hc + V2{0.32f, 0.55f})) - 0.025f;
            ant = std::min({ant, sdCircle(q - hc - V2{0.12f, 0.62f}, 0.06f), sdCircle(q - hc - V2{0.32f, 0.55f}, 0.06f)});
            paint(ant, V3{0.2f, 0.12f, 0.18f} + lightOn * 0.4f);
            // eyes
            for (int e = 0; e < 2; e++) {
                V2 ec = hc + V2{-0.02f + 0.17f * e, 0.05f};
                V2 eq = q - ec;
                float open = std::max(s.blinkEye, 0.06f);
                if (s.happy > 0.5f && std::fmod(t, 4.f) > 3.f) open = 0.06f;
                if (open < 0.1f) {  // closed: happy arc
                    float arc = std::max(std::fabs(sdCircle(eq + V2{0, 0.03f}, 0.07f)) - 0.018f, -eq.y + 0.005f);
                    paint(arc, V3{0.02f, 0.01f, 0.02f});
                    continue;
                }
                float ew = len(V2{eq.x / 0.095f, eq.y / (0.11f * open)}) - 1.f;
                ew *= 0.095f;
                // sad droop: upper lid cuts the eye white
                float lid = -(eq.y - 0.11f * open + 0.06f * s.sad + (e ? 1 : -1) * eq.x * 0.4f * s.sad);
                float white = std::max(ew, -lid);
                paint(white, V3{1.3f, 1.3f, 1.35f} * (0.6f + 0.4f * clampf(L + jl + 0.3f, 0, 1.5f)));
                V2 pq = eq - V2{-s.look.x, s.look.y} * 0.035f;
                float pu = std::max(sdCircle(pq, 0.055f), white);
                paint(pu, V3{0.02f, 0.01f, 0.03f});
                paint(std::max(sdCircle(pq - V2{0.02f, 0.025f}, 0.018f), white), V3{1.6f, 1.6f, 1.6f});
            }
            // mouth
            V2 mq = q - hc - V2{0.12f, -0.14f};
            float mouth = s.sad > 0.5f ? std::max(std::fabs(sdCircle(mq - V2{0, -0.07f}, 0.07f)) - 0.014f, mq.y + 0.05f)
                                       : std::max(std::fabs(sdCircle(mq - V2{0, 0.05f}, 0.07f)) - 0.014f, mq.y - 0.03f);
            paint(mouth, V3{0.6f, 0.15f, 0.2f});
            // cheek blush
            c = c + V3{0.25f, 0.05f, 0.08f} * (std::exp(-dot(q - hc - V2{0.25f, -0.10f}, q - hc - V2{0.25f, -0.10f}) * 300.f) * (0.5f + s.happy));
        }
    }
    // Jugnu's own tail glow + ignition ring
    glow = glow + FCOL * (jl * 0.30f * sstep(0.0004f, 0.006f, jd2) + jl * 0.05f);
    if (s.flash > 0.01f) {
        float rr = (float)(t - IGNITE) * 0.9f;
        float ring = std::exp(-sq((std::sqrt(jd2) - rr) * 40.f)) * s.flash;
        glow = glow + V3{1.2f, 1.3f, 0.6f} * (ring * 1.0f) + FCOL * (s.flash * 0.6f * 0.02f / (jd2 + 0.02f));
    }
    c = c + glow;
    float vig = 1 - 0.25f * (x * x * 1.5f + y * y * 0.3f);
    return c * (1.6f * vig);
}

int main(int argc, char** argv) { return runFrames(argc, argv, 1, 1, prep, pixel); }
