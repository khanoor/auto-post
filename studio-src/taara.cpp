// "Chhota Taara" - glowing-night style: a fallen star lights the night; additive glows, lit silhouettes.
#include "common.hpp"
#include "timeline10.hpp"
using namespace tl;
constexpr float A = 1080.f / 1920.f;
constexpr int N = 7;
static const V2 HOME{0.22f, 0.62f}, LANDP{0.13f, -0.49f}, BR{-0.2f, -0.06f}, GRD{0.0f, -0.43f}, HOV{0.02f, 0.17f};
static const V3 SCOL{1.0f, 0.85f, 0.4f};
constexpr float OS = 0.12f;   // owl scale
constexpr float SR = 0.055f;  // star radius

static inline float S(double a, double b, double t) { return (float)ss(a, b, t); }
static inline float E(double a, double b, double t) { return (float)ease(a, b, t); }
static V2 lerp2(V2 a, V2 b, float u) { return a + (b - a) * u; }
static V2 bez(V2 a, V2 c, V2 b, float u) { return a * ((1 - u) * (1 - u)) + c * (2 * u * (1 - u)) + b * (u * u); }

static V2 skySpot(int i) { return {-0.12f + (float)(i * 0.09 + 0.03 * rnd(i, 21)), 0.42f + 0.48f * (float)rnd(i, 22)}; }
static V2 chainSpot(int i) { V2 bottom = HOV + V2{0.0f, -0.08f}; return lerp2(HOME, bottom, (i + 1.f) / (N + 1.f)) + V2{0.025f * std::sin(i * 2.f), 0}; }
static V2 chainPos(int i, double t) {
    double t0 = CHAIN0 + 0.18 * i;
    V2 p = lerp2(skySpot(i), chainSpot(i), E(t0, t0 + 1.0, t));
    p = lerp2(p, skySpot(i), E(CLIMB1 + 0.3 + 0.1 * i, RETURN1 + 0.1 * i, t));
    return p;
}

struct Owl { V2 p; float flap, spread, tilt, lid, look, happy, sq, beak, dizzy; };
static Owl owlAt(double t) {
    Owl o{BR, 0, 0, 0, 0, 0, 0, 1, 0, 0};
    o.look = t < FALL0 ? 0.f : 0.6f;
    if (t < OWL_HOP0) { if (t > 1.2) o.look = 0.8f; }
    if (t >= OWL_HOP0) { float u = E(OWL_HOP0, OWL_HOP1, t); o.p = lerp2(BR, GRD, u) + V2{0, 0.12f * std::sin((float)PI * u)}; o.spread = std::sin((float)PI * u); o.flap = (float)std::sin(t * 30) * o.spread; }
    if (t >= OWL_HOP1 && t < PICKUP) { o.tilt = 0.35f * S(OWL_HOP1 + 0.2, OWL_HOP1 + 0.5, t) * (float)(1 - 0.5 * std::sin(t * 3)); o.look = 0.7f; }
    if (t >= PICKUP && t < TOSS) { float u = (float)((t - PICKUP) / (TOSS - PICKUP)); o.sq = 1 - 0.15f * u; o.look = 0.f; }
    if (t >= TOSS && t < BONK) { o.sq = 1 + 0.12f * std::exp(-(float)(t - TOSS) * 6); o.look = -0.8f; o.spread = 0.6f * std::exp(-(float)(t - TOSS) * 4); }
    if (t >= BONK && t < FLY0) { float u = (float)(t - BONK); o.sq = 1 - 0.18f * std::exp(-u * 8); o.dizzy = std::exp(-u * 1.5f); o.tilt = 0.25f * std::sin(u * 14) * o.dizzy; }
    if (t >= FLY0) {
        float u = E(FLY0, FLY1, t);
        o.p = lerp2(GRD, HOV, u) + V2{0.06f * std::sin((float)(t - FLY0) * 2.5f), 0};
        o.spread = 1; o.flap = (float)std::sin(t * (26 - 10 * u)); o.look = -0.7f;
        o.lid = 0.45f * S(FLY1 - 1.0, FLY1, t);   // getting tired
    }
    if (t >= FLY1 && t < GLIDE0) {
        o.p = HOV + V2{0, 0.015f * (float)std::sin(t * 4)};
        o.flap = (float)std::sin(t * 12); o.lid = 0.45f * (1 - S(TIRED1 - 0.6, TIRED1 - 0.4, t)); o.look = t > CHAIN0 ? -0.9f : -0.5f;
        if (t > TIRED1 - 0.6) o.lid = -0.2f;   // eyes wide: the stars are coming!
    }
    if (t >= GLIDE0) {
        float u = E(GLIDE0, GLIDE1, t);
        o.p = bez(HOV, V2{0.35f, 0.15f}, BR, u); o.spread = 1 - S(GLIDE1 - 0.3, GLIDE1, t); o.flap = 0.3f * (float)std::sin(t * 8) * o.spread; o.lid = 0; o.look = -0.9f * (1 - u) + 0.3f * u;
        if (t >= GLIDE1) { o.p = BR; o.look = 0.4f; }
    }
    if (t >= RETURN1 - 1.0) {
        for (double h : HOOT) if (t >= h && t < h + 0.35) { float u = (float)((t - h) / 0.35); o.beak = std::sin(u * (float)PI); o.sq = 1 + 0.08f * std::sin(u * (float)PI); }
        o.happy = S(HOOT[0] - 0.2, HOOT[0], t);
        if (t > HOOT[1] + 0.5) o.sq = 1 + 0.03f * (float)std::sin(t * 6);
    }
    return o;
}

