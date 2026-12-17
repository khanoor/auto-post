// "Kaagaz ki Naav" - 20 s dimensional-paper reel (2.5D layered cut paper, analytic shadows).
// Build: c++ -O3 -std=c++20 -o paper paper.cpp ; run: ./paper 1080 1920 0 480 > frames.png-stream
#include "common.hpp"

#include "timeline1.hpp"
using namespace tl;
constexpr float A = 1080.f / 1920.f;
constexpr float S = 0.29f;  // boat scale

struct Wave { float base, amp, k, w, ph; V3 col; double pop; };
static const Wave WAVES[4] = {
    {-0.13f, .030f, 9.f, 1.1f, 0.0f, {0.08f, 0.22f, 0.52f}, POP_W3},
    {-0.27f, .034f, 7.f, -1.4f, 1.3f, {0.15f, 0.38f, 0.72f}, POP_W2},
    {-0.50f, .038f, 6.f, 1.7f, 2.1f, {0.28f, 0.56f, 0.88f}, POP_W1},
    {-0.76f, .036f, 5.f, -1.2f, 0.7f, {0.20f, 0.46f, 0.80f}, POP_W0},
};

struct St {
    double t;
    float storm, flash, waveDrop[4], bulge, bulgeX;
    V2 boat; float tilt, eyeOpen, squeeze, flagPop, worry;
    V2 look;
    float cl1, cl2, stormY, sunPop, sunRot, rainbow, hill;
    std::vector<V3> rain;  // x, y, alpha
    V2 fish; float fishA, fishVis;
    std::vector<V3> splash;
};

static float waveTop(const St& s, int i, float x) {
    const Wave& w = WAVES[i];
    float amp = w.amp * (1 + 1.2f * s.storm);
    float y = w.base - s.waveDrop[i] + amp * std::sin(w.k * x + w.w * (float)s.t * (1 + .6f * s.storm) + w.ph)
              + 0.35f * amp * std::sin(2.3f * w.k * x - 1.7f * w.w * (float)s.t + 2 * w.ph);
    if (i == 1) y += s.bulge * std::exp(-sq(x - s.bulgeX) * 16.f);
    return y;
}

