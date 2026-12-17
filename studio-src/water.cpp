// "Barfila Dost" - 20 s watercolour storybook reel: transparent washes on cold-press paper, pigment pooling
// at wobbly edges, granulation, loose pen lines, white gouache snow.
#include "common.hpp"
#include "timeline6.hpp"
using namespace tl;

const V2 SM{-0.17f, 0.f};          // snowman x
const V2 TREE{0.30f, -0.46f};      // tree base
const V2 MOONC{-0.24f, 0.66f};
const V3 PEN{0.22f, 0.17f, 0.20f};

struct St {
    double t;
    V2 hat; float hatAng, hatOn, hatSquash;
    V2 robin; float flap, robinFace;
    float sad, point, wave, decor, star, windows, sleighU, scarf;
};

static V2 hatRest() { return SM + V2{0.0f, -0.115f}; }
constexpr float RS = 1.7f;  // robin scale

static St prep(int f) {
    St s{}; double t = f / 24.0; s.t = t;
    // hat: blown away by the gust, carried back by the robin
    s.hatOn = 1; s.hatAng = 0; s.hat = hatRest();
    V2 robinStart{0.75f, 0.45f};
    if (t > GUST && t < ROBIN_IN) {
        double u = (t - GUST) / (HAT_GONE - GUST);
        s.hat = hatRest() + V2{(float)(0.9 * u * u + 0.1 * u), (float)(0.45 * u - 0.1 * u * u)};
        s.hatAng = (float)(-4 * u);
    }
    // robin path: flies in carrying the hat, perches, decorates the tree, comes back to the hat
    V2 perch = hatRest() + V2{0.02f, 0.183f + 0.03f * RS};
    V2 r = robinStart;
    if (t < ROBIN_IN) r = {0.9f, 0.5f};
    else if (t < HAT_BACK) {
        double u = ease(ROBIN_IN, HAT_BACK, t);
        V2 above = hatRest() + V2{0, 0.183f + 0.05f * RS};
        r = robinStart + (above - robinStart) * (float)u + V2{0, (float)(0.06 * std::sin(u * PI * 3))};
        s.hat = r - V2{0, 0.183f + 0.05f * RS};
        s.hatAng = (float)(0.25 * std::sin(t * 6));
    } else if (t < DECOR0) {
        double u = ss(HAT_BACK, HAT_BACK + 0.4, t);
        V2 ab = hatRest() + V2{0, 0.183f + 0.05f * RS}; r = ab + (perch - ab) * (float)u;
    } else if (t < STAR) {
        double u = (t - DECOR0) / (STAR - DECOR0);
        // spiral up around the tree
        float ang = (float)(u * 2.6 * 2 * PI), h = (float)(0.05 + 0.52 * u), rad = (float)(0.20 - 0.17 * u);
        V2 sp = TREE + V2{rad * std::cos(ang), h + 0.05f * std::sin(ang)};
        double into = ss(DECOR0, DECOR0 + 0.6, t);
        r = perch + (sp - perch) * (float)into;
    } else {
        V2 top = TREE + V2{0, 0.66f};
        double u = ease(STAR + 0.4, STAR + 1.6, t);
        r = top + (perch - top) * (float)u + V2{0, (float)(0.1 * std::sin(u * PI))};
    }
    s.robin = r;
    bool perched = (t > HAT_BACK + 0.4 && t < DECOR0) || t > STAR + 1.6;
    s.flap = perched ? 0.f : (float)std::sin(t * 30);
    s.robinFace = (t > ROBIN_IN && t < HAT_BACK) ? -1.f : 1.f;
    if (t > DECOR0 && t < STAR) s.robinFace = std::cos((float)((t - DECOR0) / (STAR - DECOR0) * 2.6 * 2 * PI)) > 0 ? 1.f : -1.f;
    if (t > HAT_BACK && t < HAT_BACK + 0.35) s.hatSquash = (float)(std::sin((t - HAT_BACK) / 0.35 * PI) * 0.25);
    s.sad = (float)(ss(SAD - 0.2, SAD + 0.2, t) * (1 - ss(HAT_BACK, HAT_BACK + 0.2, t)));
    s.point = (float)(ss(POINT0, POINT0 + 0.4, t) * (1 - ss(POINT1, POINT1 + 0.4, t)));
    s.wave = t > WAVE0 ? (float)(ss(WAVE0, WAVE0 + 0.3, t)) : 0.f;
    s.decor = (float)ss(DECOR0, DECOR1, t);
    s.star = (float)spring(STAR, 0.6, t);
    s.windows = (float)ss(WINDOWS0, WINDOWS0 + 1.5, t);
    s.sleighU = (float)((t - SLEIGH0) / (SLEIGH1 - SLEIGH0));
    s.scarf = (float)(std::sin(t * 3) * 0.5 + (t > GUST && t < HAT_GONE + .4 ? 1.5 * std::sin((t - GUST) / 1.4 * PI) : 0));
    return s;
}

