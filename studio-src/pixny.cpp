// "Bholu ka Naya Saal" - 8-bit pixel art. The 120x214 logical canvas is drawn once per pose in prep(), scaled 9x.
#include "common.hpp"
#include "timeline12.hpp"
using namespace tl;
constexpr int LW = 120, LH = 214;
constexpr float GROUND = -72.f;
constexpr float PS = 1920.f / 2.f / 9.f;
using C3 = V3;
const C3 OUTL{0.1f, 0.06f, 0.12f}, BROWN{0.78f, 0.5f, 0.28f}, DARKB{0.5f, 0.3f, 0.18f}, CREAM{1.0f, 0.92f, 0.75f}, BLACK{0.06f, 0.04f, 0.08f},
    WHITE{1, 1, 1}, PINK{1.0f, 0.5f, 0.6f}, HATA{0.25f, 0.6f, 1.0f}, HATB{1.0f, 0.85f, 0.2f}, RED{0.95f, 0.2f, 0.25f};

static float bayer(int x, int y) { static const int B[4][4] = {{0, 8, 2, 10}, {12, 4, 14, 6}, {3, 11, 1, 9}, {15, 7, 13, 5}}; return (B[y & 3][x & 3] + 0.5f) / 16.f; }
struct Spr {
    float minD = 1e9f; C3 col{0, 0, 0}; bool hit = false;
    void part(float d, C3 c) { minD = std::min(minD, d); if (d < 0) { col = c; hit = true; } }
    void detail(float d, C3 c) { if (d < 0 && hit) col = c; }
    bool paint(C3& out) const { if (hit) { out = col; return true; } if (minD < 1.0f) { out = OUTL; return true; } return false; }
};
static float el(V2 q, V2 c, V2 r) { V2 d = q - c; return (len(V2{d.x / r.x, d.y / r.y}) - 1) * std::min(r.x, r.y); }

// 5x7 pixel font
static const char* glyph(char ch) {
    switch (ch) {
        case '0': return ".XXX.X...XX..XXX.X.XXX..XX...X.XXX.";
        case '1': return "..X...XX....X....X....X....X...XXX.";
        case '2': return ".XXX.X...X....X...X...X...X...XXXXX";
        case '3': return "XXXX.....X....X..XX.....X....XXXXX.";
        case '4': return "...X...XX..X.X.X..X.XXXXX...X....X.";
        case '5': return "XXXXXX....XXXX.....X....XX...X.XXX.";
        case '6': return "..XX..X...X....XXXX.X...XX...X.XXX.";
        case '7': return "XXXXX....X...X...X...X....X....X...";
        case '8': return ".XXX.X...XX...X.XXX.X...XX...X.XXX.";
        case '9': return ".XXX.X...XX...X.XXXX....X...X..XX..";
        case 'H': return "X...XX...XX...XXXXXXX...XX...XX...X";
        case 'A': return ".XXX.X...XX...XXXXXXX...XX...XX...X";
        case 'P': return "XXXX.X...XX...XXXXX.X....X....X....";
        case 'Y': return "X...XX...X.X.X...X....X....X....X..";
        case 'N': return "X...XXX..XX.X.XX..XXX...XX...XX...X";
        case 'E': return "XXXXXX....X....XXXX.X....X....XXXXX";
        case 'W': return "X...XX...XX...XX.X.XX.X.XXX.XXX...X";
        case 'R': return "XXXX.X...XX...XXXXX.X.X..X..X.X...X";
        default: return nullptr;
    }
}
// is logical pixel (px,py) lit by text `s` drawn at scale sc, centered at (cx, top)?
static bool textHit(const char* s, int n, float sc, float cx, float top, float px, float py, int upto = 999) {
    float w = (n * 6 - 1) * sc, x0 = cx - w / 2;
    int col = (int)std::floor((px - x0) / sc), row = (int)std::floor((top - py) / sc);
    if (row < 0 || row >= 7 || col < 0) return false;
    int ci = col / 6, cc = col % 6;
    if (ci >= n || cc == 5 || ci >= upto) return false;
    const char* g = glyph(s[ci]);
    return g && g[row * 5 + cc] == 'X';
}