static St prep(int f) {
    St s; double t = f / 24.0; s.t = t;
    s.storm = (float)(ss(STORM0, STORM1, t) * (1 - ss(STORMOUT0, STORMOUT1, t)));
    s.flash = 0;
    for (double th : {THUNDER1, THUNDER2}) if (t >= th) s.flash += (float)(std::exp(-(t - th) * 9) * (std::fmod((t - th) * 24, 3) < 1.5 ? 1 : .45));
    for (int i = 0; i < 4; i++) s.waveDrop[i] = (float)(1 - spring(WAVES[i].pop, 0.9, t)) * 0.9f;
    s.hill = (float)spring(POP_HILL, 0.9, t);
    s.cl1 = (float)spring(POP_CL1, 0.9, t); s.cl2 = (float)spring(POP_CL2, 0.9, t);
    s.stormY = (float)(1.45 - 0.75 * ease(STORM0 - .2, STORM1, t) + 0.8 * ease(STORMOUT0, STORMOUT1, t));
    s.sunPop = (float)spring(SUN_POP, 1.0, t); s.sunRot = (float)(t * 0.35);
    s.rainbow = (float)ease(RAINBOW0, RAINBOW1, t);
    s.flagPop = (float)spring(FLAG_POP, 0.8, t);

    // boat path
    float bx = (float)(-0.95 + 0.83 * ease(BOAT_IN0, BOAT_IN1, t) + 0.18 * ease(SAIL0, SAIL1, t));
    float rise = (float)(0.30 * ease(RISE0, RISE1, t));
    float air = 0, spin = 0;
    if (t >= RISE1 && t < LAND) { double u = (t - RISE1) / (LAND - RISE1); air = (float)(0.30 * (1 - u) + 0.62 * u * (1 - u) * 2.2); spin = (float)(2 * PI * ease(RISE1, LAND - 0.05, t)); }
    else if (t < RISE1) air = rise;
    s.bulgeX = bx; s.bulge = t < RISE1 ? rise : (float)(0.30 * std::max(0.0, 1 - (t - RISE1) * 3.5));
    s.bulge *= 1.f;
    St tmp = s; tmp.bulge = 0;
    float wy = waveTop(tmp, 1, bx);
    float slope = (waveTop(tmp, 1, bx + .01f) - waveTop(tmp, 1, bx - .01f)) / .02f;
    float landBounce = t > LAND ? (float)(0.05 * std::exp(-(t - LAND) * 5) * std::sin((t - LAND) * 22)) : 0;
    s.boat = {bx, wy + 0.06f * S + air - std::fabs(landBounce)};
    s.tilt = 0.55f * std::atan(slope) * (air > 0.05f ? 0.f : 1.f) + 0.12f * s.storm * (float)std::sin(t * 4.7) + spin + (t > LAND ? landBounce * 3 : 0);
    if (t < BOAT_IN1 + .3 && t > BOAT_IN0) s.tilt += (float)(-0.10 * std::sin((t - BOAT_IN0) / (BOAT_IN1 + .3 - BOAT_IN0) * PI));
    // face
    auto blink = [&](double b) { double x = std::fabs(t - b) / 0.09; return x < 1 ? x : 1.0; };
    s.eyeOpen = (float)std::min({blink(BLINK1), blink(BLINK2), blink(BLINK3)});
    s.squeeze = (float)(ss(RISE1 - .15, RISE1, t) * (1 - ss(LAND + .25, LAND + .45, t)));
    s.worry = s.storm * (1 - s.squeeze);
    s.look = {0, 0};
    if (t > BOAT_IN0 && t < STORM0) s.look = {0.035f, 0};
    if (s.storm > .01f) s.look = V2{0, 0.04f} * s.storm;
    if (t > FISH0 && t < FISH1 + .3) { float u = (float)((t - FISH0) / (FISH1 - FISH0)); s.look = {0.05f, -0.01f + 0.05f * 4 * clampf(u, 0, 1) * (1 - clampf(u, 0, 1))}; }
    if (t > SUN_POP) s.look = V2{0.03f, 0.04f} * (float)(ss(SUN_POP, SUN_POP + .3, t) * (1 - ss(SAIL0, SAIL0 + .4, t)));
    if (t > SAIL1) s.look = V2{-0.04f, -0.01f} * (float)ss(SAIL1, SAIL1 + .4, t);

    // rain
    float rainAmt = (float)(ss(RAIN0, RAIN0 + .6, t) * (1 - ss(RAIN1 - .6, RAIN1, t)));
    if (rainAmt > 0)
        for (int i = 0; i < 46; i++) {
            float x = (float)(rnd(i, 1) * 2.3 - 1.15) * A;
            float y = 1.15f - (float)std::fmod((t - RAIN0) * 1.35 + rnd(i, 2) * 2.4, 2.4);
            x += 0.08f * (y - 1.f) * -0.5f;  // slight slant
            if (rnd(i, 3) < rainAmt) s.rain.push_back({x, y, 1});
        }
    // fish leap (arc)
    s.fishVis = (t > FISH0 && t < FISH1) ? 1.f : 0.f;
    { float u = (float)clampf((float)((t - FISH0) / (FISH1 - FISH0)), 0, 1);
      s.fish = {0.20f + 0.32f * u, -0.66f + 0.46f * 4 * u * (1 - u)};
      s.fishA = std::atan2(0.46f * 4 * (1 - 2 * u), 0.32f); }
    // splash bits at landing
    if (t > LAND && t < LAND + 1.0)
        for (int i = 0; i < 12; i++) {
            float dt = (float)(t - LAND), ang = (float)(PI * (0.15 + 0.7 * rnd(i, 7))), v = 0.55f + 0.4f * (float)rnd(i, 8);
            V2 p{s.boat.x + std::cos(ang) * v * dt * 0.9f, wy + std::sin(ang) * v * dt - 1.6f * dt * dt};
            s.splash.push_back({p.x, p.y, std::max(0.f, 1 - dt)});
        }
    return s;
}