static V2 starAt(double t, const Owl& o) {
    V2 p = HOME;
    if (t < FALL0) p = p + V2{t > WOBBLE ? 0.008f * (float)std::sin(t * 50) : 0.f, 0};
    else if (t < LANDS) p = bez(HOME, V2{0.5f, 0.1f}, LANDP, E(FALL0, LANDS, t) * 0.5f + 0.5f * (float)((t - FALL0) / (LANDS - FALL0)));
    else if (t < PICKUP) { p = LANDP; float u = (float)(t - LANDS); p.y += 0.06f * std::fabs(std::sin(u * 9.f)) * std::exp(-u * 4.f); }
    else if (t < TOSS) p = lerp2(LANDP, o.p + V2{0.075f, 0.0f}, E(PICKUP, PICKUP + 0.25, t));
    else if (t < BONK) { float u = (float)((t - TOSS) / (BONK - TOSS)); V2 a = o.p + V2{0.07f, 0.05f}, b = o.p + V2{0, OS * 1.25f}; p = lerp2(a, b, u); p.y += 0.5f * 4 * u * (1 - u); }
    else if (t < FLY0) p = o.p + V2{0.01f * std::sin((float)t * 7), OS * 1.25f};
    else if (t < HANDOFF) { p = o.p + V2{0.0f, -OS * 0.95f}; if (t < FLY0 + 0.3) p = lerp2(o.p + V2{0, OS * 1.25f}, p, E(FLY0, FLY0 + 0.3, t)); }
    else if (t < CLIMB1) {
        float u = E(HANDOFF, CLIMB1, t) * (N + 1);
        int k = std::min(N, (int)u); float f = u - k;
        V2 path[N + 2]; path[0] = HOV + V2{0, -OS * 0.95f};
        for (int i = 0; i < N; i++) path[i + 1] = chainSpot(N - 1 - i);
        path[N + 1] = HOME;
        p = lerp2(path[k], path[std::min(k + 1, N + 1)], f);
    } else p = HOME;
    return p;
}

static float starGlow(double t) {
    float g = 1.0f;
    g -= 0.6f * S(SAD0, SAD0 + 1.2, t);
    g += 0.25f * S(CHAIN0, CHAIN1, t);
    g += 0.35f * S(HANDOFF, CLIMB1, t);
    if (t >= CLIMB1) g += 0.8f * std::exp(-(float)(t - CLIMB1) * 2.f);
    return std::max(g, 0.2f);
}

struct Lt { V2 p; float b; };
struct St { double t; Owl o; V2 star; float glow, sad, wink; std::vector<Lt> lights; std::vector<V2> trail; V2 chain[N]; float chainLine; };

