// "Kachhue ki Sawaari" - woodblock-print style: flat inks, key lines, bokashi, seigaiha, washi fibres, border.
#include "common.hpp"
#include "timeline11.hpp"
using namespace tl;
constexpr float A_ = 1080.f / 1920.f;
const V3 INK{0.05f, 0.05f, 0.09f};
constexpr float TS = 0.15f;   // turtle scale
static const V2 ROCK{-0.29f, -0.3f};
constexpr float SEA = -0.12f, SAND = -0.6f;

static inline float S(double a, double b, double t) { return (float)ss(a, b, t); }
static inline float E(double a, double b, double t) { return (float)ease(a, b, t); }
static inline float cover(float d) { return clampf(0.5f - d * 960.f, 0, 1); }
struct Ink {
    V3 c;
    void fill(float d, V3 col, float line = 0.0028f) { c = mix(c, col, cover(d)); if (line > 0) c = mix(c, INK, cover(std::fabs(d) - line * 0.5f)); }
    void line(float d, float w, V3 col = INK) { c = mix(c, col, cover(d - w * 0.5f)); }
};
static float ell(V2 q, V2 c, V2 r) { V2 d = q - c; float k = len(V2{d.x / r.x, d.y / r.y}); return (k - 1) * std::min(r.x, r.y); }

struct St { double t; float xc, amp, sun, hide, spin, bow, craneFly, wingOpen, eye, mouthO; V2 turtle, crane; float tAng; };

static float waveY(const St& s, float x) {
    float w = x < s.xc ? 0.12f : 0.5f;
    return -0.86f + s.amp * std::exp(-sq((x - s.xc) / w)) + 0.012f * std::sin(x * 30 + (float)s.t * 3);
}

static St prep(int f) {
    St s{}; double t = f / 24.0; s.t = t;
    s.xc = mixf(0.95f, 0.02f, E(WAVE0, PICK, t)) ;
    if (t > PICK) s.xc = mixf(0.02f, -0.3f, E(PICK, SURF1, t));
    if (t > SURF1) s.xc = mixf(-0.3f, -1.1f, E(SURF1, CALM + 0.5, t));
    s.amp = 0.82f * E(WAVE0, WAVEUP, t) * (1 - E(PLACE - 0.2, CALM, t));
    s.amp += 0.03f * (float)std::sin(t * 2.5) * (s.amp > 0.1f);
    s.sun = E(SUN0, SUN1, t);
    s.hide = S(HIDE, HIDE + 0.25, t) * (1 - S(PEEK, PEEK + 0.3, t));
    s.eye = 1;
    if (t > YAWN && t < YAWN + 0.8) { s.eye = 0.25f; s.mouthO = (float)std::sin(PI * (t - YAWN) / 0.8); }
    // turtle: on the sand, lifted by the crest, surfs to the rock
    V2 sand{0.03f, SAND + 0.01f};
    s.turtle = sand; s.tAng = 0;
    if (t > PICK - 0.25) {
        float top = waveY(s, s.xc);
        V2 crest{s.xc + 0.03f, top + 0.015f};
        if (t < PICK + 0.4) s.turtle = sand + (crest - sand) * E(PICK - 0.25, PICK + 0.4, t);
        else s.turtle = crest;
        s.spin = (float)(2 * PI) * E(PICK, SPIN1, t);
        s.tAng = s.spin + (t > SPIN1 ? 0.18f * (float)std::sin(t * 4) : 0.f);
        if (t > SURF1 - 0.3) { V2 seat = ROCK + V2{-0.02f, 0.085f}; s.turtle = s.turtle + (seat - s.turtle) * E(SURF1 - 0.3, PLACE, t); s.tAng *= 1 - E(SURF1 - 0.3, PLACE, t); }
    }
    // crane flies in and lands on the rock
    V2 land = ROCK + V2{0.14f, 0.1f};
    s.crane = V2{0.75f, 0.55f} + (land - V2{0.75f, 0.55f}) * E(CRANE0, CRANE1, t);
    s.crane.y += 0.05f * (float)std::sin(PI * E(CRANE0, CRANE1, t));
    s.craneFly = 1 - S(CRANE1 - 0.2, CRANE1 + 0.1, t);
    s.bow = (float)std::sin(PI * clampf((float)((t - BOW) / 0.9), 0, 1));
    s.wingOpen = S(WINGS, WINGS + 0.4, t);
    return s;
}

