// "Chand ka Safar" - flat explainer style (style 9): flat vector shapes with ink outlines, one character in the
// middle, top banner, pinned fact cards, Hinglish caption pill, sunburst for the big beats. Hindi voice-over in sound15.
// On-screen text: ./out15/render --texts | ./tools/textmask.sh out15/text.bin  (read at start-up).
#include "common.hpp"
#include "timeline15.hpp"
using namespace tl;

static float PXS = 960;  // pixels per unit (frame height = 2 units)
static inline float cov(float d) { return clampf(0.5f - d * PXS, 0, 1); }
static inline V3 hx(uint32_t h) { return {((h >> 16) & 255) / 255.f, ((h >> 8) & 255) / 255.f, (h & 255) / 255.f}; }
static inline float S(double a, double b, double t) { return (float)ss(a, b, t); }
static inline float E(double a, double b, double t) { return (float)ease(a, b, t); }
static inline float SP(double a, double d, double t) { return (float)spring(a, d, t); }
static inline float rbox(V2 p, V2 c, V2 h, float r) { return sdBox(p - c, V2{h.x - r, h.y - r}) - r; }

static const V3 INK = hx(0x1d1e2a), CREAM = hx(0xf1e9d4), RED = hx(0xd9473c), SAFF = hx(0xf39a2b), GRN = hx(0x2e9e4f),
                WHT = hx(0xfbfaf6), YEL = hx(0xf6c445), NAVY = hx(0x1b2340), GREY = hx(0xdadde5), DGREY = hx(0x4a4e5c),
                BLUE = hx(0x3f8fd8), LAND = hx(0x52b45d), MOONC = hx(0xc9cad3), CHAKRA = hx(0x1f3c88);
constexpr float OW = 0.0042f;  // ink outline width
static inline void fill(V3& c, float d, V3 col, float a = 1) { c = mix(c, col, cov(d) * a); }
static inline void ink(V3& c, float d, V3 col, float ow = OW) { c = mix(c, INK, cov(d - ow)); c = mix(c, col, cov(d)); }