struct WC {
    V3 c; V2 p; float gran, tooth;
    // transparent wash: pigment pools at the (noise-warped) edge, granulates in the paper tooth
    void wash(float d, V3 col, float dens = 0.85f, int seed = 0, float wobble = 0.010f) {
        float dw = d + wobble * (fbm(p * 7.f + V2{seed * 3.7f, seed * 1.3f}, 3) - 0.5f) * 2.f;
        if (dw > 0.004f) return;
        float a = sstep(0.003f, -0.003f, dw);
        float edge = dw < 0 ? std::exp(dw / 0.010f) : 1.f;
        float amt = a * dens * (0.72f + 0.45f * edge) * (0.82f + 0.36f * gran);
        amt = clampf(amt, 0, 1);
        c = c * mix(V3{1, 1, 1}, col, amt);
    }
    void pen(float d, float w = 0.0018f) {
        float br = sstep(0.25f, 0.45f, noise(p * 60.f));  // the pen skips here and there
        float a = sstep(0.0012f, -0.0012f, std::fabs(d) - w * (0.6f + 0.6f * br));
        c = mix(c, PEN, a * 0.85f);
    }
    void gouache(float d, V3 col = {0.99f, 0.99f, 1.0f}, float o = 0.95f) { c = mix(c, col, sstep(0.002f, -0.002f, d) * o); }
    void glow(V2 at, float r, V3 col, float k) { V2 dd = p - at; c = c + col * (k * r * r / (dot(dd, dd) + r * r)); }
};
static float el(V2 q, V2 c, V2 r) { V2 d = q - c; return (len(V2{d.x / r.x, d.y / r.y}) - 1) * std::min(r.x, r.y); }

static void robinDraw(WC& w, const St& s) {
    V2 q = (w.p - s.robin) * (1 / RS);
    q.x *= s.robinFace;
    if (std::fabs(q.x) > 0.09f || std::fabs(q.y) > 0.09f) return;
    float body = el(q, {0, 0}, {0.040f, 0.030f});
    float tail = sdPoly((V2[]){{-0.03f, 0.005f}, {-0.07f, 0.02f}, {-0.065f, -0.005f}}, 3, q);
    float head = len(q - V2{0.030f, 0.020f}) - 0.020f;
    w.wash(RS * std::min({body, tail, head}), {0.55f, 0.40f, 0.30f}, 0.9f, 31, 0.003f);
    w.wash(RS * el(q, {0.018f, -0.002f}, {0.022f, 0.02f}), {0.95f, 0.40f, 0.20f}, 0.9f, 32, 0.003f);  // red breast
    w.pen(RS * std::min({body, head}), 0.0012f);
    w.c = mix(w.c, PEN, sstep(0.002f, -0.002f, RS * (len(q - V2{0.036f, 0.026f}) - 0.004f)));
    V2 bk[3] = {{0.048f, 0.024f}, {0.064f, 0.018f}, {0.048f, 0.014f}};
    w.wash(RS * sdPoly(bk, 3, q), {0.95f, 0.75f, 0.3f}, 1.f, 33, 0.f);
    // wing
    V2 wq = rot(q - V2{-0.005f, 0.012f}, 0.6f * s.flap);
    float wing = el(wq, {-0.01f, 0.01f + 0.012f * std::fabs(s.flap)}, {0.028f, 0.012f});
    w.wash(RS * wing, {0.45f, 0.32f, 0.25f}, 0.9f, 34, 0.002f);
    w.pen(RS * wing, 0.001f);
}