static void turtle(Ink& k, const St& s, V2 p, bool facingRight) {
    V2 q = rot(p - s.turtle, -s.tAng) * (1 / TS);
    if (!facingRight) q.x = -q.x;
    if (std::fabs(q.x) > 2.f || std::fabs(q.y) > 2.f) return;
    auto F = [&](float d, V3 col, float lw = 0.0028f) { k.fill(d * TS, col, lw); };
    float out = 1 - s.hide;
    float bowA = s.bow * 0.25f;
    // legs and tail (tucked when hiding)
    for (int i = 0; i < 2; i++) F(ell(q, V2{-0.45f + 0.8f * i, -0.08f + 0.1f * (1 - out)}, V2{0.16f * out + 0.02f, 0.1f * out + 0.02f}), {0.55f, 0.7f, 0.3f});
    // head
    if (out > 0.05f) {
        V2 hc{0.78f + 0.15f * out, 0.15f - bowA};
        float hd = ell(q, hc, V2{0.24f * out, 0.2f * out});
        float neck = sdSeg(q, {0.45f, 0.05f}, hc) - 0.12f * out;
        F(std::min(hd, neck), {0.6f, 0.75f, 0.32f});
        if (out > 0.6f) {
            V2 ec = hc + V2{0.06f, 0.06f};
            if (s.eye > 0.5f) { k.fill(sdCircle(q - ec, 0.06f) * TS, INK, 0); k.fill(sdCircle(q - ec - V2{0.02f, 0.02f}, 0.02f) * TS, {0.95f, 0.93f, 0.85f}, 0); }
            else k.line(sdSeg(q, ec - V2{0.06f, 0}, ec + V2{0.06f, 0}) * TS, 0.003f);
            float m = s.mouthO > 0.1f ? ell(q, hc + V2{0.15f, -0.07f}, V2{0.05f, 0.05f * s.mouthO + 0.01f}) : std::max(std::fabs(sdCircle(q - hc - V2{0.1f, 0.02f}, 0.1f)) - 0.012f, q.y - hc.y + 0.05f);
            k.fill(m * TS, s.mouthO > 0.1f ? V3{0.6f, 0.15f, 0.15f} : INK, 0);
            k.fill(sdCircle(q - hc - V2{0.0f, -0.07f}, 0.045f) * TS, {0.9f, 0.5f, 0.45f}, 0);
        }
    }
    // shell dome with key-block plates
    float dome = std::max(ell(q, V2{0, 0.0f}, V2{0.72f, 0.58f}), -q.y - 0.08f);
    F(dome, {0.25f, 0.5f, 0.3f});
    if (cover(dome * TS) > 0) {
        float plates = std::min({std::fabs(ell(q, V2{0, 0.2f}, V2{0.25f, 0.18f})), std::fabs(q.x + 0.42f + 0.1f * q.y) , std::fabs(q.x - 0.42f - 0.1f * q.y)});
        plates = std::max(plates, dome + 0.0f);
        k.line(std::max(plates * TS, dome * TS), 0.0028f);
        k.fill(std::max(ell(q, V2{0, 0.2f}, V2{0.25f, 0.18f}), dome) * TS, {0.35f, 0.62f, 0.35f}, 0);
    }
    float rim = std::max(std::fabs(q.y + 0.04f) - 0.06f, std::fabs(q.x) - 0.76f);
    F(rim, {0.7f, 0.6f, 0.3f});
}