static inline float cover(float d) { return clampf(0.5f - d * (1920.f / 2.f), 0, 1); }

struct Ctx {
    V3 c; V2 p; float grain;
    // composite a paper layer: d = sdf at p, ds = sdf at shadow-offset point
    void layer(float d, float ds, V3 col, float shadow = 0.28f, float edge = 1.f) {
        float sh = sstep(0.012f, -0.012f, ds) * shadow;
        c = c * (1 - sh);
        float a = cover(d);
        if (a <= 0) return;
        float rim = sstep(-0.0045f, -0.0015f, d) * 0.55f * edge;  // pale cut edge of the paper stock
        V3 lc = mix(col * grain, V3{1.05f, 1.0f, 0.9f} * (0.6f + 0.4f * std::max({col.x, col.y, col.z})), rim);
        c = mix(c, lc, a);
    }
};

static const V2 SO{0.011f, -0.015f};

static float cloud(V2 p, V2 c, float sc) {
    V2 q = (p - c) * (1 / sc);
    float d = std::min({sdCircle(q - V2{-0.12f, 0}, .10f), sdCircle(q - V2{0, 0.04f}, .14f), sdCircle(q - V2{0.13f, 0.0f}, .10f), sdCircle(q - V2{0.24f, -0.02f}, .07f)});
    d = std::max(d, -(q.y + 0.06f));
    return d * sc;
}
static float stormCloud(V2 p, float y) {
    V2 q = p - V2{0.02f, y};
    float d = sdCircle(q - V2{-0.30f, 0}, .17f);
    d = std::min({d, sdCircle(q - V2{-0.08f, .08f}, .22f), sdCircle(q - V2{0.18f, 0.03f}, .19f), sdCircle(q - V2{0.40f, -0.02f}, .13f)});
    return std::max(d, -(q.y + 0.10f));
}
static float bolt(V2 p, float y) {
    static const V2 B[7] = {{0.00f, 0.0f}, {0.07f, 0.0f}, {0.02f, -0.13f}, {0.09f, -0.13f}, {-0.04f, -0.36f}, {0.0f, -0.18f}, {-0.06f, -0.18f}};
    V2 v[7]; for (int i = 0; i < 7; i++) v[i] = B[i] + V2{-0.05f, y - 0.10f};
    return sdPoly(v, 7, p);
}

// boat in its local frame (scaled by S); returns sdf and writes face/fold colour info
static float boatHull(V2 q) { static const V2 H[4] = {{-1.0f, 0.22f}, {-0.62f, -0.22f}, {0.62f, -0.22f}, {1.0f, 0.22f}}; return sdPoly(H, 4, q); }
static float boatSail(V2 q) { static const V2 T[3] = {{-0.58f, 0.22f}, {0.58f, 0.22f}, {0.0f, 1.08f}}; return sdPoly(T, 3, q); }