struct Burst { double t; float x, y, r; C3 col; int n; bool heart; };
static const Burst BURSTS[] = {
    {12.05, -30, 55, 30, {1.0f, 0.3f, 0.4f}, 28, false}, {12.2, 32, 70, 28, {0.3f, 0.9f, 1.0f}, 28, false}, {12.6, 0, 85, 34, {1.0f, 0.9f, 0.3f}, 32, false},
    {13.0, -38, 20, 22, {0.6f, 1.0f, 0.4f}, 22, false}, {13.6, 22, 38, 26, {1.0f, 0.35f, 0.55f}, 30, true}, {14.4, -25, 75, 26, {0.8f, 0.5f, 1.0f}, 26, false},
    {15.2, 35, 82, 24, {1.0f, 0.6f, 0.2f}, 24, false}, {16.0, -35, 45, 26, {0.3f, 1.0f, 0.8f}, 26, false}, {16.8, 10, 70, 30, {1.0f, 0.95f, 0.5f}, 30, false},
    {17.6, -15, 88, 24, {1.0f, 0.4f, 0.3f}, 24, false}, {18.3, 38, 55, 26, {0.4f, 0.7f, 1.0f}, 26, false}, {19.0, -36, 70, 28, {1.0f, 0.5f, 0.9f}, 28, false}};

struct St { std::vector<C3> img; };

static void puppy(Spr& k, V2 q, double t, int mood, float hop) {
    // mood: 0 idle/happy, 1 horn, 2 watch, 3 sad, 4 cover eyes, 5 startle, 6 joy, 7 dance
    float ft = (float)t;
    q.y -= hop;
    float lean = mood == 7 ? 3 * std::sin(ft * 6) : 0;
    q.x -= lean * (q.y / 20.f);
    int fr = (int)(t * 12) % 2;
    bool run = t < RUN1;
    for (int i = 0; i < 4; i++) {
        float lx = -7 + i * 4.5f, off = run ? ((i + fr) % 2 ? 2.f : -2.f) : 0;
        if (hop > 2) off = i < 2 ? -2.f : 2.f;
        k.part(sdBox(q - V2{lx + off, 2.5f}, {1.5f, 3.f}), i % 2 ? BROWN : CREAM);
    }
    float wag = std::sin(ft * (mood == 3 ? 3.f : 18.f)) * (mood == 3 ? 0.5f : 2.5f);
    float tailUp = mood == 3 ? -4.f : 4.f;
    k.part(sdSeg(q, {-10, 9}, {-15 + wag, 13 + tailUp}) - 1.5f, BROWN);
    k.part(el(q, {0, 9}, {11, 6}), BROWN);
    k.detail(el(q, {3, 7}, {6, 3}), CREAM);
    V2 h{10, 16};
    if (mood == 3) h.y -= 1.5f;
    k.part(sdCircle(q - h, 7.f), BROWN);
    k.part(el(q, h + V2{6, -2}, {4, 3}), CREAM);   // snout
    // floppy ears
    float earDrop = mood == 3 ? 3.f : (mood == 5 ? -4.f : 0.f);
    k.part(el(q, h + V2{-5, -1 - earDrop}, {2.5f, 5}), DARKB);
    k.part(el(q, h + V2{3, -2 - earDrop}, {2.5f, 5}), DARKB);
    k.detail(sdBox(q - (h + V2{9.5f, -1}), {1.2f, 1.f}), BLACK);   // nose
    // eyes
    if (mood == 4 && std::fmod(ft, 1.f) < 0.7f) {
        // paws over eyes
        k.part(el(q, h + V2{4, 1}, {4.5f, 2.2f}), CREAM);
    } else if (mood == 6 || mood == 7) {
        k.detail(std::max(std::fabs(len(q - (h + V2{3, 0})) - 1.5f) - 0.6f, -(q.y - h.y)), BLACK);   // ^ ^ happy eyes
        k.detail(std::max(std::fabs(len(q - (h + V2{7, 0})) - 1.5f) - 0.6f, -(q.y - h.y)), BLACK);
    } else {
        float eh = mood == 5 || mood == 2 ? 2.f : (mood == 3 ? 0.6f : 1.3f);
        k.detail(sdBox(q - (h + V2{3, 1}), {0.9f, eh}), BLACK);
        k.detail(sdBox(q - (h + V2{7, 1}), {0.9f, eh}), BLACK);
        if (mood != 3) { k.detail(sdBox(q - (h + V2{3.4f, 1.6f + eh * 0.4f}), {0.45f, 0.45f}), WHITE); k.detail(sdBox(q - (h + V2{7.4f, 1.6f + eh * 0.4f}), {0.45f, 0.45f}), WHITE); }
    }
    // mouth / tongue
    if (mood == 6 || mood == 7 || mood == 0) k.detail(sdBox(q - (h + V2{7, -4.5f}), {1.f, 1.2f}), PINK);
    if (mood == 3) k.detail(sdBox(q - (h + V2{7, -4}), {1.5f, 0.4f}), BLACK);
    // party hat
    V2 hb = h + V2{-1, 6};
    float hatTilt = 0.15f * std::sin(ft * 5) * (mood >= 6 ? 2.f : 0.5f);
    V2 hq = rot(q - hb, hatTilt);
    float hat = sdPoly((V2[]){{-4.5f, 0}, {4.5f, 0}, {0, 12}}, 3, hq);
    k.part(hat, HATA);
    if (hat < 0 && std::fabs(std::fmod(hq.y + 100.f, 4.f) - 2.f) < 0.9f) k.col = HATB;
    k.part(sdCircle(hq - V2{0, 12.5f}, 1.8f), WHITE);
    // party horn
    if (mood == 1) {
        float ext = 0;
        for (double hh : HORN) if (t > hh && t < hh + 0.5) ext = (float)std::sin((t - hh) / 0.5 * PI);
        V2 m = h + V2{10, -4};
        k.part(sdBox(q - (m + V2{2 + 4 * ext, 0}), {2 + 4 * ext, 0.9f}), HATB);
        k.detail(std::fabs(std::fmod(q.x + 100.f, 3.f) - 1.5f) < 0.6f && std::fabs(q.y - m.y) < 1.f && q.x > m.x ? -1.f : 1.f, RED);
    }
}