static void crane(Ink& k, const St& s, V2 p) {
    constexpr float CS = 0.2f;
    V2 q = (p - s.crane) * (1 / CS);
    q.x = -q.x;   // faces left, toward the turtle
    if (std::fabs(q.x) > 2.5f || q.y > 2.f || q.y < -1.5f) return;
    auto F = [&](float d, V3 col, float lw = 0.0028f) { k.fill(d * CS, col, lw); };
    V3 white{0.96f, 0.94f, 0.88f};
    float bowA = s.bow * 0.5f;
    // legs
    if (s.craneFly < 0.9f) for (int i = 0; i < 2; i++) k.line(sdSeg(q, {-0.05f + 0.12f * i, -0.15f}, {-0.02f + 0.1f * i, -0.62f}) * CS, 0.003f);
    else for (int i = 0; i < 2; i++) k.line(sdSeg(q, {-0.4f, -0.05f - 0.05f * i}, {-1.0f, -0.1f - 0.05f * i}) * CS, 0.003f);
    // wings
    float fl = s.craneFly > 0.1f ? (float)std::sin(s.t * 7) : 0.f;
    float open = std::max(s.craneFly, s.wingOpen);
    for (int sg : {-1, 1}) {
        if (open < 0.05f && sg > 0) continue;
        V2 wq = rot(q - V2{0.0f, 0.15f}, -(0.3f + 1.1f * open + 0.5f * fl * s.craneFly) * (sg > 0 ? 1.f : -0.2f));
        float w = ell(wq, V2{0, 0.45f * open + 0.05f}, V2{0.22f, 0.5f * open + 0.15f});
        F(w, white);
        k.fill(std::max(w, -(wq.y - 0.75f * open - 0.05f)) * CS, INK, 0);
    }
    // tail, body
    V2 tl_[3] = {{-0.45f, 0.1f}, {-0.75f, -0.05f}, {-0.4f, -0.1f}};
    F(sdPoly(tl_, 3, q), INK, 0);
    F(ell(q, V2{0, 0.05f}, V2{0.48f, 0.24f}), white);
    // neck and head (bows forward)
    V2 nb{0.35f, 0.15f}, hd{0.45f + 0.35f * bowA, 0.85f - 0.55f * bowA};
    if (s.craneFly > 0.5f) hd = V2{0.95f, 0.3f};
    k.line(sdSeg(q, nb, hd) * CS, 0.012f);
    F(sdCircle(q - hd, 0.09f), INK, 0);
    F(sdCircle(q - hd - V2{0.0f, 0.06f}, 0.055f), {0.85f, 0.1f, 0.05f}, 0);
    V2 bk[3] = {hd + V2{0.06f, 0.03f}, hd + V2{0.06f, -0.04f}, hd + V2{0.38f, -0.06f - 0.2f * bowA}};
    F(sdPoly(bk, 3, q), {0.75f, 0.7f, 0.45f});
    k.fill(sdCircle(q - hd - V2{0.03f, 0.0f}, 0.022f) * CS, {0.95f, 0.9f, 0.8f}, 0);
}