static V3 pixel(const St& s, float x, float y) {
    V2 p{x, y};
    float t = (float)s.t;
    Ctx k; k.p = p;
    k.grain = 0.93f + 0.07f * noise(p * 420.f) + 0.04f * noise(p * 70.f + V2{3, 7});
    // sky paper
    float sy = clampf(y * 0.5f + 0.5f, 0, 1);
    V3 sky = mix(V3{1.0f, 0.86f, 0.62f}, V3{0.42f, 0.66f, 0.95f}, sy);
    V3 skyS = mix(V3{0.36f, 0.36f, 0.44f}, V3{0.13f, 0.15f, 0.24f}, sy);
    k.c = mix(sky, skyS, s.storm) * k.grain;

    // sun (behind clouds)
    if (s.sunPop > 0.001f) {
        V2 sc{0.27f, 0.66f};
        V2 q = (p - sc) * (1 / std::max(s.sunPop, 0.05f));
        V2 r = rot(q, s.sunRot);
        float ang = std::atan2(r.y, r.x), seg = (float)(2 * PI / 10);
        float a0 = std::floor(ang / seg + .5f) * seg;
        V2 rr = rot(r, -a0);
        V2 tri[3] = {{0.105f, -0.035f}, {0.105f, 0.035f}, {0.175f, 0}};
        float rays = sdPoly(tri, 3, rr) * std::max(s.sunPop, .05f);
        float sd = sdCircle(q, 0.095f) * std::max(s.sunPop, .05f);
        V2 qs = (p - SO * 1.5f - sc) * (1 / std::max(s.sunPop, 0.05f));
        k.layer(rays, rays + 1, {1.0f, 0.55f, 0.12f}, 0);
        k.layer(sd, sdCircle(qs, .095f) * s.sunPop, {1.25f, 0.85f, 0.25f}, 0.25f);
        // happy sun face
        V2 fq = q;
        float eyes = std::min(sdSeg(fq, {-0.035f, 0.012f}, {-0.02f, 0.02f}), sdSeg(fq, {0.02f, 0.02f}, {0.035f, 0.012f})) - 0.006f;
        float sm = std::max(std::fabs(sdCircle(fq - V2{0, 0.01f}, 0.04f)) - 0.006f, fq.y + 0.0f);
        k.layer(std::min(eyes, sm) * std::max(s.sunPop, .05f), 1, {0.45f, 0.15f, 0.05f}, 0, 0);
    }
    // rainbow
    if (s.rainbow > 0.001f) {
        V2 c{0.0f, -0.08f}, q = p - c;
        float th = (float)PI * (1 - s.rainbow);
        V2 de{std::cos(th), std::sin(th)};
        auto cut = [&](V2 qq) { return -(de.x * qq.y - de.y * qq.x); };
        static const V3 RB[6] = {{0.9f, 0.12f, 0.12f}, {1.0f, 0.45f, 0.08f}, {1.0f, 0.85f, 0.15f}, {0.25f, 0.7f, 0.25f}, {0.2f, 0.45f, 0.9f}, {0.5f, 0.25f, 0.75f}};
        for (int i = 0; i < 6; i++) {
            float rm = 0.56f - i * 0.034f;
            float d = std::max(std::fabs(len(q) - rm) - 0.016f, cut(q));
            V2 qs = q - SO * (0.6f + 0.15f * i);
            float ds = std::max(std::fabs(len(qs) - rm) - 0.016f, cut(qs));
            k.layer(d, ds, RB[i] * 1.1f, 0.18f);
        }
    }
    // clouds
    V3 cw = mix(V3{1.15f, 1.12f, 1.08f}, V3{0.55f, 0.56f, 0.62f}, s.storm);
    {
        V2 c1{-0.30f + 0.02f * std::sin(t * .3f), 0.72f + (1 - s.cl1) * 0.5f}, c2{0.12f + 0.02f * std::sin(t * .4f + 1), 0.50f + (1 - s.cl2) * 0.7f};
        k.layer(cloud(p, c2, 0.75f), cloud(p - SO * 1.4f, c2, 0.75f), cw * 0.95f);
        k.layer(cloud(p, c1, 1.0f), cloud(p - SO * 1.6f, c1, 1.0f), cw);
    }
    if (s.stormY < 1.4f) {
        k.layer(stormCloud(p, s.stormY), stormCloud(p - SO * 2.f, s.stormY), V3{0.30f, 0.31f, 0.38f});
        if (s.flash > 0.15f) k.layer(bolt(p, s.stormY - 0.05f), 1, V3{2.2f, 1.9f, 0.6f}, 0);
    }
    // hills
    {
        float h1 = -0.02f + 0.09f * std::sin(3.2f * x + 1.0f) + 0.035f * std::sin(8.f * x) - (1 - s.hill) * 0.6f;
        float h2 = -0.07f + 0.07f * std::sin(2.6f * x - 1.4f) + 0.03f * std::sin(9.f * x + 2) - (1 - s.hill) * 0.6f;
        V3 g = mix(V3{0.30f, 0.62f, 0.22f}, V3{0.16f, 0.30f, 0.18f}, s.storm * .7f);
        k.layer((y - h1) * .9f, (y - SO.y - h1) * .9f, g * 0.85f);
        k.layer((y - h2) * .9f, (y - SO.y - h2) * .9f, g * 1.05f);
    }
    auto waveLayer = [&](int i) {
        float top = waveTop(s, i, x), tops = waveTop(s, i, x - SO.x);
        V3 col = WAVES[i].col * mixf(1.f, .62f, s.storm) * mixf(0.78f, 1.05f, sstep(-0.28f, 0.f, y - top));
        k.layer((y - top) * .92f, (y - SO.y - tops) * .92f, col, 0.32f);
    };
    waveLayer(0);
    waveLayer(1);
    // boat
    {
        V2 q = rot(p - s.boat, -s.tilt) * (1 / S);
        V2 qs = rot(p - SO * 1.8f - s.boat, -s.tilt) * (1 / S);
        if (std::fabs(q.x) < 2.2f && q.y > -1.0f && q.y < 2.2f) {
            float hull = boatHull(q) * S, sail = boatSail(q) * S;
            float hs = boatHull(qs) * S, ss2 = boatSail(qs) * S;
            // flag on the mast tip
            float pole = s.flagPop > .02f ? sdSeg(q, {0, 1.05f}, {0, 1.05f + 0.42f * s.flagPop}) * S - 0.0035f : 1.f;
            V2 ft[3] = {{0.f, 1.05f + 0.42f * s.flagPop}, {0.f, 1.05f + 0.22f * s.flagPop}, {0.3f * s.flagPop * (1 + .1f * std::sin(t * 9)), 1.05f + 0.33f * s.flagPop}};
            float flag = s.flagPop > .02f ? sdPoly(ft, 3, q) * S : 1.f;
            k.layer(pole, 1, {0.55f, 0.35f, 0.2f}, 0, 0);
            k.layer(flag, 1, {1.1f, 0.18f, 0.2f}, 0);
            V3 white{1.25f, 1.2f, 1.1f};
            k.layer(sail, ss2, q.x < 0 ? white : white * 0.82f, 0.30f);
            k.layer(hull, hs, white * (q.x < -0.62f + (q.y + .22f) * -0.84f || q.x > 0.62f + (q.y + .22f) * 0.84f ? 0.86f : 0.97f), 0.30f);
            // fold crease lines
            float crease = std::min(sdSeg(q, {0, 0.22f}, {0, 1.08f}) , sdSeg(q, {-0.58f, 0.22f}, {0.58f, 0.22f})) * S - 0.0012f;
            k.layer(crease, 1, white * 0.6f, 0, 0);
            // face: eyes on the sail, mouth on the hull
            for (int e = -1; e <= 1; e += 2) {
                V2 ec{0.20f * e, 0.50f};
                if (s.squeeze > 0.5f) {  // squeezed shut: > <
                    float d1 = std::min(sdSeg(q, ec + V2{-0.07f * e, 0.05f}, ec + V2{0.05f * e, 0}), sdSeg(q, ec + V2{0.05f * e, 0}, ec + V2{-0.07f * e, -0.05f})) * S - 0.004f;
                    k.layer(d1, 1, {0.12f, 0.08f, 0.1f}, 0, 0);
                    continue;
                }
                V2 eq = q - ec; eq.y /= std::max(s.eyeOpen, 0.08f);
                float ew = sdCircle(eq, 0.135f) * S * std::max(s.eyeOpen, .08f);
                k.layer(ew, ew + 1, {1.3f, 1.3f, 1.3f}, 0, 0);
                k.layer(std::fabs(ew) - 0.0012f, 1, {0.15f, 0.1f, 0.12f}, 0, 0);
                V2 pq = q - ec - s.look * (1 / S) * 0.35f; pq.y /= std::max(s.eyeOpen, 0.08f);
                float pu = std::max(sdCircle(pq, 0.07f) * S, ew);
                k.layer(pu, 1, {0.08f, 0.06f, 0.08f}, 0, 0);
                k.layer(std::max(sdCircle(pq - V2{0.022f, 0.025f}, 0.018f) * S, ew), 1, {1.4f, 1.4f, 1.4f}, 0, 0);
                if (s.worry > 0.05f) {  // worried brows
                    float br = sdSeg(q, ec + V2{-0.1f * e, 0.15f + 0.05f * s.worry}, ec + V2{0.08f * e, 0.15f}) * S - 0.004f;
                    k.layer(br, 1, {0.15f, 0.1f, 0.12f}, 0, 0);
                }
            }
            V2 mq = q - V2{0, 0.02f};
            float mouth;
            if (s.worry > 0.5f || s.squeeze > 0.5f) mouth = (sdCircle(V2{mq.x, mq.y * 1.3f}, 0.06f + .03f * s.squeeze)) * S;
            else mouth = std::max(std::fabs(sdCircle(mq - V2{0, 0.12f}, 0.16f)) - 0.025f, mq.y - 0.06f) * S;
            k.layer(mouth, 1, {0.45f, 0.12f, 0.14f}, 0, 0);
        }
    }
    // rain
    for (auto& r : s.rain) {
        if (std::fabs(x - r.x) > 0.03f || y - r.y > 0.06f || r.y - y > 0.03f) continue;
        V2 q = p - V2{r.x, r.y};
        float d = smin(sdCircle(q, 0.012f), sdSeg(q, {0, 0}, {-0.004f, 0.034f}) - 0.002f, 0.01f);
        float ds = smin(sdCircle(q - SO, 0.012f), sdSeg(q - SO, {0, 0}, {-0.004f, 0.034f}) - 0.002f, 0.01f);
        k.layer(d, ds, {0.75f, 0.9f, 1.25f}, 0.22f);
    }
    waveLayer(2);
    // fish leap (between front waves)
    if (s.fishVis > 0) {
        V2 q = rot(p - s.fish, -s.fishA) * (1 / 1.7f);
        V2 qs = rot(p - SO - s.fish, -s.fishA) * (1 / 1.7f);
        auto fishD = [&](V2 qq) {
            V2 e{qq.x / 1.0f, qq.y / 0.55f};
            float body = sdCircle(e, 0.06f) * 0.55f;
            V2 tt[3] = {{-0.05f, 0}, {-0.11f, 0.04f}, {-0.11f, -0.04f}};
            return std::min(body, sdPoly(tt, 3, qq));
        };
        k.layer(fishD(q) * 1.7f, fishD(qs) * 1.7f, {1.2f, 0.45f, 0.1f}, 0.3f);
        k.layer(sdCircle(q - V2{0.03f, 0.008f}, 0.008f) * 1.7f, 1, {0.05f, 0.05f, 0.05f}, 0, 0);
    }
    waveLayer(3);
    for (auto& d : s.splash) {
        if (d.z <= 0) continue;
        float sd = sdCircle(p - V2{d.x, d.y}, 0.014f * d.z);
        k.layer(sd, sdCircle(p - SO - V2{d.x, d.y}, 0.014f * d.z), {0.8f, 0.95f, 1.3f}, 0.2f);
    }
    // lightning flash, slight vignette
    V3 c = k.c * (1.0f + 0.9f * s.flash);
    float vig = 1 - 0.22f * (x * x * 1.6f + y * y * 0.35f);
    return c * (1.55f * vig);
}

int main(int argc, char** argv) { return runFrames(argc, argv, 1, 1, prep, pixel); }