// ---------------------------------------------------------------- text
struct TDef { int font, px; const char* s; };
enum {
    B0, B1, B2, B3, B4, B5, B6, B7,
    K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11,
    T_DIST, S_DIST, T_SPEED, S_SPEED, T_KMS, S_KMS, T_STAGE, S_STAGE, T_ROCK, S_ROCK,
    T_ORB, S_ORB, T_ENG, S_ENG, T_RETRO, S_RETRO, T_TOUCH, S_TOUCH, T_MIS, S_MIS,
    D1, D2, D3, N3, N2, N1, L_EARTH, L_MOON, L_KM, NT
};
static const TDef TX[NT] = {
    {0, 36, "EARTH SE CHAND TAK"}, {0, 36, "LAUNCH PAD - COUNTDOWN"}, {0, 36, "ESCAPE VELOCITY"}, {0, 36, "STAGE SEPARATION"},
    {0, 36, "EARTH ORBIT SE CHAND KI OR"}, {0, 36, "DEEP SPACE - 3 DIN"}, {0, 36, "CHAND PAR LANDING"}, {0, 36, "MISSION CHANDRA - SUCCESS"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 54, "CHAND KITNA DOOR HAI?"}, {0, 54, "3,84,400 KM DOOR!"}, {0, 54, "3... 2... 1... UDAAN!"}, {0, 54, "40,000 KM/H KI RAFTAAR!"},
    {0, 54, "KHAALI HISSE GIRA DO!"}, {0, 54, "DHARTI KA CHAKKAR, PHIR CHAND!"}, {0, 54, "3 DIN KA LAMBA SAFAR"},
    {0, 54, "ULTA ENGINE... SOFT LANDING!"}, {0, 54, "MISSION POORA!"}, {0, 50, "AAP CHAND PE KYA LE JAANA CHAHTE HO?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "DISTANCE"}, {0, 34, "3,84,400 KM"}, {0, 40, "SPEED"}, {0, 34, "40,000 KM/H"}, {0, 40, "11.2 KM"}, {0, 34, "HAR SECOND"},
    {0, 40, "STAGE 1"}, {0, 34, "KHAALI = ALAG"}, {0, 40, "ROCKET"}, {0, 34, "HALKA = TEZ"},
    {0, 40, "EARTH ORBIT"}, {0, 34, "1 CHAKKAR"}, {0, 40, "ENGINE ON"}, {0, 34, "CHAND KI OR"},
    {0, 40, "RETRO BURN"}, {0, 34, "ULTA ENGINE"}, {0, 40, "TOUCHDOWN"}, {0, 34, "SPEED: 0"},
    {0, 46, "MISSION"}, {0, 40, "SUCCESSFUL!"},
    {0, 40, "DIN 1"}, {0, 40, "DIN 2"}, {0, 40, "DIN 3"}, {0, 190, "3"}, {0, 190, "2"}, {0, 190, "1"},
    {0, 36, "EARTH"}, {0, 36, "MOON"}, {0, 36, "3,84,400 KM"},
};
struct Mask { int w = 0, h = 0; std::vector<uint8_t> a; };
static std::vector<Mask> MK;
static bool loadText(const char* fn) {
    FILE* f = std::fopen(fn, "rb");
    if (!f) return false;
    for (int i = 0; i < NT; i++) {
        Mask m; int32_t wh[2];
        if (std::fread(wh, 4, 2, f) != 2) { std::fclose(f); return false; }
        m.w = wh[0]; m.h = wh[1]; m.a.resize((size_t)m.w * m.h);
        if (std::fread(m.a.data(), 1, m.a.size(), f) != m.a.size()) { std::fclose(f); return false; }
        MK.push_back(std::move(m));
    }
    std::fclose(f);
    return true;
}
static inline float tw(int id) { return MK[id].w / 960.f; }  // width in units at scale 1
static inline float th(int id) { return MK[id].h / 960.f; }
static void text(V3& c, V2 p, int id, V2 ctr, float sc, V3 col, float al = 1) {
    if (sc <= 0.01f || al <= 0) return;
    const Mask& m = MK[id];
    float x = (p.x - ctr.x) * 960 / sc + m.w * 0.5f - 0.5f, y = (ctr.y - p.y) * 960 / sc + m.h * 0.5f - 0.5f;
    if (x < -1 || y < -1 || x > m.w || y > m.h) return;
    int x0 = (int)std::floor(x), y0 = (int)std::floor(y);
    float fx = x - x0, fy = y - y0;
    auto at = [&](int xx, int yy) -> float { return (xx < 0 || yy < 0 || xx >= m.w || yy >= m.h) ? 0.f : m.a[(size_t)yy * m.w + xx] / 255.f; };
    float a = mixf(mixf(at(x0, y0), at(x0 + 1, y0), fx), mixf(at(x0, y0 + 1), at(x0 + 1, y0 + 1), fx), fy);
    c = mix(c, col, a * al);
}

// ---------------------------------------------------------------- UI pieces (reference look)
static void banner(V3& c, V2 p, int id, float pop) {
    float s = 0.7f + 0.3f * pop;
    V2 h{(tw(id) * 0.5f + 0.03f) * s, 0.026f * s};
    float d = rbox(p, {0, 0.80f}, h, h.y);
    ink(c, d, NAVY, 0.003f);
    fill(c, std::fabs(d + 0.006f) - 0.0012f, hx(0x3c4a7a));
    text(c, p, id, {0, 0.80f}, s, SAFF);
}
static void card(V3& c, V2 p, V2 ctr, int t1, int t2, V3 subCol, float pop) {
    if (pop <= 0.001f) return;
    float s = pop;
    V2 h{0.2f * s, 0.07f * s};
    fill(c, rbox(p, ctr + V2{0.007f, -0.01f}, h, 0.012f * s) - 0.004f, V3{0, 0, 0}, 0.35f);
    ink(c, rbox(p, ctr, h, 0.012f * s), CREAM, 0.003f);
    ink(c, sdCircle(p - (ctr + V2{0, h.y - 0.014f * s}), 0.008f * s), hx(0x8b8f9c), 0.002f);
    text(c, p, t1, ctr + V2{0, 0.012f * s}, s, INK);
    text(c, p, t2, ctr + V2{0, -0.034f * s}, s, subCol);
}
static void caption(V3& c, V2 p, int id, float pop) {
    float s = 0.86f + 0.14f * pop;
    V2 ctr{0, -0.56f}, h{(tw(id) * 0.5f + 0.04f) * s, 0.048f * s};
    fill(c, rbox(p, ctr + V2{0.006f, -0.009f}, h, 0.014f) - 0.004f, V3{0, 0, 0}, 0.4f);
    ink(c, rbox(p, ctr, h, 0.014f), CREAM, 0.0035f);
    ink(c, rbox(p, ctr + V2{-h.x + 0.035f, h.y}, {0.024f, 0.0065f}, 0.004f), SAFF, 0.002f);
    ink(c, rbox(p, ctr + V2{h.x - 0.035f, h.y}, {0.024f, 0.0065f}, 0.004f), GRN, 0.002f);
    text(c, p, id, ctr, s, INK);
}
static void pill(V3& c, V2 p, V2 ctr, int id, bool on, float pop) {
    float s = 0.85f + 0.15f * pop;
    V2 h{0.085f * s, 0.03f * s};
    ink(c, rbox(p, ctr, h, h.y), on ? GRN : hx(0x3a3f55), 0.0025f);
    text(c, p, id, ctr, s * 0.9f, on ? WHT : hx(0x8a90a8));
}

// ---------------------------------------------------------------- world pieces
static void stars(V3& c, V2 p, V2 scroll, float amt, float streak = 0, float tw_ = 0) {
    if (amt <= 0) return;
    for (int layer = 0; layer < 2; layer++) {
        float cell = layer ? 0.07f : 0.045f;
        V2 q = p + scroll * (layer ? 1.0f : 0.55f);
        int ix = (int)std::floor(q.x / cell), iy = (int)std::floor(q.y / cell);
        for (int oy = -1; oy <= 1; oy++) for (int ox = -1; ox <= 1; ox++) {
            int cx = ix + ox, cy = iy + oy;
            float r = h2(cx * 3 + layer, cy);
            if (r > 0.55f) continue;
            V2 sp{(cx + h2(cx, cy * 7 + 1)) * cell, (cy + h2(cx * 5 + 2, cy)) * cell};
            float rad = (0.0018f + 0.003f * h2(cx + 9, cy + 4)) * (layer ? 1.2f : 0.8f);
            float d = streak > 0 ? sdSeg(q, sp, sp + V2{streak * (layer ? 1.f : 0.5f), 0}) - rad : len(q - sp) - rad;
            float tw2 = 0.65f + 0.35f * std::sin(tw_ * (3 + 4 * r) + r * 40);
            fill(c, d, WHT, amt * tw2);
        }
    }
}
static void earth(V3& c, V2 p, V2 ctr, float r, double t, float glow = 1) {
    float d = len(p - ctr) - r;
    if (d > 0.06f) return;
    fill(c, d - 0.025f * r / 0.2f, hx(0x6fb6ff), 0.18f * glow);
    ink(c, d, BLUE);
    if (d < 0) {
        V2 q = (p - ctr) * (1 / r);
        float n = fbm(V2{q.x * 1.8f + (float)t * 0.06f + 3.1f, q.y * 1.8f + 7.2f}, 4);
        float land = n - 0.52f;
        fill(c, -land * r * 0.12f, LAND);
        float cl = fbm(V2{q.x * 2.6f - (float)t * 0.04f, q.y * 4.0f + 1.3f}, 3) - 0.62f;
        fill(c, -cl * r * 0.1f, WHT, 0.85f);
        float sh = sstep(0.1f, 0.9f, -(q.x * 0.55f + q.y * 0.35f)) * 0.28f;  // flat two-tone shading
        c = c * (1 - sh * (len(q) < 1 ? 1.f : 0.f));
        fill(c, std::fabs(d) - OW * 0.5f, INK);
    }
}
static void moon(V3& c, V2 p, V2 ctr, float r) {
    float d = len(p - ctr) - r;
    if (d > 0.02f) return;
    ink(c, d, MOONC);
    if (d < 0) {
        static const float CR[6][3] = {{-0.35f, 0.3f, 0.22f}, {0.3f, 0.4f, 0.14f}, {0.1f, -0.35f, 0.26f}, {-0.45f, -0.3f, 0.12f}, {0.5f, -0.1f, 0.1f}, {-0.05f, 0.05f, 0.09f}};
        V2 q = (p - ctr) * (1 / r);
        for (auto& k : CR) fill(c, (len(q - V2{k[0], k[1]}) - k[2]) * r, hx(0xa6a8b6));
        c = c * (1 - 0.18f * sstep(0.2f, 1.0f, q.x * 0.6f - q.y * 0.4f));
    }
}
static void sunburst(V3& c, V2 p, V2 ctr, float rot_, float amt, float R = 1.0f) {
    if (amt <= 0) return;
    V2 q = p - ctr;
    float r = len(q), a = std::atan2(q.y, q.x) + rot_;
    constexpr int N = 18;
    float seg = 2 * (float)PI / N, k = std::fmod(a / seg + 100.f, 1.f);
    float d = (std::fabs(k - 0.5f) - 0.24f) * seg * r;
    float fade = 1 - sstep(R * 0.7f, R, r);
    fill(c, d, YEL, amt * fade * sstep(0.02f, 0.08f, r) * 0.95f);
}
// flame pointing -y from y0 (local units)
static float flameD(V2 q, float y0, float w, float L) {
    q.y -= y0;
    if (q.y > 0) return len(q) - w;
    float h = -q.y / L;
    if (h >= 1) return len(q + V2{0, L});
    return std::fabs(q.x) - w * std::pow(1 - h, 0.75f) * (1 - 0.15f * h);
}
struct Rk { V2 pos; float ang = 0, sc = 0.6f, flame = 0, legs = 0; bool booster = true, happy = false; float blink = 0; V2 look{0, 0}; };
static void booster(V3& c, V2 p, V2 ctr, float ang, float sc, float flame, double t) {
    V2 q = rot(p - ctr, -ang) * (1 / sc);
    if (std::fabs(q.x) > 0.3f || q.y > 0.2f || q.y < -0.2f - 0.8f * flame) return;
    if (flame > 0) {
        float fl = 1 + 0.08f * std::sin((float)t * 47) + 0.05f * std::sin((float)t * 83);
        float L = 0.42f * flame * fl;
        fill(c, flameD(q, -0.18f, 0.085f, L) * sc, hx(0xff7a1c));
        fill(c, flameD(q, -0.18f, 0.055f, L * 0.68f) * sc, hx(0xffd347));
        fill(c, flameD(q, -0.18f, 0.028f, L * 0.36f) * sc, WHT);
    }
    V2 qa{std::fabs(q.x), q.y};
    const V2 fin[4] = {{0.11f, 0.05f}, {0.23f, -0.11f}, {0.23f, -0.19f}, {0.11f, -0.1f}};
    ink(c, sdPoly(fin, 4, qa) * sc, RED);
    const V2 noz[4] = {{-0.07f, -0.1f}, {0.07f, -0.1f}, {0.1f, -0.19f}, {-0.1f, -0.19f}};
    ink(c, sdPoly(noz, 4, q) * sc, DGREY);
    float db = rbox(q, {0, 0}, {0.13f, 0.12f}, 0.02f);
    ink(c, db * sc, GREY);
    fill(c, std::max(db, std::fabs(q.y - 0.04f) - 0.02f) * sc, SAFF);
    fill(c, std::max(db, std::fabs(q.y + 0.04f) - 0.02f) * sc, GRN);
    fill(c, (std::fabs(len(q) - 0.012f) - 0.003f) * sc, CHAKRA);
    fill(c, std::fabs(db) * sc - OW * 0.5f, INK);
}
static void rocket(V3& c, V2 p, const Rk& r, double t) {
    V2 q = rot(p - r.pos, -r.ang) * (1 / r.sc);
    if (std::fabs(q.x) > 0.36f || q.y > 0.48f || q.y < -0.55f - 0.9f * r.flame) return;
    float sc = r.sc;
    if (!r.booster && r.flame > 0) {
        float fl = 1 + 0.08f * std::sin((float)t * 51) + 0.05f * std::sin((float)t * 77);
        float L = 0.34f * r.flame * fl;
        fill(c, flameD(q, -0.19f, 0.07f, L) * sc, hx(0xff7a1c));
        fill(c, flameD(q, -0.19f, 0.045f, L * 0.68f) * sc, hx(0xffd347));
        fill(c, flameD(q, -0.19f, 0.022f, L * 0.36f) * sc, WHT);
    }
    if (r.legs > 0) {
        for (int s = -1; s <= 1; s += 2) {
            V2 a{s * 0.1f, -0.06f}, b{s * (0.11f + 0.12f * r.legs), -0.06f - 0.16f * r.legs};
            ink(c, (sdSeg(q, a, b) - 0.014f) * sc, hx(0x9aa0b0));
            ink(c, rbox(q, b, {0.035f, 0.01f}, 0.008f) * sc, DGREY);
        }
    }
    if (r.booster) booster(c, p, r.pos + rot(V2{0, -0.3f * sc}, r.ang), r.ang, sc, r.flame, t);
    else {
        const V2 noz[4] = {{-0.06f, -0.12f}, {0.06f, -0.12f}, {0.08f, -0.195f}, {-0.08f, -0.195f}};
        ink(c, sdPoly(noz, 4, q) * sc, DGREY);
    }
    const V2 nose[3] = {{-0.13f, 0.15f}, {0.13f, 0.15f}, {0.0f, 0.42f}};
    ink(c, (sdPoly(nose, 3, q) - 0.012f) * sc, RED);
    float db = rbox(q, {0, 0.02f}, {0.13f, 0.155f}, 0.03f);
    ink(c, db * sc, WHT);
    fill(c, std::max(db, -(q.x - 0.07f)) * sc, hx(0xe4e2dc));  // flat side shade
    // window
    ink(c, (len(q - V2{0, 0.085f}) - 0.07f) * sc, hx(0x6b7080));
    fill(c, (len(q - V2{0, 0.085f}) - 0.05f) * sc, hx(0x7fd0ff));
    fill(c, (len(q - V2{-0.018f, 0.104f}) - 0.014f) * sc, WHT, 0.9f);
    // face
    for (int s = -1; s <= 1; s += 2) {
        V2 e{s * 0.048f, -0.035f};
        if (r.happy) {
            V2 k = q - e - V2{0, -0.012f};
            float d = (k.y > -0.004f) ? std::fabs(len(k) - 0.022f) - 0.0065f : 1.f;
            fill(c, d * sc, INK);
        } else {
            V2 k = q - e; k.y /= std::max(0.08f, 1 - r.blink);
            ink(c, (len(k) - 0.024f) * sc, WHT, 0.003f);
            fill(c, (len(k - r.look * 0.008f - V2{0, -0.002f}) - 0.012f) * sc, INK);
            fill(c, (len(k - r.look * 0.008f - V2{-0.004f, 0.004f}) - 0.004f) * sc, WHT);
        }
        fill(c, (len(q - V2{s * 0.088f, -0.072f}) - 0.018f) * sc, hx(0xf39aa0), 0.7f);
    }
    V2 m = q - V2{0, -0.07f};
    float sm = (m.y < -0.004f) ? std::fabs(len(m) - (r.happy ? 0.035f : 0.026f)) - 0.006f : 1.f;
    fill(c, sm * sc, INK);
}
static void flag(V3& c, V2 p, V2 base, float h, double t) {
    if (h <= 0.01f) return;
    V2 top = base + V2{0, 0.42f * h};
    ink(c, sdSeg(p, base, top) - 0.006f, hx(0xb8bcc8), 0.003f);
    V2 q = p - top;
    float u = q.x / 0.17f;
    if (u < -0.05f || u > 1.05f) return;
    float wave = 0.008f * std::sin(u * 7 - (float)t * 6) * u;
    float y = q.y - wave + 0.055f;
    float d = sdBox(V2{q.x - 0.085f, y}, V2{0.085f * h, 0.055f * h});
    ink(c, d, WHT, 0.003f);
    fill(c, std::max(d, -(y - 0.0183f)), SAFF);
    fill(c, std::max(d, (y + 0.0183f)), GRN);
    fill(c, std::fabs(len(V2{q.x - 0.085f, y}) - 0.012f) - 0.0025f, CHAKRA);
}
static void moonGround(V3& c, V2 p, float gy) {
    float hor = gy + 0.025f * std::sin(p.x * 5.f + 1.f) + 0.012f * std::sin(p.x * 13.f);
    float d = p.y - hor;
    ink(c, d, hx(0xa9aab8));
    if (d < 0) {
        static const float CR[5][3] = {{-0.38f, -0.55f, 0.07f}, {0.3f, -0.5f, 0.09f}, {-0.05f, -0.8f, 0.11f}, {0.45f, -0.85f, 0.06f}, {-0.45f, -0.9f, 0.08f}};
        for (auto& k : CR) {
            V2 e{(p.x - k[0]) / k[2], (p.y - (gy + k[1] * 0.5f + 0.15f)) / (k[2] * 0.35f)};
            float de = (len(e) - 1) * k[2] * 0.35f;
            ink(c, de, hx(0x8f90a2), 0.003f);
            fill(c, (len(e + V2{0, 0.35f}) - 0.8f) * k[2] * 0.35f, hx(0x7d7e90));
        }
    }
}

// ---------------------------------------------------------------- per-frame state
struct St {
    double t; int sc; float lt, push;
    Rk rk; bool rkBehind = false;
    V2 bPos; float bAng = 0, bSc = 0; bool bFree = false;
    int cap; float capPop;
    float card1, card2, pdist;
};
static int sceneOf(double t) { int s = 0; for (int i = 0; i < 8; i++) if (t >= SC[i]) s = i; return s; }
static const double CAPT[12] = {0.0, KYA2, DIST, SC[1] + 0.05, SC[2], SC[3], SC[4], SC[5], SC[6], SC[7], ASK, COMMENT};
static const float RX = 0.33f, RY = 0.2f;
static const V2 OC{0, -0.08f}, MOONP{0.36f, 0.42f};
static V2 bez(V2 a, V2 b, V2 c2, float u) { return a * ((1 - u) * (1 - u)) + b * (2 * u * (1 - u)) + c2 * (u * u); }

static St prep(int f) {
    St s{}; double t = f / 24.0; s.t = t;
    s.sc = sceneOf(t); s.lt = (float)(t - SC[s.sc]);
    s.push = s.sc == 0 ? 0.f : 1 - E(SC[s.sc], SC[s.sc] + 0.4, t);
    s.cap = 0; for (int i = 0; i < 12; i++) if (t >= CAPT[i]) s.cap = i;
    s.capPop = SP(CAPT[s.cap], 0.6, t); if (s.cap == 0) s.capPop = 1;
    Rk& r = s.rk;
    r.blink = std::fmod(t, 2.7) < 0.12 ? (float)std::sin(PI * std::fmod(t, 2.7) / 0.12) : 0.f;
    switch (s.sc) {
    case 0:
        r.pos = {-0.17f, 0.155f}; r.sc = 0.16f; r.look = {0.7f, 0.7f};
        s.pdist = SP(DIST, 0.7, t); s.card1 = SP(DIST + 0.1, 0.7, t);
        break;
    case 1: {
        r.pos = {0.07f, -0.116f}; r.sc = 0.62f; r.look = {-0.3f, 1};
        r.flame = S(C1 + 0.1, LIFT, t) * 0.45f + S(LIFT, LIFT + 0.25, t) * 0.75f;
        if (t > LIFT) r.pos.y += 2.4f * sq((float)(t - LIFT));
        if (t > C1 && t < LIFT + 0.4) r.pos.x += 0.004f * std::sin((float)t * 90);
        break; }
    case 2:
        r.pos = {0.0f, -0.05f + 0.012f * (float)std::sin(t * 3.1)}; r.ang = 0.03f * (float)std::sin(t * 2.3); r.sc = 0.62f;
        r.flame = 1.25f; r.look = {0, 1};
        s.card1 = SP(V[2] + 0.3, 0.7, t); s.card2 = SP(V[2] + 1.6, 0.7, t);
        break;
    case 3: {
        r.pos = {0.0f, 0.1f + 0.12f * S(SEP, SC[4], t)}; r.sc = 0.62f; r.look = {0, -1};
        r.booster = t < SEP; r.flame = t < SEP - 0.25 ? 1.0f : (t < SEP + 0.2 ? 0.f : S(SEP + 0.2, SEP + 0.5, t) * 0.9f);
        if (t >= SEP) {
            float dt = (float)(t - SEP);
            s.bFree = true; s.bSc = r.sc * (1 - 0.35f * std::min(1.f, dt / 1.4f));
            s.bPos = V2{0.0f, 0.1f - 0.3f * r.sc} + V2{0.05f * dt, -0.12f * dt - 0.35f * dt * dt};
            s.bAng = 0.9f * dt;
        }
        s.card1 = SP(SEP - 0.05, 0.7, t); s.card2 = SP(SEP + 0.55, 0.7, t);
        break; }
    case 4: {
        r.booster = false; r.sc = 0.2f; r.look = {1, 0};
        float th0 = -(float)PI / 2, th1 = 2 * (float)PI;
        if (t < TLI) {
            float u = (float)std::clamp((t - SC[4] - 0.1) / (TLI - SC[4] - 0.1), 0.0, 1.0);
            u = u * 0.85f + 0.15f * u * u;
            float th = th0 + (th1 - th0) * u;
            r.pos = OC + V2{RX * std::cos(th), RY * std::sin(th)};
            V2 tg{-RX * std::sin(th), RY * std::cos(th)};
            r.ang = std::atan2(-tg.x, tg.y);
            s.rkBehind = std::sin(th) > 0.15f;
        } else {
            float u = E(TLI, SC[5] + 0.05, t);
            V2 a = OC + V2{RX, 0}, b{0.42f, 0.22f}, d = MOONP + V2{-0.03f, -0.07f};
            r.pos = bez(a, b, d, u);
            V2 tg = (b - a) * (2 * (1 - u)) + (d - b) * (2 * u);
            r.ang = std::atan2(-tg.x, tg.y); r.sc = 0.2f * (1 - 0.35f * u);
            r.flame = S(TLI, TLI + 0.15, t) * 1.1f;
        }
        s.card1 = SP(SC[4] + 0.35, 0.7, t); s.card2 = SP(TLI, 0.7, t);
        break; }
    case 5:
        r.booster = false; r.sc = 0.5f; r.ang = -(float)PI / 2; r.look = {0, 1};
        r.pos = {0.02f, 0.02f + 0.015f * (float)std::sin(t * 2.4)};
        break;
    case 6: {
        r.booster = false; r.sc = 0.6f; r.look = {0, -1};
        float yl = -0.36f + 0.22f * 0.6f;
        r.pos = {-0.02f, mixf(0.75f, yl, E(SC[6], TOUCH, t))};
        r.legs = E(SC[6] + 0.5, SC[6] + 1.1, t);
        r.flame = 0.9f * (1 - S(TOUCH - 0.12, TOUCH, t));
        r.flame = std::min(r.flame, std::max(0.f, (r.pos.y - 0.19f * r.sc + 0.345f) / (0.34f * r.sc * 1.13f)));
        if (t > TOUCH && t < TOUCH + 0.25) r.pos.y -= 0.01f * (float)std::sin(PI * (t - TOUCH) / 0.25);
        s.card1 = SP(V[6] + 0.2, 0.7, t); s.card2 = SP(TOUCH, 0.7, t);
        break; }
    case 7: {
        r.booster = false; r.sc = 0.6f; r.legs = 1; r.happy = true;
        float yl = -0.36f + 0.22f * 0.6f;
        float hop = 0;
        for (double h0 : {SC[7] + 0.15, SC[7] + 0.75}) if (t > h0 && t < h0 + 0.45) hop = 0.05f * (float)std::sin(PI * (t - h0) / 0.45);
        r.pos = {-0.1f, yl + hop};
        if (t >= ASK) { r.happy = false; r.look = {0.2f, -0.6f}; }
        s.card1 = SP(SC[7] + 0.2, 0.7, t);
        break; }
    }
    return s;
}

// ---------------------------------------------------------------- picture
static V3 pixel(const St& s, float x, float y) {
    double t = s.t;
    V2 P{x, y};
    float z = 1 + 0.07f * s.push + (s.sc == 0 ? 0.1f * E(0.0, SC[1], t) : 0.f);
    V2 p{x / z, (y - 0.05f) / z + 0.05f};
    V3 c;
    float vg = 1;
    switch (s.sc) {
    case 0: {
        c = mix(hx(0x0f1230), hx(0x252a55), sstep(0.9f, -1.0f, p.y));
        stars(c, p, {(float)t * 0.01f, 0}, 0.9f, 0, (float)t);
        float in = (float)spring(-0.15, 0.8, t);
        earth(c, p, {-0.17f, -0.13f}, 0.24f * (0.9f + 0.1f * in), t);
        moon(c, p, {0.25f, 0.37f}, 0.095f * (0.9f + 0.1f * in));
        // dashed path Earth -> Moon
        V2 a{-0.07f, 0.15f}, b{0.19f, 0.3f};
        float u = E(KYA2, DIST, t);
        V2 ab = b - a; float L = len(ab), k = clampf(dot(p - a, ab) / (L * L), 0, u);
        float dd = len(p - (a + ab * k)) - 0.0045f;
        float dash = std::fmod(k * L / 0.022f + 10.f, 1.f);
        if (dash < 0.55f && u > 0) fill(c, dd, YEL);
        rocket(c, p, s.rk, t);
        text(c, p, L_EARTH, {-0.17f, -0.42f}, 1, hx(0xbfd6ff));
        text(c, p, L_MOON, {0.25f, 0.24f}, 1, hx(0xd8d9e6));
        if (s.pdist > 0) {
            V2 m = (a + b) * 0.5f + V2{0.07f, -0.05f};
            float sc = s.pdist;
            ink(c, rbox(p, m, {(tw(L_KM) * 0.5f + 0.022f) * sc, 0.028f * sc}, 0.028f * sc), YEL, 0.003f);
            text(c, p, L_KM, m, sc, INK);
        }
        break; }
    case 1: {
        c = mix(hx(0x1c2450), hx(0x5a3f76), sstep(0.8f, -0.45f, p.y));
        stars(c, p, {0, 0}, 0.6f * sstep(-0.1f, 0.6f, p.y), 0, (float)t);
        fill(c, p.y + 0.3f - 0.06f * std::sin(p.x * 4 + 1) - 0.03f * std::sin(p.x * 11), hx(0x2c2f52));
        ink(c, p.y + 0.42f, hx(0x343a4f));
        // tower
        for (int sgn = -1; sgn <= 1; sgn += 2) ink(c, sdSeg(p, {-0.27f + sgn * 0.045f, -0.42f}, {-0.27f + sgn * 0.045f, 0.2f}) - 0.009f, hx(0xc9503f), 0.003f);
        for (int i = 0; i < 8; i++) {
            float y0 = -0.42f + i * 0.0775f;
            ink(c, sdSeg(p, {-0.315f, y0}, {-0.225f, y0 + 0.0775f}) - 0.004f, hx(0xc9503f), 0.002f);
        }
        ink(c, sdSeg(p, {-0.225f, 0.05f}, {-0.03f, 0.05f}) - 0.008f, hx(0x9aa0b0), 0.003f);
        ink(c, rbox(p, {0.07f, -0.43f}, {0.2f, 0.025f}, 0.008f), hx(0x7d8396));
        // smoke behind rocket
        if (t > C1 + 0.2) {
            for (int i = 0; i < 9; i++) {
                float a0 = (float)(C1 + 0.2 + i * 0.07);
                if (t < a0) continue;
                float g = std::min(1.f, (float)(t - a0) / 0.7f);
                float sx = (i % 2 ? 1.f : -1.f) * (0.05f + 0.035f * i) * g;
                ink(c, len(p - V2{0.07f + sx, -0.42f + 0.02f * i * g}) - (0.04f + 0.05f * g), hx(0xe9e6ee), 0.003f);
            }
        }
        rocket(c, p, s.rk, t);
        if (t < LIFT) {
            int id = t < C2 ? N3 : (t < C1 ? N2 : N1);
            double t0 = t < C2 ? C3 : (t < C1 ? C2 : C1);
            float pp = SP(t0, 0.5, t);
            if (t >= C3 - 0.05) {
                ink(c, len(p - V2{0.0f, 0.46f}) - 0.12f * pp, SAFF);
                text(c, p, id, {0.0f, 0.46f}, pp, WHT);
            }
        }
        break; }
    case 2: {
        float u = clampf(s.lt / (float)(SC[3] - SC[2]), 0, 1);
        c = mix(mix(hx(0x4d8fe0), hx(0x101336), u), mix(hx(0xa6d1f5), hx(0x232858), u), sstep(0.9f, -1.0f, p.y));
        stars(c, p, {0, (float)t * 0.3f}, sstep(0.45f, 0.9f, u), 0, (float)t);
        sunburst(c, p, s.rk.pos + V2{0, 0.05f}, (float)t * 0.4f, 0.18f * s.card1, 1.1f);
        for (int i = 0; i < 7; i++) {
            float cy = 1.5f - std::fmod((float)rnd(i, 3) * 3.0f + s.lt * 1.3f, 3.0f);
            float cx = ((float)rnd(i, 5) - 0.5f) * 1.2f, w = 0.08f + 0.06f * (float)rnd(i, 7);
            float d = std::min({len(p - V2{cx, cy}) - w, len(p - V2{cx - w, cy - w * 0.3f}) - w * 0.7f, len(p - V2{cx + w, cy - w * 0.25f}) - w * 0.75f, rbox(p, {cx, cy - w * 0.55f}, {w * 1.6f, w * 0.45f}, w * 0.44f)});
            float ca = 1 - S(0.45, 0.75, u);  // clouds thin out as the sky goes dark
            c = mix(c, INK, cov(d - 0.003f) * ca); c = mix(c, WHT, cov(d) * ca);
        }
        for (int i = 0; i < 16; i++) {
            float lx = ((float)rnd(i, 11) - 0.5f) * 1.1f, ly = 1.2f - std::fmod((float)rnd(i, 13) * 2.4f + s.lt * 3.2f, 2.4f);
            fill(c, sdSeg(p, {lx, ly}, {lx, ly + 0.16f}) - 0.0022f, WHT, 0.45f);
        }
        rocket(c, p, s.rk, t);
        break; }
    case 3: {
        c = mix(hx(0x0c0f28), hx(0x1e2350), sstep(0.9f, -0.6f, p.y));
        stars(c, p, {0, (float)t * 0.05f}, 0.9f, 0, (float)t);
        V2 ec{0, -1.75f}; float er = 1.25f;
        fill(c, len(p - ec) - er - 0.05f, hx(0x6fb6ff), 0.25f);
        earth(c, p, ec, er, t * 0.3, 0);
        rocket(c, p, s.rk, t);
        if (s.bFree) booster(c, p, s.bPos, s.bAng, s.bSc, 0, t);
        if (t >= SEP && t < SEP + 0.5) {
            float g = (float)(t - SEP) / 0.5f;
            V2 at{0.0f, 0.1f - 0.19f * 0.62f};
            fill(c, std::fabs(len(p - at) - 0.05f - 0.2f * g) - 0.008f * (1 - g), WHT, 1 - g);
            for (int i = 0; i < 8; i++) {
                V2 dir = rot(V2{1, 0}, i * (float)PI / 4 + 0.3f);
                fill(c, len(p - at - dir * (0.08f + 0.22f * g)) - 0.012f * (1 - g), YEL, 1 - g);
            }
        }
        break; }
    case 4: {
        c = mix(hx(0x0c0f28), hx(0x1e2350), sstep(0.9f, -0.8f, p.y));
        stars(c, p, {(float)t * 0.01f, 0}, 0.9f, 0, (float)t);
        moon(c, p, MOONP, 0.06f);
        // orbit dots
        V2 e{(p.x - OC.x) / RX, (p.y - OC.y) / RY};
        float de = (len(e) - 1) * std::min(RX, RY);
        float ang = std::atan2(e.y, e.x);
        if (std::fmod(ang / (2 * (float)PI) * 60 + 100, 1.f) < 0.5f) fill(c, std::fabs(de) - 0.0028f, hx(0x9fb3ff), 0.8f);
        if (s.rkBehind) rocket(c, p, s.rk, t);
        earth(c, p, OC, 0.2f, t);
        if (t >= TLI) {  // dotted trail to the Moon
            V2 a = OC + V2{RX, 0}, b{0.42f, 0.22f}, d = MOONP + V2{-0.03f, -0.07f};
            float u = E(TLI, SC[5] + 0.05, t);
            for (int i = 0; i < 24; i++) {
                float ui = i / 24.f;
                if (ui > u - 0.04f) break;
                fill(c, len(p - bez(a, b, d, ui)) - 0.004f, YEL, 0.9f);
            }
        }
        if (!s.rkBehind) rocket(c, p, s.rk, t);
        break; }
    case 5: {
        float u = clampf(s.lt / (float)(SC[6] - SC[5]), 0, 1);
        c = mix(hx(0x0a0c22), hx(0x1a1e46), sstep(0.9f, -0.9f, p.y));
        stars(c, p, {(float)t * 0.9f, 0}, 1.0f, 0.05f, (float)t);
        earth(c, p, {-0.5f - 0.15f * u, -0.32f}, 0.15f * (1 - 0.45f * u), t);
        moon(c, p, {0.52f - 0.04f * u, 0.3f}, 0.06f + 0.07f * u);
        for (int i = 0; i < 6; i++) {  // speed streaks behind the coasting rocket
            float ly = -0.08f + 0.035f * i + 0.01f * (float)std::sin(t * 3 + i);
            float lx = -0.25f - std::fmod(s.lt * 1.6f + (float)rnd(i, 21), 1.f) * 0.3f;
            fill(c, sdSeg(p, {lx, ly}, {lx - 0.12f, ly}) - 0.0025f, WHT, 0.5f);
        }
        rocket(c, p, s.rk, t);
        break; }
    case 6: case 7: {
        c = mix(hx(0x07081a), hx(0x1a1c3c), sstep(0.9f, -0.4f, p.y));
        stars(c, p, {0, 0}, 0.9f, 0, (float)t);
        earth(c, p, {-0.32f, 0.42f}, 0.07f, t);
        if (s.sc == 7) sunburst(c, p, s.rk.pos + V2{0, 0.06f}, (float)t * 0.35f, SP(SC[7], 0.8, t), 1.25f);
        moonGround(c, p, -0.36f);
        if (s.sc == 7) flag(c, p, {0.24f, -0.37f}, SP(FLAG, 0.8, t), t);
        rocket(c, p, s.rk, t);
        // dust: blown by the retro engine, then the touchdown puff
        if (s.sc == 6) {
            float near_ = S(TOUCH - 0.9, TOUCH - 0.2, t);
            float g = t > TOUCH ? std::min(1.f, (float)(t - TOUCH) / 1.2f) : 0.f;
            for (int i = 0; i < 10; i++) {
                float sgn = i % 2 ? 1.f : -1.f, k = (float)(i / 2);
                float spread = 0.06f + 0.05f * k + (0.08f + 0.04f * k) * g + 0.02f * (float)std::sin(t * 9 + i);
                float rad = (0.03f + 0.012f * k) * (0.6f * near_ + 0.9f * g) * (1 - 0.6f * g * g);
                if (rad > 0.002f) ink(c, len(p - V2{-0.02f + sgn * spread, -0.35f + 0.012f * k}) - rad, hx(0xd2d2dc), 0.003f);
            }
        } else {
            for (int i = 0; i < 40; i++) {  // tricolour confetti
                float ft = (float)(t - FLAG) - (float)rnd(i, 31) * 0.6f;
                if (ft < 0) continue;
                V2 cp{((float)rnd(i, 33) - 0.5f) * 1.1f, 1.05f - ft * (0.35f + 0.25f * (float)rnd(i, 35))};
                cp.x += 0.03f * std::sin(ft * 3 + i);
                V2 q = rot(p - cp, ft * (2 + 3 * (float)rnd(i, 37)));
                V3 col = i % 3 == 0 ? SAFF : (i % 3 == 1 ? WHT : GRN);
                fill(c, sdBox(q, {0.012f, 0.006f}), col);
            }
        }
        break; }
    }
    // drifting specks (reference look) + vignette
    for (int i = 0; i < 26; i++) {
        V2 sp{std::fmod((float)rnd(i, 41) * 1.2f + (float)t * 0.012f * (float)(rnd(i, 43) - 0.3), 1.2f) - 0.6f,
              1.0f - std::fmod((float)rnd(i, 45) * 2.0f + (float)t * (0.03f + 0.04f * (float)rnd(i, 47)), 2.0f)};
        fill(c, len(P - sp) - 0.0028f, WHT, 0.35f);
    }
    vg = 1 - 0.38f * sstep(0.55f, 1.25f, len(V2{x / 0.75f, y}));
    c = c * vg;
    // UI layer (not pushed by the camera)
    static const int BAN[8] = {B0, B1, B2, B3, B4, B5, B6, B7};
    banner(c, P, BAN[s.sc], s.sc == 0 ? 1.f : SP(SC[s.sc], 0.5, t));
    V2 L{-0.215f, 0.60f}, R{0.215f, 0.60f}, M{0, 0.60f};
    switch (s.sc) {
    case 0: card(c, P, M, T_DIST, S_DIST, RED, s.card1); break;
    case 2: card(c, P, L, T_SPEED, S_SPEED, RED, s.card1); card(c, P, R, T_KMS, S_KMS, RED, s.card2); break;
    case 3: card(c, P, L, T_STAGE, S_STAGE, RED, s.card1); card(c, P, R, T_ROCK, S_ROCK, GRN, s.card2); break;
    case 4: card(c, P, L, T_ORB, S_ORB, RED, s.card1); card(c, P, R, T_ENG, S_ENG, GRN, s.card2); break;
    case 5: for (int i = 0; i < 3; i++) pill(c, P, {-0.2f + 0.2f * i, 0.60f}, D1 + i, t >= DAY[i], SP(DAY[i], 0.5, t)); break;
    case 6: card(c, P, L, T_RETRO, S_RETRO, RED, s.card1); card(c, P, R, T_TOUCH, S_TOUCH, GRN, s.card2); break;
    case 7: card(c, P, M, T_MIS, S_MIS, GRN, s.card1); break;
    }
    static const int CAP[12] = {K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11};
    caption(c, P, CAP[s.cap], s.capPop);
    return c;
}

int main(int argc, char** argv) {
    if (argc > 1 && std::string(argv[1]) == "--texts") {
        for (auto& d : TX) std::printf("%d|%d|%s\n", d.font, d.px, d.s);
        return 0;
    }
    if (!loadText("out15/text.bin")) { std::fprintf(stderr, "missing out15/text.bin: run ./out15/render --texts | ./tools/textmask.sh out15/text.bin\n"); return 1; }
    if (argc > 2) PXS = std::stoi(argv[2]) / 2.f;
    RAW_SRGB = true;
    return runFrames(argc, argv, 1, 1, prep, [](const St& s, float x, float y) { return pixel(s, x, y); });
}