static V3 pixel(const St& s, float x, float y) {
    V2 p{x, y}; float t = (float)s.t;
    float fib = 0.94f + 0.05f * noise(V2{x * 70.f, y * 900.f}) + 0.04f * noise(V2{x * 600.f, y * 600.f});
    Ink k;
    // bokashi sky: indigo at the top, dawn pink grows at the horizon
    float b = sstep(0.98f, 0.0f, y);
    V3 top = mix(V3{0.03f, 0.07f, 0.30f}, V3{0.2f, 0.15f, 0.4f}, s.sun);
    V3 paper = mix(V3{0.86f, 0.8f, 0.7f}, V3{1.0f, 0.75f, 0.6f}, s.sun);
    k.c = mix(top, paper, b);
    // rising red sun behind the mountain
    V2 sc{0.12f, -0.02f + 0.36f * s.sun};
    k.fill(sdCircle(p - sc, 0.12f), {0.88f, 0.08f, 0.04f}, 0);
    // clouds: flat bands with key lines
    for (int i = 0; i < 2; i++) {
        float cy = 0.55f + 0.18f * i, cx = -0.15f + 0.4f * i + 0.01f * t;
        float d = sdSeg(p, {cx - 0.2f, cy}, {cx + 0.2f, cy}) - 0.022f;
        d = std::min(d, sdSeg(p, {cx - 0.04f, cy + 0.035f}, {cx + 0.2f, cy + 0.035f}) - 0.018f);
        k.fill(d, {0.95f, 0.92f, 0.85f});
    }
    // mountain with zigzag snow
    {
        float m = std::max(std::fabs(x - 0.12f) * 1.15f + (y - 0.2f), -(y - SEA));
        k.fill(m, {0.3f, 0.38f, 0.55f});
        float snowLine = 0.11f + 0.025f * std::fabs(std::fmod(x * 22.f + 100.f, 2.f) - 1.f);
        k.fill(std::max(m, -(y - snowLine)), {0.97f, 0.96f, 0.92f}, 0);
    }
    // calm sea with seigaiha
    if (y < SEA + 0.01f) {
        float wb = sstep(SEA, SAND, y);
        V3 wc = mix(V3{0.25f, 0.48f, 0.72f}, V3{0.05f, 0.12f, 0.38f}, wb);
        float sh = 0.04f, sw = 0.09f, R = 0.05f, yy = y + t * 0.004f, best = -1;
        int row = (int)std::floor(yy / sh);
        for (int j = row + 2; j >= row - 1; j--) {
            float off = (j & 1) ? sw * 0.5f : 0.f, xc = std::round((x - off - t * 0.01f) / sw) * sw + off + t * 0.01f;
            float d = len(V2{x - xc, yy - j * sh}); if (d < R) best = d;
        }
        if (best >= 0) { float ring = std::fabs(std::fmod(best / R * 4.f, 1.f) - 0.5f); wc = mix(wc, mix(V3{0.8f, 0.88f, 0.95f}, V3{0.45f, 0.55f, 0.8f}, wb), sstep(0.36f, 0.48f, ring) * 0.7f); }
        k.fill(y - SEA, wc, 0.0025f);
    }
    // rock island
    {
        V2 q = p - ROCK;
        float r = std::max(ell(q, V2{0, -0.02f}, V2{0.2f, 0.11f}), -q.y - 0.06f);
        k.fill(r, {0.35f, 0.3f, 0.28f});
        k.fill(std::max(r, -(q.y - 0.045f - 0.01f * std::sin(q.x * 60.f))), {0.3f, 0.5f, 0.25f}, 0);
        k.line(std::max(std::fabs(q.x * 0.6f + q.y) - 0.0f, r) , 0.0025f);
        // a little pine on the rock
        V2 pt[3] = {ROCK + V2{-0.13f, 0.07f}, ROCK + V2{-0.03f, 0.07f}, ROCK + V2{-0.08f, 0.2f}};
        k.line(sdSeg(p, ROCK + V2{-0.08f, 0.04f}, ROCK + V2{-0.08f, 0.1f}), 0.008f, {0.35f, 0.22f, 0.1f});
        k.fill(sdPoly(pt, 3, p), {0.12f, 0.35f, 0.18f});
    }
    if (s.t > SURF1 - 0.3) turtle(k, s, p, false);
    if (s.t > CRANE0) crane(k, s, p);
    // sand foreground
    {
        float sd = y - (SAND - 0.03f + 0.015f * std::sin(x * 9.f));
        k.fill(sd, {0.88f, 0.76f, 0.52f});
        float dots = h2((int)std::floor(x * 160), (int)std::floor(y * 160));
        if (sd < 0 && dots > 0.93f) k.c = mix(k.c, V3{0.6f, 0.48f, 0.3f}, 0.7f);
    }
    if (s.t <= SURF1 - 0.3 && s.t < PICK - 0.25) turtle(k, s, p, false);
    // the great wave (front layer)
    if (s.amp > 0.01f) {
        float wy = waveY(s, x);
        float d = y - wy;
        if (d < 0.05f) {
            float depth = -d;
            V3 wc = mix(V3{0.22f, 0.45f, 0.72f}, V3{0.04f, 0.1f, 0.36f}, clampf(depth * 2.5f, 0, 1));
            // contour lines that follow the surface
            float stripe = std::fabs(std::fmod(depth * 30.f + 100.f, 1.f) - 0.5f);
            wc = mix(wc, V3{0.75f, 0.85f, 0.95f}, sstep(0.42f, 0.48f, stripe) * 0.6f * sstep(0.02f, 0.06f, depth));
            k.fill(d, wc);
            // foam crest with claw-like scallops
            float foamW = 0.035f + 0.02f * s.amp;
            float scal = 0.012f * std::fabs(std::sin(x * 70.f));
            float foam = std::max(d, -(d + foamW - scal));
            k.fill(foam, {0.97f, 0.96f, 0.9f}, 0.0022f);
        }
        // curling lip at the crest
        if (s.amp > 0.35f) {
            float top = waveY(s, s.xc);
            float lipR = 0.16f * clampf((s.amp - 0.35f) * 2.5f, 0, 1);
            V2 lc{s.xc - 0.7f * lipR, top - 0.62f * lipR};
            V2 q = p - lc;
            float outer = sdCircle(q, lipR), inner = sdCircle(q - V2{-0.25f * lipR, -0.32f * lipR}, 0.7f * lipR);
            float lip = std::max(outer, -inner);
            lip = std::max(lip, -(q.y + 0.35f * lipR) );          // keep the upper part: a hook
            if (lipR > 0.01f) {
                k.fill(lip, V3{0.18f, 0.4f, 0.7f});
                float edge = std::max(lip, -(outer + 0.022f));
                k.fill(edge, {0.97f, 0.96f, 0.9f}, 0.0022f);
                // claw fingers of foam curling off the lip
                for (int i = 0; i < 6; i++) {
                    float a = 2.4f + 0.28f * i;
                    V2 fc = lc + V2{std::cos(a), std::sin(a)} * (lipR * 1.02f);
                    k.fill(sdCircle(p - fc, 0.014f - 0.0012f * i), {0.97f, 0.96f, 0.9f}, 0.002f);
                    V2 fc2 = lc + V2{std::cos(a + 0.12f), std::sin(a + 0.12f)} * (lipR * 1.1f);
                    k.fill(sdCircle(p - fc2, 0.008f), {0.97f, 0.96f, 0.9f}, 0.0018f);
                }
            }
            // spray dots
            for (int i = 0; i < 18; i++) {
                V2 sp{s.xc - 0.15f + 0.3f * (float)rnd(i, 5), top + 0.02f + 0.12f * (float)rnd(i, 6) + 0.03f * std::sin(t * 4 + i)};
                k.fill(sdCircle(p - sp, 0.006f), {0.97f, 0.96f, 0.9f}, 0.0015f);
            }
        }
    }
    if (s.t >= PICK - 0.25 && s.t <= SURF1 - 0.3) turtle(k, s, p, false);
    V3 c = k.c * fib;
    float fr = std::max(std::fabs(x) - (A_ - 0.03f), std::fabs(y) - 0.97f);
    c = mix(c, V3{0.85f, 0.80f, 0.68f} * fib, cover(-fr));
    c = mix(c, INK, cover(std::fabs(fr) - 0.002f));
    return c;
}

int main(int argc, char** argv) { RAW_SRGB = true; return runFrames(argc, argv, 1, 1, prep, pixel); }