static int moodAt(double t) {
    if (t < COUNT0) return 0;
    if (t < ROCKET_IN) return 1;
    if (t < FIZZLE) return 2;
    if (t < PEEK0) return 3;
    if (t < MIDNIGHT) return 4;
    if (t < MIDNIGHT + 0.6) return 5;
    if (t < DANCE0) return 6;
    return 7;
}

static St prep(int frame) {
    St s; s.img.assign(LW * LH, C3{0, 0, 0});
    double t = frame / 24.0; float ft = (float)t;
    float flash = 0;
    for (auto& b : BURSTS) if (t > b.t && t < b.t + 0.25) flash = std::max(flash, (float)(1 - (t - b.t) / 0.25));
    // pre-compute burst particle positions
    struct P { float x, y; C3 c; };
    std::vector<P> parts;
    for (auto& b : BURSTS) {
        double u = t - b.t; if (u < 0 || u > 2.2) continue;
        float grow = 1 - std::exp(-(float)u * 4.f), fall = 6.f * (float)(u * u), fade = 1 - (float)u / 2.2f;
        int nn = b.n * 3 / 2;
        for (int i = 0; i < nn; i++) {
            float a = (float)(2 * PI * i / nn);
            float dx = std::cos(a), dy = std::sin(a);
            if (b.heart) { float th = a; dx = 16 * std::pow(std::sin(th), 3.f) / 16.f; dy = (13 * std::cos(th) - 5 * std::cos(2 * th) - 2 * std::cos(3 * th) - std::cos(4 * th)) / 16.f; }
            for (int tr = 0; tr < 3; tr++) {   // short trail behind each spark
                float g2 = std::max(0.f, grow - tr * 0.07f);
                C3 col = tr == 0 ? mix(WHITE, b.col, std::min(1.f, (float)u * 3)) : b.col * (0.7f - 0.2f * tr);
                if (fade * (1 - tr * 0.3f) > bayer(i, tr + frame)) parts.push_back({b.x + dx * b.r * 1.3f * g2, b.y + dy * b.r * 1.3f * g2 - fall, col});
            }
        }
    }
    for (int iy = 0; iy < LH; iy++)
        for (int ix = 0; ix < LW; ix++) {
            float px = ix - LW / 2 + 0.5f, py = LH / 2 - iy - 0.5f;
            // night sky bands, dithered
            static const C3 SKY[5] = {{0.02f, 0.02f, 0.08f}, {0.04f, 0.04f, 0.14f}, {0.07f, 0.06f, 0.2f}, {0.12f, 0.08f, 0.26f}, {0.2f, 0.1f, 0.3f}};
            float g = clampf((107 - py) / 175.f, 0, 0.999f) * 4; int bi = (int)g;
            C3 c = SKY[(g - bi) > bayer(ix, iy) ? std::min(bi + 1, 4) : bi];
            c = c + C3{0.25f, 0.2f, 0.3f} * (flash * 0.35f);
            if (h2(ix, iy) > 0.992f && std::sin(ft * 3 + ix) > -0.4f) c = C3{0.9f, 0.9f, 1.0f};
            // moon
            float md = len(V2{px + 42, py - 22});
            if (md < 7) c = md < 6 && len(V2{px + 39, py - 24}) > 5.5f ? C3{1.0f, 0.95f, 0.75f} : (md < 6 ? c : OUTL);
            // city skyline with lit windows
            int bx = (int)std::floor((px + 200) / 11.f);
            float bh = -45 + 30 * (float)rnd(bx, 41);
            if (py < bh && py > GROUND) {
                c = mix(C3{0.08f, 0.07f, 0.16f}, C3{0.12f, 0.1f, 0.22f}, (float)(bx % 2));
                int wx = (int)std::floor(px + 200) % 11, wy = (int)std::floor(py + 200) % 5;
                if (wx >= 2 && wx <= 8 && wx % 3 != 1 && wy >= 2 && wy <= 3 && rnd((uint32_t)(ix / 3), (uint32_t)(iy / 5)) > 0.45) c = C3{1.0f, 0.82f, 0.35f} * (0.8f + 0.2f * (float)rnd(ix / 3, iy / 5 + 9));
            }
            // rooftop ledge
            if (py <= GROUND) { c = (py > GROUND - 2) ? C3{0.45f, 0.4f, 0.5f} : (std::fmod(std::floor(px / 8) + std::floor(py / 4), 2.f) == 0 ? C3{0.25f, 0.22f, 0.3f} : C3{0.21f, 0.18f, 0.26f}); if (py > GROUND - 1) c = OUTL * 0.f + C3{0.6f, 0.55f, 0.65f}; }
            // string lights along the ledge
            if (py > GROUND + 1 && py < GROUND + 26) {
                float sag = GROUND + 24 - 4 * std::fabs(std::sin(px * 0.105f));
                if (std::fabs(py - sag) < 0.5f) c = C3{0.3f, 0.3f, 0.35f};
                int bi2 = (int)std::floor((px + 60) / 8.f);
                V2 bc{bi2 * 8.f - 60 + 4, GROUND + 24 - 4 * std::fabs(std::sin((bi2 * 8.f - 56) * 0.105f)) - 1.5f};
                if (len(V2{px, py} - bc) < 1.6f) { static const C3 LC[4] = {{1, 0.3f, 0.3f}, {0.3f, 1, 0.4f}, {0.3f, 0.6f, 1}, {1, 0.9f, 0.3f}}; c = ((int)(ft * 3) + bi2) % 3 ? LC[(bi2 % 4 + 4) % 4] : LC[(bi2 % 4 + 4) % 4] * 0.4f; }
            }
            s.img[iy * LW + ix] = c;
        }
    auto put = [&](float px, float py, C3 c) { int ix = (int)std::floor(px + LW / 2), iy = (int)std::floor(LH / 2 - py); if (ix >= 0 && iy >= 0 && ix < LW && iy < LH) s.img[iy * LW + ix] = c; };
    for (auto& p : parts) { put(p.x, p.y, p.c); put(p.x + 1, p.y, p.c); put(p.x, p.y + 1, p.c); put(p.x + 1, p.y + 1, p.c); }
    // the late rocket's trail
    if (t > LATE_LAUNCH && t < HEART_BURST) { float u = (float)((t - LATE_LAUNCH) / (HEART_BURST - LATE_LAUNCH)); for (int k = 0; k < 10; k++) put(22 + (bayer(k, frame) - 0.5f) * 2, GROUND + 6 + (38 - GROUND - 6) * u - k * 2.5f, k < 2 ? WHITE : C3{1.0f, 0.6f, 0.2f} * (1 - k / 10.f)); }
    // sprites and text drawn per pixel over the background
    float hop = 0;
    if (t < RUN1) hop = 0;
    if (t > MIDNIGHT && t < MIDNIGHT + 0.6) hop = 14 * (float)std::sin((t - MIDNIGHT) / 0.6 * PI);
    if (t > MIDNIGHT + 0.6 && t < DANCE0) hop = 8 * std::fabs((float)std::sin((t - MIDNIGHT - 0.6) * 5));
    if (t >= DANCE0) hop = 4 * std::fabs((float)std::sin((t - DANCE0) * 6));
    float pupX = t < RUN1 ? (float)(-90 + 72 * ease(0, RUN1, t)) : -18.f;
    int mood = moodAt(t);
    for (int iy = 0; iy < LH; iy++)
        for (int ix = 0; ix < LW; ix++) {
            float px = ix - LW / 2 + 0.5f, py = LH / 2 - iy - 0.5f;
            C3& c = s.img[iy * LW + ix];
            // rocket: pops in, fuse sparkles, fizzles and tips over, then launches late
            if (t > ROCKET_IN && t < LATE_LAUNCH) {
                bool tipped = t > FIZZLE + 0.3;
                V2 rq{px - 22, py - GROUND};
                if (tipped) rq = V2{py - GROUND - 2, -(px - 22) + 0};
                if (t > FIZZLE + 0.3 && t > MIDNIGHT) rq = V2{px - 22, py - GROUND};   // stands back up at midnight
                Spr r;
                float sc = (float)spring(ROCKET_IN, 0.4, t);
                if (sc > 0.1f) {
                    rq = rq * (1 / sc);
                    r.part(sdBox(rq - V2{0, 8}, {2.5f, 5.f}), RED);
                    r.part(sdPoly((V2[]){{-3, 13}, {3, 13}, {0, 18}}, 3, rq), HATB);
                    r.part(sdBox(rq - V2{0, 1.5f}, {0.6f, 1.5f}), C3{0.7f, 0.5f, 0.3f});
                    r.detail(sdBox(rq - V2{0, 9}, {2.5f, 0.6f}), WHITE);
                    r.paint(c);
                }
                if (t > FUSE && t < FIZZLE && len(V2{px - 22, py - GROUND}) < 3 && rnd(ix * 7 + frame, iy) > 0.6) c = rnd(ix, iy + frame) > 0.5 ? WHITE : HATB;
                if (t > FIZZLE && t < FIZZLE + 0.8) { float u = (float)((t - FIZZLE) / 0.8); if (len(V2{px - 22, py - GROUND - 22 - 10 * u}) < 2 + 4 * u && bayer(ix, iy) > u) c = C3{0.6f, 0.6f, 0.65f}; }
            }
            if (t >= LATE_LAUNCH && t < HEART_BURST) {
                float ry = GROUND + (38 - GROUND) * (float)((t - LATE_LAUNCH) / (HEART_BURST - LATE_LAUNCH));
                Spr r; V2 rq{px - 22, py - ry};
                r.part(sdBox(rq - V2{0, 8}, {2.5f, 5.f}), RED); r.part(sdPoly((V2[]){{-3, 13}, {3, 13}, {0, 18}}, 3, rq), HATB); r.paint(c);
            }
            // puppy
            { Spr k; V2 q = V2{px - pupX, py - GROUND} * (1 / 1.5f); if (std::fabs(q.x) < 30 && q.y > -4 && q.y < 50) { puppy(k, q, t, mood, hop); k.paint(c); } }
            // countdown digits
            if (t >= COUNT0 && t < MIDNIGHT) {
                int n = 10 - (int)std::floor(t - COUNT0);
                char buf[3]; int len_ = std::snprintf(buf, 3, "%d", n);
                float u = (float)(t - COUNT0 - std::floor(t - COUNT0));
                float sc = 4 + 2 * std::exp(-u * 8);
                C3 col = n <= 3 ? C3{1.0f, 0.35f, 0.35f} : C3{1.0f, 0.9f, 0.4f};
                float top = 70 + 3.5f * sc;
                if (textHit(buf, len_, sc, 0, top, px, py)) c = col;
                else if (textHit(buf, len_, sc, 0, top, px + 1, py) || textHit(buf, len_, sc, 0, top, px - 1, py) || textHit(buf, len_, sc, 0, top, px, py + 1) || textHit(buf, len_, sc, 0, top, px, py - 1)) c = OUTL;
            }
            // 2027 made of sparks, then HAPPY / NEW YEAR typed out
            if (t >= TEXT2027) {
                float u = (float)std::min(1.0, (t - TEXT2027) / 0.7);
                // each lit text pixel flies in from the centre of the first big burst
                V2 src{0, 85};
                V2 tp = (V2{px, py} - src * (1 - u)) * (1 / std::max(u, 0.05f));
                if (textHit("2027", 4, 3, 0, 96, tp.x, tp.y)) {
                    float tw = std::sin(ft * 9 + ix * 0.7f + iy * 0.3f);
                    c = tw > 0.6f ? WHITE : (u < 1 ? C3{1.0f, 0.8f, 0.3f} : C3{1.0f, 0.75f, 0.2f});
                }
            }
            if (t >= HAPPY_TXT) {
                int n1 = (int)((t - HAPPY_TXT) * 12), n2 = (int)((t - HAPPY_TXT - 0.5) * 12);
                C3 col = ((int)(ft * 4) % 2) ? C3{0.4f, 0.95f, 1.0f} : C3{1.0f, 0.55f, 0.85f};
                if (textHit("HAPPY", 5, 2, 0, 66, px, py, n1) || textHit("NEW YEAR", 8, 2, 0, 48, px, py, std::max(0, n2))) c = col;
                else if (textHit("HAPPY", 5, 2, 0, 66, px + 1, py - 1, n1) || textHit("NEW YEAR", 8, 2, 0, 48, px + 1, py - 1, std::max(0, n2))) c = OUTL;
            }
            // confetti
            if (t > MIDNIGHT + 0.3) {
                int cx_ = (int)std::floor((px + 60) / 4);
                float fallY = 107 - (float)std::fmod((t - MIDNIGHT) * (18 + 10 * rnd(cx_, 3)) + rnd(cx_, 4) * 214, 214.0);
                if (std::fabs(py - fallY) < 1 && std::fabs(px - (cx_ * 4 - 58 + 2 * std::sin(ft * 3 + cx_))) < 1) { static const C3 CC[4] = {{1, 0.3f, 0.4f}, {0.3f, 0.9f, 1}, {1, 0.9f, 0.3f}, {0.6f, 1, 0.4f}}; c = CC[cx_ % 4]; }
            }
        }
    return s;
}

static V3 pixel(const St& s, float x, float y) {
    int ix = (int)std::floor(x * PS) + LW / 2, iy = LH / 2 - 1 - (int)std::floor(y * PS);
    ix = std::clamp(ix, 0, LW - 1); iy = std::clamp(iy, 0, LH - 1);
    return s.img[iy * LW + ix];
}

int main(int argc, char** argv) { RAW_SRGB = true; return runFrames(argc, argv, 1, 2, prep, pixel); }