static void hatDraw(WC& w, const St& s) {
    V2 q = rot(w.p - s.hat, -s.hatAng);
    q.y /= (1 - s.hatSquash); q.x /= (1 + s.hatSquash * 0.5f);
    if (std::fabs(q.x) > 0.15f || q.y < -0.05f || q.y > 0.2f) return;
    float brim = sdBox(q - V2{0, 0.085f}, {0.075f, 0.010f});
    float crown = sdBox(q - V2{0, 0.135f}, {0.048f, 0.048f});
    float h = std::min(brim, crown);
    w.wash(h, {0.20f, 0.20f, 0.28f}, 0.95f, 21, 0.004f);
    w.wash(sdBox(q - V2{0, 0.105f}, {0.049f, 0.010f}), {0.85f, 0.15f, 0.15f}, 0.9f, 22, 0.002f);  // red band
    w.pen(h);
}

static V3 pixel(const St& s, float x, float y) {
    float t = (float)s.t;
    V2 p{x, y};
    WC w; w.p = p;
    w.gran = noise(p * 260.f); w.tooth = noise(p * 90.f);
    w.c = V3{0.99f, 0.975f, 0.95f} * (0.96f + 0.04f * w.tooth);  // cold-press paper
    // sky: graded wash with a soft bloom, leaving the moon as bare paper
    {
        float g = sstep(-0.15f, 0.95f, y);
        V3 sky = mix(V3{0.70f, 0.75f, 0.90f}, V3{0.18f, 0.25f, 0.55f}, g);
        float bloom = fbm(p * 2.5f + V2{0.3f, 0.7f}, 3);
        sky = mix(sky, sky * V3{0.9f, 0.85f, 1.0f}, sstep(0.45f, 0.7f, bloom));
        float moon = len(p - MOONC) - 0.095f;
        float halo = sstep(0.0f, 0.18f, len(p - MOONC) - 0.095f);
        float d = std::max(-0.2f + 0 * y, -moon);  // whole sky minus the moon
        sky = mix(V3{0.85f, 0.88f, 0.96f}, sky, halo);
        w.wash(std::max(y + 0.10f - 0.3f, -0.f) * 0 + std::max(-(y + 0.10f), -moon) , sky, 0.9f, 1, 0.02f);
        (void)d;
        w.wash(moon + 0.004f, {1.0f, 0.95f, 0.78f}, 0.5f, 2, 0.004f);
        // sleigh silhouette crossing in front of the moon
        if (s.sleighU > 0 && s.sleighU < 1) {
            V2 o{-0.75f + 1.5f * s.sleighU, 0.62f + 0.10f * std::sin(s.sleighU * 3.1f)};
            V2 q = (p - o) * (1 / 0.10f);
            if (std::fabs(q.x) < 3.5f && std::fabs(q.y) < 1.2f) {
                float sl = std::min({sdBox(q - V2{-0.5f, -0.05f}, {0.42f, 0.16f}), sdSeg(q, {-0.95f, -0.28f}, {0.0f, -0.28f}) - 0.03f,
                                     len(q - V2{-0.62f, 0.22f}) - 0.18f, len(q - V2{-0.62f, 0.44f}) - 0.10f, len(q - V2{-0.25f, 0.18f}) - 0.18f});
                for (int i = 0; i < 2; i++) {
                    V2 rq = q - V2{0.55f + 0.95f * i, 0.05f};
                    float leg = 0.06f * std::sin(t * 12 + i);
                    float deer = std::min({el(rq, {0, 0}, {0.30f, 0.11f}), sdSeg(rq, {0.25f, 0.05f}, {0.38f, 0.28f}) - 0.05f, len(rq - V2{0.42f, 0.32f}) - 0.08f,
                                           sdSeg(rq, {-0.2f, -0.05f}, {-0.22f + leg, -0.30f}) - 0.025f, sdSeg(rq, {0.2f, -0.05f}, {0.22f - leg, -0.30f}) - 0.025f,
                                           sdSeg(rq, {0.40f, 0.38f}, {0.32f, 0.58f}) - 0.015f, sdSeg(rq, {0.44f, 0.38f}, {0.52f, 0.58f}) - 0.015f});
                    sl = std::min({sl, deer, sdSeg(q, {0.55f + 0.95f * i - 0.3f, 0.0f}, {0.55f + 0.95f * i - 0.75f, 0.0f}) - 0.015f});
                }
                w.wash(sl * 0.10f, {0.12f, 0.12f, 0.22f}, 0.95f, 40, 0.001f);
            }
        }
    }
    // far snowy hills: bare paper with a violet shadow wash under the ridge
    float ridge = -0.06f + 0.06f * std::sin(x * 4.f + 0.8f) + 0.025f * std::sin(x * 11.f);
    w.wash(y - ridge, {0.78f, 0.80f, 0.92f}, 0.55f, 3, 0.006f);
    w.wash(std::max(y - ridge, -(y - ridge + 0.05f)), {0.70f, 0.72f, 0.88f}, 0.5f, 4, 0.006f);
    // village on the hill
    for (int i = 0; i < 3; i++) {
        V2 hc{0.02f + 0.17f * i, ridge * 0 + (-0.02f + 0.06f * std::sin((0.02f + 0.17f * i) * 4.f + 0.8f) + 0.025f * std::sin((0.02f + 0.17f * i) * 11.f)) - 0.035f};
        V2 q = p - hc;
        float wall = sdBox(q, {0.045f, 0.032f});
        V2 roof[3] = {{-0.058f, 0.030f}, {0.058f, 0.030f}, {0, 0.075f}};
        float rf = sdPoly(roof, 3, q);
        w.wash(wall, i == 1 ? V3{0.85f, 0.55f, 0.45f} : V3{0.90f, 0.75f, 0.55f}, 0.8f, 5 + i, 0.003f);
        w.wash(rf, {0.75f, 0.78f, 0.92f}, 0.45f, 8 + i, 0.003f);  // snow on the roof: a pale shadow wash
        w.pen(std::min(wall, rf), 0.0012f);
        float win = sdBox(q - V2{0.012f * (i - 1), -0.002f}, {0.011f, 0.012f});
        float lit = clampf(s.windows * 3.f - i, 0, 1);
        w.wash(win, mix(V3{0.35f, 0.35f, 0.5f}, V3{1.0f, 0.80f, 0.35f}, lit), 0.95f, 12 + i, 0.f);
        if (lit > 0) w.glow(hc + V2{0.012f * (i - 1), 0}, 0.02f, V3{0.5f, 0.35f, 0.1f}, lit * 0.6f);
    }
    // ground snow: soft blue shadow washes
    float gy = -0.36f + 0.02f * std::sin(x * 6.f);
    w.wash(std::max(y - gy, -(y - gy + 0.08f)), {0.80f, 0.84f, 0.95f}, 0.5f, 14, 0.012f);
    w.wash(el(p, SM + V2{0.06f, -0.66f}, {0.24f, 0.035f}), {0.70f, 0.74f, 0.90f}, 0.6f, 15, 0.008f);
    w.wash(el(p, TREE + V2{0.04f, -0.01f}, {0.22f, 0.03f}), {0.70f, 0.74f, 0.90f}, 0.6f, 16, 0.008f);
    // pine tree: three stacked washes, snow tips left as paper
    {
        V2 q = p - TREE;
        if (std::fabs(q.x) < 0.3f && q.y > -0.05f && q.y < 0.85f) {
            w.wash(sdBox(q - V2{0, 0.03f}, {0.022f, 0.05f}), {0.55f, 0.35f, 0.25f}, 0.9f, 17, 0.003f);
            float tree = 1e9f;
            for (int i = 0; i < 3; i++) {
                float b = 0.06f + i * 0.17f, hw = 0.20f - i * 0.05f, top = b + 0.26f - i * 0.02f;
                V2 tri[3] = {{-hw, b}, {hw, b}, {0, top}};
                float d = sdPoly(tri, 3, q);
                tree = std::min(tree, d);
                w.wash(d, {0.18f + 0.05f * i, 0.42f + 0.04f * i, 0.30f}, 0.9f, 18 + i, 0.005f);
                // snow along the bottom edge of each tier: gouache
                float sn = std::max(d, q.y - b - 0.022f - 0.008f * std::sin(q.x * 60.f));
                w.gouache(sn, {0.97f, 0.98f, 1.0f}, 0.85f);
            }
            w.pen(tree, 0.0014f);
            // garland of lights: a spiral wound on as the robin flies
            for (int k = 0; k < 26; k++) {
                float u = k / 26.f;
                if (u > s.decor) break;
                float h = 0.08f + 0.56f * u, ang = u * 2.6f * 6.283f, hw = (0.20f - 0.16f * u);
                V2 at{hw * std::cos(ang) * 0.95f, h + 0.02f * std::sin(ang)};
                if (std::sin(ang) > 0.3f) continue;  // behind the tree
                V3 cc = (k % 3 == 0) ? V3{1.0f, 0.3f, 0.3f} : (k % 3 == 1) ? V3{1.0f, 0.85f, 0.3f} : V3{0.4f, 0.7f, 1.0f};
                float tw = 0.7f + 0.3f * std::sin(t * 5 + k * 1.7f);
                w.gouache(len(q - at) - 0.010f, cc, 0.95f);
                w.glow(TREE + at, 0.014f, cc * 0.35f, tw * (0.5f + 0.5f * (float)ss(STAR, STAR + 0.5, s.t)));
            }
            // baubles
            const V2 BB[6] = {{-0.10f, 0.12f}, {0.08f, 0.20f}, {-0.05f, 0.30f}, {0.07f, 0.38f}, {-0.04f, 0.48f}, {0.03f, 0.57f}};
            const V3 BC[6] = {{0.85f, 0.15f, 0.2f}, {0.2f, 0.4f, 0.85f}, {0.95f, 0.75f, 0.2f}, {0.8f, 0.2f, 0.6f}, {0.2f, 0.65f, 0.4f}, {0.95f, 0.45f, 0.15f}};
            for (int i = 0; i < 6; i++) {
                float pop = clampf((s.decor * 6.f - i) * 3.f, 0, 1);
                if (pop <= 0) continue;
                float d = len(q - BB[i]) - 0.022f * pop;
                w.wash(d, BC[i], 0.95f, 50 + i, 0.002f);
                w.pen(d, 0.001f);
                w.gouache(len(q - BB[i] - V2{-0.007f, 0.007f}) - 0.005f * pop);
            }
            // star on top
            if (s.star > 0.01f) {
                V2 sq = (q - V2{0, 0.66f}) * (1 / std::max(0.05f, s.star));
                float a = std::atan2(sq.y, sq.x) - (float)PI / 2, k5 = (float)(2 * PI / 5);
                a = std::fmod(a + 100 * k5, k5) - k5 / 2;
                float rr = 0.045f * (0.5f + 0.5f * std::pow(std::fabs(std::cos(a * 2.5f)), 5.f));
                float d = (len(sq) - rr) * std::max(0.05f, s.star);
                w.wash(d, {1.0f, 0.82f, 0.25f}, 1.f, 60, 0.002f);
                w.pen(d, 0.0012f);
            }
        }
        if (s.star > 0.01f) w.glow(TREE + V2{0, 0.66f}, 0.05f, V3{0.6f, 0.45f, 0.1f}, clampf(s.star, 0, 1.2f) * (0.8f + 0.2f * std::sin(t * 3)));
    }
    // snowman
    {
        V2 q = p - SM;
        if (std::fabs(q.x) < 0.36f && q.y > -0.72f && q.y < 0.32f) {
            float b0 = len(q - V2{0, -0.52f}) - 0.155f, b1 = len(q - V2{0, -0.28f}) - 0.112f, b2 = len(q - V2{0, -0.10f}) - 0.085f;
            float body = std::min({b0, b1, b2});
            // arms (behind the body): right arm points to the tree, left arm waves at the end
            float ra = mixf(-0.5f, 0.35f, s.point), la = (float)(2.5f + 0.35f * s.wave * std::sin(t * 9));
            V2 rs{0.09f, -0.26f}, ls{-0.09f, -0.26f};
            V2 re = rs + V2{std::cos(ra), std::sin(ra)} * 0.18f, le = ls + V2{std::cos(la), std::sin(la)} * 0.18f;
            float arms = std::min({sdSeg(q, rs, re), sdSeg(q, ls, le), sdSeg(q, re - (re - rs) * 0.3f, re - (re - rs) * 0.3f + rot((re - rs) * 0.35f, 0.7f)),
                                   sdSeg(q, le - (le - ls) * 0.3f, le - (le - ls) * 0.3f + rot((le - ls) * 0.35f, -0.7f))}) - 0.006f;
            w.wash(arms, {0.50f, 0.32f, 0.22f}, 0.95f, 70, 0.002f);
            // body: paper white, blue shadow wash on the side away from the moon
            w.gouache(body, {0.99f, 0.99f, 1.0f}, 1.0f);
            for (auto [c, r] : {std::pair{V2{0, -0.52f}, 0.155f}, {V2{0, -0.28f}, 0.112f}, {V2{0, -0.10f}, 0.085f}}) {
                float sh = std::max(len(q - c) - r, -(len(q - c - V2{-r * 0.35f, r * 0.3f}) - r * 0.95f));
                w.wash(sh, {0.72f, 0.77f, 0.93f}, 0.6f, 71, 0.006f);
            }
            w.pen(body, 0.0016f);
            // coal buttons, eyes, carrot nose, mouth
            for (float by : {-0.24f, -0.30f, -0.45f, -0.55f}) w.wash(len(q - V2{0.005f, by}) - 0.011f, {0.2f, 0.2f, 0.25f}, 1.f, 72, 0.002f);
            V2 e1{-0.030f, -0.075f}, e2{0.030f, -0.075f};
            w.wash(len(q - e1) - 0.011f, {0.15f, 0.15f, 0.2f}, 1.f, 73, 0.001f);
            w.wash(len(q - e2) - 0.011f, {0.15f, 0.15f, 0.2f}, 1.f, 73, 0.001f);
            if (s.sad > 0.3f) {  // worried brows
                w.pen(sdSeg(q, e1 + V2{-0.02f, 0.02f}, e1 + V2{0.012f, 0.03f}), 0.0016f);
                w.pen(sdSeg(q, e2 + V2{0.02f, 0.02f}, e2 + V2{-0.012f, 0.03f}), 0.0016f);
            }
            V2 nose[3] = {{0.0f, -0.092f}, {0.0f, -0.112f}, {0.085f, -0.104f}};
            w.wash(sdPoly(nose, 3, q), {1.0f, 0.55f, 0.15f}, 1.f, 74, 0.001f);
            w.pen(sdPoly(nose, 3, q), 0.001f);
            for (int i = -2; i <= 2; i++) {
                float mx = i * 0.016f, my = -0.135f + (s.sad > 0.5f ? 0.0045f : -0.0045f) * (2 - std::abs(i)) * (2 - std::abs(i)) * 0.5f;
                w.wash(len(q - V2{mx, my}) - 0.0055f, {0.2f, 0.2f, 0.25f}, 1.f, 75, 0.f);
            }
            // red scarf with a fluttering tail
            float scarf = sdBox(q - V2{0, -0.178f}, {0.078f, 0.016f});
            V2 tq = q - V2{-0.05f, -0.19f};
            float tail = sdSeg(tq, {0, 0}, V2{-0.04f - 0.02f * s.scarf, -0.09f + 0.03f * s.scarf}) - 0.016f;
            w.wash(std::min(scarf, tail), {0.85f, 0.15f, 0.15f}, 0.95f, 76, 0.003f);
            w.pen(std::min(scarf, tail), 0.0012f);
        }
    }
    hatDraw(w, s);
    robinDraw(w, s);
    // falling snow: white gouache flakes
    for (int layer = 0; layer < 2; layer++) {
        float sc = layer ? 22.f : 12.f, sp = layer ? 0.10f : 0.16f;
        V2 g{x * sc + std::sin(t * 0.7f + y * 3.f) * 0.4f, (y + t * sp) * sc};
        int gx = (int)std::floor(g.x), gy = (int)std::floor(g.y);
        V2 c{gx + 0.5f + 0.3f * (h2(gx, gy) - 0.5f), gy + 0.5f + 0.3f * (h2(gy, gx) - 0.5f)};
        if (h2(gx + 11, gy) < 0.55f) {
            float r = (layer ? 0.09f : 0.12f) * (0.6f + 0.6f * h2(gx, gy + 5));
            w.gouache(len(g - c) / sc - r / sc, {1, 1, 1}, 0.9f);
        }
    }
    float vig = 1 - 0.10f * (x * x * 1.5f + y * y * 0.3f);
    return w.c * vig;
}

int main(int argc, char** argv) { RAW_SRGB = true; return runFrames(argc, argv, 1, 1, prep, pixel); }