static St prep(int f) {
    St s; double t = f / 24.0; s.t = t;
    s.o = owlAt(t); s.star = starAt(t, s.o); s.glow = starGlow(t);
    s.sad = S(SAD0, SAD0 + 0.4, t) * (1 - S(CHAIN0 + 0.8, CHAIN0 + 1.2, t));
    s.wink = (t > WINK && t < WINK + 0.35) ? 1.f : 0.f;
    s.lights.push_back({s.star, s.glow});
    for (int i = 0; i < N; i++) { s.chain[i] = chainPos(i, t); float on = S(CHAIN0, CHAIN0 + 0.4, t) * (1 - S(RETURN1, RETURN1 + 0.6, t)); if (on > 0) s.lights.push_back({s.chain[i], 0.3f * on}); }
    s.chainLine = S(CHAIN1 - 0.3, CHAIN1, t) * (1 - S(CLIMB1 + 0.2, CLIMB1 + 0.6, t));
    // trail: where the star was a moment ago (fall and climb)
    if ((t > FALL0 && t < LANDS + 0.3) || (t > HANDOFF && t < CLIMB1 + 0.3) || (t > TOSS && t < BONK))
        for (int k = 1; k <= 14; k++) { double tt = t - k * 0.025; s.trail.push_back(starAt(tt, owlAt(tt))); }
    return s;
}

static inline float cover(float d) { return clampf(0.5f - d * (1920.f / 2.f), 0, 1); }
static float sdStar5(V2 p, float r, float rf) {
    const V2 k1{0.809016994f, -0.587785252f}, k2{-k1.x, k1.y};
    p.x = std::fabs(p.x);
    p = p - k1 * (2 * std::max(dot(k1, p), 0.f));
    p = p - k2 * (2 * std::max(dot(k2, p), 0.f));
    p.x = std::fabs(p.x); p.y -= r;
    V2 ba = V2{-k1.y, k1.x} * rf - V2{0, 1};
    float h = clampf(dot(p, ba) / dot(ba, ba), 0, r);
    V2 q = p - ba * h;
    return len(q) * ((p.y * ba.x - p.x * ba.y) > 0 ? 1.f : -1.f);
}
static float hills(float x) { return -0.56f + 0.06f * std::sin(x * 5.f + 1.2f) + 0.025f * std::sin(x * 13.f); }

static V3 pixel(const St& s, float x, float y) {
    V2 p{x, y}; float t = (float)s.t;
    float L = 0;
    for (auto& l : s.lights) { V2 d = p - l.p; L += l.b * 0.004f / (dot(d, d) + 0.004f); }
    L = L / (1 + 0.4f * L);
    // sky
    float sy = clampf(y * 0.55f + 0.45f, 0, 1);
    V3 c = mix(V3{0.05f, 0.05f, 0.14f}, V3{0.008f, 0.01f, 0.04f}, sy);
    c = c + V3{0.08f, 0.05f, 0.12f} * (std::exp(-sq((y + 0.35f) * 4.f)) * 0.6f);   // faint purple horizon
    // background stars (twinkle wave when the star gets home)
    {
        V2 g = p * 40.f; int gx = (int)std::floor(g.x), gy = (int)std::floor(g.y);
        float r = h2(gx, gy);
        if (r > 0.88f && y > -0.35f) {
            V2 sp{gx + 0.2f + 0.6f * h2(gx + 7, gy), gy + 0.2f + 0.6f * h2(gx, gy + 7)};
            float d = len(g - sp), tw = 0.6f + 0.4f * std::sin(t * (1.5f + 3 * h2(gx, gy + 3)) + 6 * r);
            float wave = 0;
            if (t > CLIMB1) { float rr = (t - (float)CLIMB1) * 0.9f, dd = len(sp * (1 / 40.f) - HOME); wave = 3.f * std::exp(-sq((dd - rr) * 8.f)); }
            c = c + V3{0.9f, 0.9f, 1.1f} * (std::exp(-d * d * 25.f) * (tw + wave) * (r - 0.88f) * 16.f);
        }
    }
    // the empty spot in the sky glows faintly while the star is away
    if (t > LANDS && t < CLIMB1) { float d = len(p - HOME); c = c + V3{0.4f, 0.35f, 0.2f} * (0.03f * std::exp(-d * d * 400.f) * (0.6f + 0.4f * std::sin(t * 3))); }
    // moon
    {
        V2 mc{-0.3f, 0.78f}; float md = len(p - mc);
        c = c + V3{0.2f, 0.22f, 0.38f} * (0.01f / (md * md + 0.01f)) * 0.35f;
        float moon = cover(md - 0.07f);
        c = mix(c, V3{1.4f, 1.35f, 1.15f} * (0.92f + 0.08f * noise(p * 60.f)), moon);
        c = mix(c, V3{0.03f, 0.03f, 0.09f}, moon * cover(len(p - mc - V2{-0.03f, 0.02f}) - 0.066f));
    }
    // silhouettes lit by the star
    V3 alb{0.32f, 0.26f, 0.18f};
    auto sil = [&](float d, V3 base, float amb) {
        float a = cover(d); if (a <= 0) return;
        V3 lit = base * amb + alb * SCOL * (L * 0.55f);
        lit = lit + SCOL * (L * 0.2f) * sstep(-0.01f, 0.f, d);
        c = mix(c, lit, a);
    };
    // distant hills, tree with branch on the left, near grass
    sil((y - (-0.36f + 0.04f * std::sin(x * 6.f) + 0.02f * std::sin(x * 17.f))) * 0.9f, V3{0.03f, 0.04f, 0.08f}, 1.f);
    {
        float trunk = std::max(std::fabs(x + 0.62f) - 0.16f - 0.02f * std::sin(y * 9.f), -1.f);
        float branch = sdSeg(p, {-0.5f, -0.2f}, {-0.07f, -0.155f}) - 0.022f;
        branch = std::min(branch, sdSeg(p, {-0.25f, -0.17f}, {-0.16f, -0.05f}) - 0.008f);
        float twig = sdSeg(p, {-0.12f, -0.16f}, {-0.04f, -0.1f}) - 0.006f;
        float leaves = std::min({sdCircle(p - V2{-0.16f, -0.03f}, 0.03f), sdCircle(p - V2{-0.03f, -0.09f}, 0.025f), sdCircle(p - V2{-0.6f, 0.15f}, 0.25f), sdCircle(p - V2{-0.42f, 0.3f}, 0.17f)});
        sil(std::min({trunk, branch, twig, leaves}), V3{0.04f, 0.035f, 0.04f}, 1.f);
    }
    sil((y - hills(x)) * 0.85f, V3{0.025f, 0.035f, 0.03f}, 1.f);

    // star-chain links and chain stars
    V3 glow{0, 0, 0};
    if (s.chainLine > 0) {
        float dl = 1e9f; V2 prev = HOME;
        for (int i = 0; i < N; i++) { dl = std::min(dl, sdSeg(p, prev, s.chain[i])); prev = s.chain[i]; }
        dl = std::min(dl, sdSeg(p, prev, HOV + V2{0, -0.08f}));
        glow = glow + V3{0.7f, 0.75f, 1.1f} * (s.chainLine * (0.35f * std::exp(-dl * dl * 40000.f) + 0.12f * std::exp(-dl * dl * 2500.f)));
    }
    for (int i = 0; i < N; i++) {
        V2 d = p - s.chain[i]; float d2 = dot(d, d);
        if (d2 > 0.01f) continue;
        float act = S(CHAIN0 - 0.2, CHAIN0 + 0.3, t) * (1 - S(RETURN1, RETURN1 + 0.8, t));
        float tw = 0.8f + 0.2f * std::sin(t * 6 + i);
        float st = sdStar5(rot(d, t * 0.5f + i), 0.012f + 0.01f * act, 0.45f);
        glow = glow + V3{1.0f, 1.0f, 1.2f} * ((0.6f + 0.9f * act) * cover(st)) + V3{0.6f, 0.7f, 1.0f} * (tw * act * 0.0006f / (d2 + 0.0006f) * 0.5f);
    }
    // trail
    for (size_t k = 0; k < s.trail.size(); k++) {
        V2 d = p - s.trail[k]; float d2 = dot(d, d); float w = 1 - k / 15.f;
        glow = glow + SCOL * (w * 0.7f * 0.0004f / (d2 + 0.0004f) * s.glow * 0.4f);
    }

    // the owl
    {
        const Owl& o = s.o;
        V2 q = (p - o.p) * (1 / OS);
        q = rot(q, -o.tilt);
        q.y /= o.sq; q.x *= std::sqrt(o.sq);
        if (std::fabs(q.x) < 2.6f && std::fabs(q.y) < 2.2f) {
            auto paint = [&](float d, V3 col, float aa = 1) { c = mix(c, col, cover(d * OS) * aa); };
            V3 brown{0.07f, 0.045f, 0.035f};
            auto litc = [&](V3 base, float k) { return base + V3{0.55f, 0.38f, 0.22f} * SCOL * (L * k); };
            // wings
            for (int sg : {-1, 1}) {
                float ang = sg * (0.15f + o.spread * (1.25f + 0.55f * o.flap));
                V2 wq = rot(q - V2{sg * 0.38f, 0.25f}, -ang) - V2{0, -0.35f};
                float wd = len(V2{wq.x / 0.2f, wq.y / 0.48f}) - 1.f;
                paint(wd * 0.2f, litc(brown * 0.9f, 0.7f));
            }
            // body + head
            float body = len(V2{q.x / 0.5f, (q.y + 0.05f) / 0.6f}) - 1.f;
            float head = sdCircle(q - V2{0, 0.6f}, 0.45f);
            float bh = smin(body * 0.5f, head, 0.15f);
            V2 t1[3] = {{-0.42f, 0.78f}, {-0.2f, 0.95f}, {-0.36f, 1.12f}}, t2[3] = {{0.42f, 0.78f}, {0.36f, 1.12f}, {0.2f, 0.95f}};
            bh = std::min({bh, sdPoly(t1, 3, q), sdPoly(t2, 3, q)});
            paint(bh, litc(brown, 1.f));
            // rim light on the side facing the star
            V2 toS = s.star - o.p; float ls = len(toS);
            if (ls > 1e-4f) { V2 dir = toS * (1 / ls); float rim = sstep(-0.12f, 0.f, bh) * clampf(dot(norm(V3{q.x, q.y - 0.3f, 0}) * 1.f, V3{dir.x, dir.y, 0}), 0, 1); c = c + SCOL * (rim * L * 0.5f * cover(bh * OS)); }
            // belly
            float belly = len(V2{q.x / 0.32f, (q.y + 0.12f) / 0.38f}) - 1.f;
            paint(belly * 0.32f, litc(V3{0.16f, 0.11f, 0.08f}, 1.2f));
            for (int r = 0; r < 3; r++) for (int cc = -1; cc <= 1; cc++) {
                V2 fq = q - V2{cc * 0.13f + (r % 2) * 0.065f, -0.02f - r * 0.12f};
                float arc = std::max(std::fabs(sdCircle(fq, 0.05f)) - 0.012f, fq.y);
                paint(std::max(arc, belly * 0.32f), litc(V3{0.09f, 0.06f, 0.045f}, 0.8f));
            }
            // face discs
            for (int sg : {-1, 1}) paint(sdCircle(q - V2{sg * 0.18f, 0.6f}, 0.23f), litc(V3{0.18f, 0.13f, 0.1f}, 1.3f));
            // eyes: glowing amber
            for (int sg : {-1, 1}) {
                V2 ec{sg * 0.18f, 0.62f}; V2 eq = q - ec;
                if (o.happy > 0.5f) { float arc = std::max(std::fabs(sdCircle(eq + V2{0, 0.06f}, 0.1f)) - 0.025f, -eq.y + 0.0f); paint(arc, V3{1.6f, 1.0f, 0.25f}); continue; }
                float ed = sdCircle(eq, 0.14f);
                paint(ed, V3{1.5f, 0.95f, 0.22f});
                V2 lk{o.look * 0.05f * (o.look > 0 ? 1.f : -1.f) * 0.f + 0.05f * o.look, -0.01f};
                if (o.dizzy > 0.05f) lk = V2{0.05f * std::cos(t * 15 + sg), 0.05f * std::sin(t * 15 + sg)};
                paint(std::max(sdCircle(eq - lk, 0.075f), ed), V3{0.02f, 0.01f, 0.01f});
                paint(std::max(sdCircle(eq - lk - V2{0.03f, 0.035f}, 0.022f), ed), V3{1.8f, 1.8f, 1.7f});
                if (o.lid > 0.02f) paint(std::max(ed, -(eq.y - 0.14f + 0.28f * o.lid)), litc(V3{0.18f, 0.13f, 0.1f}, 1.3f));
            }
            // beak (opens to hoot)
            V2 bk[3] = {{-0.07f, 0.5f}, {0.07f, 0.5f}, {0.0f, 0.36f - 0.05f * o.beak}};
            paint(sdPoly(bk, 3, q), V3{0.9f, 0.55f, 0.12f} * (0.4f + 0.6f * clampf(L, 0, 1)));
            if (o.beak > 0.1f) paint(sdCircle(q - V2{0, 0.36f}, 0.05f * o.beak), V3{0.3f, 0.05f, 0.05f});
            // feet
            for (int sg : {-1, 1}) paint(len(V2{(q.x - sg * 0.14f) / 0.1f, (q.y + 0.63f) / 0.05f}) - 1.f > 0 ? 1.f : -0.02f, V3{0.8f, 0.5f, 0.12f} * (0.3f + 0.7f * clampf(L, 0, 1)));
        }
    }
    // the little star
    {
        V2 d = p - s.star; float d2 = dot(d, d);
        glow = glow + SCOL * (s.glow * (0.9f * 0.0025f / (d2 + 0.0025f) + 0.25f * 0.03f / (d2 + 0.03f)));
        if (t > CLIMB1 && t < CLIMB1 + 1.2) { float rr = (t - (float)CLIMB1) * 0.6f; glow = glow + V3{1.2f, 1.1f, 0.7f} * (std::exp(-sq((std::sqrt(d2) - rr) * 30.f)) * std::exp(-(t - (float)CLIMB1) * 3.5f) * 1.5f); }
        float spin = (t > FALL0 && t < LANDS) ? (t - (float)FALL0) * 9.f : 0.1f * std::sin(t * 2);
        V2 q = rot(d, -spin);
        float st = sdStar5(q, SR, 0.5f) - 0.008f;
        if (st < 0.02f) {
            float a = cover(st);
            V3 body = mix(V3{2.2f, 1.7f, 0.6f}, V3{1.3f, 0.9f, 0.3f}, clampf(len(q) / SR, 0, 1)) * (0.45f + 0.55f * std::min(s.glow, 1.3f));
            c = mix(c, body, a); glow = glow * (1 - a);
            // face
            for (int sg : {-1, 1}) {
                V2 eq = q - V2{sg * 0.016f, 0.006f};
                if (s.wink > 0.5f && sg > 0) { float ln = sdSeg(eq, {-0.007f, 0}, {0.007f, 0}) - 0.0025f; c = mix(c, V3{0.25f, 0.1f, 0.02f}, cover(ln)); continue; }
                c = mix(c, V3{0.2f, 0.08f, 0.02f}, cover(len(V2{eq.x, eq.y * 0.8f}) - 0.0065f));
                c = mix(c, V3{2.f, 2.f, 2.f}, cover(len(eq - V2{0.002f, 0.003f}) - 0.002f));
                if (s.sad > 0.5f) { float brow = sdSeg(eq, {-0.008f * sg - 0.0f, 0.014f + 0.004f * sg * 0}, {0.008f * sg, 0.011f}) - 0.0016f; c = mix(c, V3{0.25f, 0.1f, 0.02f}, cover(brow)); }
            }
            V2 mq = q - V2{0, -0.012f};
            float mouth = s.sad > 0.5f ? std::max(std::fabs(sdCircle(mq - V2{0, -0.012f}, 0.01f)) - 0.0022f, mq.y + 0.006f)
                                       : std::max(std::fabs(sdCircle(mq - V2{0, 0.008f}, 0.011f)) - 0.0022f, mq.y - 0.002f);
            c = mix(c, V3{0.35f, 0.08f, 0.05f}, cover(mouth));
            for (int sg : {-1, 1}) c = c + V3{0.5f, 0.1f, 0.1f} * (std::exp(-dot(q - V2{sg * 0.028f, -0.006f}, q - V2{sg * 0.028f, -0.006f}) * 20000.f) * 0.6f);
        }
    }
    c = c + glow;
    float vig = 1 - 0.25f * (x * x * 1.5f + y * y * 0.3f);
    return c * (1.5f * vig);
}

int main(int argc, char** argv) { return runFrames(argc, argv, 1, 1, prep, pixel); }
