// "Billi aur Oon ka Gola" - 20 s 8-bit pixel-art reel. Logical canvas 120x213, scaled 9x, animated on twos (12 fps).
#include "common.hpp"
#include "timeline4.hpp"
using namespace tl;

constexpr float GROUND = -62.f;
constexpr float PS = 1920.f / 2.f / 9.f;  // logical pixels per unit: 120x213 canvas, 9x scale
using C3 = V3;
const C3 OUTL{0.16f, 0.07f, 0.10f}, ORANGE{1.0f, 0.58f, 0.18f}, STRIPE{0.80f, 0.36f, 0.08f}, CREAM{1.0f, 0.90f, 0.72f},
    PINK{1.0f, 0.55f, 0.65f}, YARN{0.95f, 0.32f, 0.55f}, YARN2{0.70f, 0.15f, 0.38f}, WHITE{1, 1, 1}, BLACK{0.08f, 0.05f, 0.1f};

static double speed(double t) { return 58.0 * ss(CHASE0, CHASE0 + 0.5, t) * (1 - ss(POUNCE - 0.25, POUNCE, t)); }
static double kWorld(double t) { double x = 0; for (double u = 0; u < t; u += 1 / 240.0) x += speed(u) / 240.0; return x; }

struct St {
    double t;
    float cam, kx, ky, yx, yy, yrot, dusk;
    int state;  // 0 sleep, 1 startle, 2 run, 3 jump, 4 pounce, 5 tangled, 6 popped out
    int runFrame; float pot, puddle, box, threadStart;
};

static float jumpH(double t, double j) { double u = (t - j) / JUMP_DUR; return u > 0 && u < 1 ? (float)(26 * 4 * u * (1 - u)) : 0.f; }

static St prep(int f) {
    St s{}; double t = f / 24.0; s.t = t;
    double kw = kWorld(t);
    float kScreen = (float)(-28 * ss(CHASE0, CHASE0 + 1.5, t));
    s.cam = (float)kw - kScreen;
    s.kx = (float)kw; s.ky = GROUND;
    // obstacles are placed where the kitten is mid-jump
    s.pot = (float)kWorld(JUMP1 + JUMP_DUR / 2) + 3; s.puddle = (float)kWorld(JUMP2 + JUMP_DUR / 2); s.box = (float)kWorld(JUMP3 + JUMP_DUR / 2) + 3;
    s.state = t < STARTLE ? 0 : t < CHASE0 ? 1 : 2;
    for (double j : {JUMP1, JUMP2, JUMP3}) if (t > j && t < j + JUMP_DUR) { s.state = 3; s.ky += jumpH(t, j); }
    s.runFrame = (int)(t * 12) % 2;
    // yarn
    float lead = 40;
    if (t < YARN_IN) { s.yx = -120; }
    else if (t < BONK) s.yx = (float)(-110 + 98 * ss(YARN_IN, BONK, t)) ;
    else if (t < ROLL_AWAY) s.yx = (float)(-12 - 10 * std::sin(std::min(1.0, (t - BONK) / 0.3) * PI * 0.5));
    else if (t < CHASE0) s.yx = (float)(-22 + (lead + 22) * ease(ROLL_AWAY, CHASE0, t));
    else s.yx = (float)kw + lead + (float)(4 * std::sin(t * 3));
    s.yy = GROUND + 7;
    // the yarn hops each obstacle a little before the kitten does
    for (double j : {JUMP1, JUMP2, JUMP3}) { double jy = j - lead / 58.0; double u = (t - jy) / 0.45; if (u > 0 && u < 1 && t > CHASE0) s.yy += (float)(22 * 4 * u * (1 - u)); }
    if (t > BONK && t < BONK + 0.3) s.yy += (float)(8 * std::sin((t - BONK) / 0.3 * PI));
    s.yrot = s.yx * 0.08f;
    s.threadStart = -150;
    // pounce, tangle, roll to a stop
    double kStop = kWorld(POUNCE);
    float yStop = (float)kStop + lead + (float)(4 * std::sin(POUNCE * 3));
    if (t >= POUNCE) {
        s.yx = yStop; s.yy = GROUND + 7;
        if (t < TANGLE) {
            double u = (t - POUNCE) / (TANGLE - POUNCE);
            s.state = 4; s.kx = (float)(kStop + (yStop - kStop) * u); s.ky = GROUND + (float)(34 * 4 * u * (1 - u));
        } else {
            double u = ease(TANGLE, STOP, t);
            s.state = t < POP_OUT ? 5 : 6;
            s.yx = yStop + (float)(30 * u); s.yy = GROUND + 15; s.kx = s.yx; s.ky = GROUND;
            s.yrot = (float)(yStop * 0.08 + 9 * u);
        }
        s.cam = (float)kStop + 28 + (float)(42 * ease(POUNCE, STOP, t));
    }
    s.dusk = (float)ss(YAWN - 1.5, END - 0.5, t);
    return s;
}

// tiny bitmaps
static bool bitmap(const char* const* rows, int w, int h, float px, float py, float x0, float y0, float sc = 1) {
    int cx = (int)std::floor((px - x0) / sc), cy = (int)std::floor((y0 - py) / sc);
    return cx >= 0 && cy >= 0 && cx < w && cy < h && rows[cy][cx] == 'X';
}
static const char* HEART[6] = {".XX.XX.", "XXXXXXX", "XXXXXXX", ".XXXXX.", "..XXX..", "...X..."};
static const char* ZED[5] = {"XXXXX", "...X.", "..X..", ".X...", "XXXXX"};
static const char* STAR[5] = {"..X..", ".XXX.", "XXXXX", ".XXX.", "..X.."};
static const char* BANG[8] = {"XX", "XX", "XX", "XX", "XX", "..", "XX", "XX"};

static float bayer(int x, int y) {
    static const int B[4][4] = {{0, 8, 2, 10}, {12, 4, 14, 6}, {3, 11, 1, 9}, {15, 7, 13, 5}};
    return (B[y & 3][x & 3] + 0.5f) / 16.f;
}

// sprite helper: parts painted in order; outline 1 px around the union
struct Spr {
    float minD = 1e9f; C3 col{0, 0, 0}; bool hit = false;
    void part(float d, C3 c) { minD = std::min(minD, d); if (d < 0) { col = c; hit = true; } }
    void detail(float d, C3 c) { if (d < 0 && hit) col = c; }
    bool paint(C3& out) const { if (hit) { out = col; return true; } if (minD < 1.0f) { out = OUTL; return true; } return false; }
};
static float el(V2 q, V2 c, V2 r) { V2 d = q - c; return (len(V2{d.x / r.x, d.y / r.y}) - 1) * std::min(r.x, r.y); }

static void kitten(Spr& k, V2 q, const St& s) {
    float t = (float)s.t;
    if (s.state == 0) {  // curled up asleep, breathing
        float br = 0.6f * std::sin(t * 3);
        k.part(el(q, {0, 6}, {14, 6.5f + br}), ORANGE);
        k.part(el(q, {-14, 3}, {7, 2.5f}), ORANGE);  // tail wrapped
        k.part(sdCircle(q - V2{9, 9}, 6.5f), ORANGE);
        k.part(sdPoly((V2[]){{4, 13}, {7, 13}, {5, 19}}, 3, q), ORANGE);
        k.part(sdPoly((V2[]){{10, 14}, {14, 13}, {13, 19}}, 3, q), ORANGE);
        for (int i = -1; i <= 1; i++) k.detail(std::fabs(q.x - i * 6 + 2) - 1, STRIPE);
        k.detail(sdBox(q - V2{8, 8.5f}, {1.5f, 0.5f}), BLACK);
        k.detail(sdBox(q - V2{12.5f, 8.5f}, {1.5f, 0.5f}), BLACK);
        return;
    }
    bool air = s.state == 3 || s.state == 4 || s.state == 1;
    float lift = s.state == 1 ? (float)(14 * std::sin(std::clamp((s.t - STARTLE) / 0.5, 0.0, 1.0) * PI)) : 0;
    q.y -= lift;
    // legs
    int fr = s.runFrame;
    for (int i = 0; i < 4; i++) {
        float lx = -8 + i * 5.f, off = air ? (i < 2 ? -3.f : 3.f) : ((i + fr) % 2 ? 2.f : -2.f);
        k.part(sdBox(q - V2{lx + off, 2.5f}, {1.5f, 3.f}), ORANGE);
    }
    // tail (up and curly), body, head
    float tw = std::sin(t * 8) * 2;
    k.part(sdSeg(q, {-11, 9}, {-17, 15 + tw}) - 1.6f, ORANGE);
    k.part(sdSeg(q, {-17, 15 + tw}, {-15, 21 + tw}) - 1.6f, ORANGE);
    k.part(el(q, {0, 9}, {12, 6}), ORANGE);
    V2 h{12, 15};
    k.part(sdCircle(q - h, 7.5f), ORANGE);
    k.part(sdPoly((V2[]){{6, 19}, {10, 21}, {7, 27}}, 3, q), ORANGE);
    k.part(sdPoly((V2[]){{14, 21}, {18, 19}, {17, 27}}, 3, q), ORANGE);
    k.detail(sdPoly((V2[]){{7.5f, 20.5f}, {9, 21}, {7.8f, 24}}, 3, q), PINK);
    k.detail(sdPoly((V2[]){{15, 21}, {16.5f, 20.5f}, {16.2f, 24}}, 3, q), PINK);
    for (int i = 0; i < 3; i++) k.detail(std::max(std::fabs(q.x + 6 - i * 5) - 1, q.y - 13), STRIPE);
    k.detail(el(q, {2, 6}, {7, 2.5f}), CREAM);
    k.detail(el(q, {14, 12}, {4, 2.5f}), CREAM);
    // eyes: wide when startled, normal otherwise
    float eh = s.state == 1 ? 2.5f : 1.5f;
    k.detail(sdBox(q - V2{11, 16}, {1, eh}), BLACK);
    k.detail(sdBox(q - V2{16, 16}, {1, eh}), BLACK);
    k.detail(sdBox(q - V2{11.5f, 16.5f + eh * 0.5f}, {0.5f, 0.5f}), WHITE);
    k.detail(sdBox(q - V2{16.5f, 16.5f + eh * 0.5f}, {0.5f, 0.5f}), WHITE);
    k.detail(sdBox(q - V2{14, 13}, {1, 0.5f}), PINK);
}

static void yarnBall(Spr& k, V2 q, float r, float rot_) {
    k.part(sdCircle(q, r), YARN);
    V2 a = rot(q, rot_);
    float st = std::fabs(std::fmod(a.x + a.y * 0.4f + 100.f, 4.f) - 2.f);
    k.detail(sdCircle(q, r - 1) > 0 ? -1.f : (st < 0.7f ? -1.f : 1.f), YARN2);
    k.detail(sdBox(q - V2{-r * 0.35f, r * 0.45f}, {1, 1}), {1.0f, 0.7f, 0.82f});
}

static V3 pixel(const St& s, float x, float y) {
    // snap to the logical pixel grid (6x6 screen pixels)
    float px = std::floor(x * PS) + 0.5f, py = std::floor(y * PS) + 0.5f;
    int ix = (int)std::floor(px), iy = (int)std::floor(py);
    float t = (float)s.t;
    V2 p{px, py};
    // sky: dithered sunset bands, darkening to dusk at the end
    static const C3 SKY[5] = {{0.22f, 0.12f, 0.38f}, {0.55f, 0.20f, 0.48f}, {0.95f, 0.42f, 0.40f}, {1.0f, 0.66f, 0.35f}, {1.0f, 0.86f, 0.50f}};
    static const C3 DUSK[5] = {{0.04f, 0.04f, 0.14f}, {0.10f, 0.08f, 0.26f}, {0.26f, 0.12f, 0.36f}, {0.50f, 0.20f, 0.42f}, {0.75f, 0.35f, 0.40f}};
    float g = clampf((107 - py) / 165.f, 0, 0.999f) * 4;
    int bi = (int)g; float fr = g - bi;
    int pick = fr > bayer(ix, iy) ? std::min(bi + 1, 4) : bi;
    C3 c = mix(SKY[pick], DUSK[pick], s.dusk > bayer(ix + 2, iy + 1) ? 1.f : 0.f);
    // stars at dusk
    if (s.dusk > 0.4f && py > 0 && h2(ix, iy) > 0.993f && std::sin(t * 4 + ix) > -0.3f) c = WHITE;
    // pixel sun (sinks a little at the end)
    {
        V2 sc{26, 42 - 34 * s.dusk};
        float d = len(p - sc);
        if (d < 16) c = (int)((py - sc.y + 40) / 4) % 3 == 0 && py < sc.y - 4 ? c : C3{1.0f, 0.93f, 0.55f};
        else if (d < 19 && ((ix + iy) & 1)) c = C3{1.0f, 0.80f, 0.50f};
    }
    // clouds (parallax 0.2)
    {
        float wx = px + s.cam * 0.2f + t * 3;
        float cx = std::floor(wx / 70) * 70 + 35, cy = 74 + 16 * h2((int)std::floor(wx / 70), 1);
        V2 q{wx - cx, py - cy};
        float d = std::min({sdCircle(q, 9), sdCircle(q - V2{10, -2}, 7), sdCircle(q - V2{-10, -3}, 6)});
        d = std::max(d, -(q.y + 5));
        if (d < 0) c = q.y < -1 ? C3{1.0f, 0.75f, 0.80f} : WHITE;
    }
    // hills (parallax 0.4)
    {
        float wx = px + s.cam * 0.4f;
        float hy = -28 + 12 * std::sin(wx * 0.035f) + 7 * std::sin(wx * 0.09f + 1);
        if (py < hy) c = py > hy - 2 ? C3{0.45f, 0.55f, 0.35f} : C3{0.28f, 0.38f, 0.30f};
        if (s.dusk > 0.5f && py < hy) c = c * 0.6f;
    }
    // fence (parallax 0.75)
    {
        float wx = px + s.cam * 0.75f;
        float m = std::fmod(wx + 1000.f * 28, 28.f);
        bool post = m < 4 && py > GROUND && py < GROUND + 34;
        bool rail = (std::fabs(py - (GROUND + 12)) < 2 || std::fabs(py - (GROUND + 25)) < 2);
        if (post || (rail && py > GROUND)) c = (m < 1 || std::fabs(py - (GROUND + 33)) < 1) ? C3{0.55f, 0.35f, 0.25f} : C3{0.90f, 0.70f, 0.50f};
        if (s.dusk > 0.5f && (post || rail)) c = c * 0.6f;
    }
    // ground: grass strip + dirt with speckles (parallax 1)
    float wx = px + s.cam;
    if (py < GROUND) {
        int wxi = (int)std::floor(wx);
        if (py > GROUND - 4) c = h2(wxi, 5) > 0.5f && py > GROUND - 2 ? C3{0.55f, 0.85f, 0.30f} : C3{0.30f, 0.65f, 0.22f};
        else c = h2(wxi / 2, iy / 2) > 0.85f ? C3{0.35f, 0.20f, 0.12f} : C3{0.55f, 0.34f, 0.18f};
        if (py < GROUND - 4 && py > GROUND - 6) c = C3{0.38f, 0.24f, 0.14f};
    } else if (py < GROUND + 3 && h2((int)std::floor(wx), 9) > 0.6f) c = C3{0.35f, 0.70f, 0.25f};  // grass tips
    // puddle
    {
        V2 q{wx - s.puddle, py - (GROUND - 1)};
        if (el(q, {0, 0}, {16, 2.5f}) < 0) c = std::fabs(q.y) < 1 && std::fmod(q.x + 30 + t * 6, 9.f) < 3 ? C3{0.75f, 0.90f, 1.0f} : C3{0.30f, 0.55f, 0.90f};
    }
    // flower pot
    {
        V2 q{wx - s.pot, py - GROUND};
        Spr k;
        k.part(sdPoly((V2[]){{-7, 0}, {7, 0}, {9, 12}, {-9, 12}}, 4, q), {0.85f, 0.40f, 0.20f});
        k.detail(sdBox(q - V2{0, 11}, {9, 1}), {0.65f, 0.28f, 0.14f});
        k.part(sdBox(q - V2{0, 17}, {0.5f, 5}), {0.25f, 0.6f, 0.2f});
        k.part(sdCircle(q - V2{0, 24}, 4), {0.95f, 0.25f, 0.30f});
        k.detail(sdCircle(q - V2{0, 24}, 1.5f), {1.0f, 0.85f, 0.3f});
        k.paint(c);
    }
    // cardboard box
    {
        V2 q{wx - s.box, py - GROUND};
        Spr k;
        k.part(sdBox(q - V2{0, 7}, {9, 7}), {0.80f, 0.60f, 0.35f});
        k.detail(sdBox(q - V2{0, 13}, {9, 1}), {0.62f, 0.44f, 0.24f});
        k.detail(sdBox(q - V2{0, 7}, {1, 7}), {0.62f, 0.44f, 0.24f});
        k.paint(c);
    }
    // yarn thread trailing on the ground from the left
    if (s.t > YARN_IN && s.state < 5) {
        float yw = s.yx;
        if (wx < yw && std::fabs(py - (GROUND + 1 + std::round(std::sin(wx * 0.2f) * 1.f))) < 0.5f) c = YARN;
    }
    // yarn ball / tangled kitten
    {
        Spr k;
        V2 yq{wx - s.yx, py - s.yy};
        if (s.state >= 5) {
            yarnBall(k, yq, 15, s.yrot);
            // kitten bits poking out: tail, paw, and (later) the head
            V2 tq = rot(yq, -s.yrot * 0.5f);
            k.part(sdSeg(tq, {-12, -6}, {-20, -10}) - 1.5f, ORANGE);
            k.part(sdBox(tq - V2{13, -9}, {3, 2}), ORANGE);
            if (s.state == 6) {
                float up = (float)(6 * ss(POP_OUT, POP_OUT + 0.25, s.t));
                V2 hq = yq - V2{0, 12 + up};
                k.part(sdCircle(hq, 7.5f), ORANGE);
                k.part(sdPoly((V2[]){{-6, 4}, {-2, 6}, {-5, 12}}, 3, hq), ORANGE);
                k.part(sdPoly((V2[]){{2, 6}, {6, 4}, {5, 12}}, 3, hq), ORANGE);
                bool shut = s.t > SLEEP || (std::fmod(s.t, 2.6) < 0.12);
                if (shut) { k.detail(sdBox(hq - V2{-3, 1}, {1.5f, 0.5f}), BLACK); k.detail(sdBox(hq - V2{3, 1}, {1.5f, 0.5f}), BLACK); }
                else {
                    k.detail(sdBox(hq - V2{-3, 1}, {1, 1.5f}), BLACK); k.detail(sdBox(hq - V2{3, 1}, {1, 1.5f}), BLACK);
                    k.detail(sdBox(hq - V2{-2.5f, 2}, {0.5f, 0.5f}), WHITE); k.detail(sdBox(hq - V2{3.5f, 2}, {0.5f, 0.5f}), WHITE);
                }
                bool yawn = s.t > YAWN && s.t < SLEEP;
                if (yawn) k.detail(el(hq, {0, -3}, {2, 2.5f}), {0.6f, 0.15f, 0.2f});
                else k.detail(std::max(std::fabs(len(hq - V2{0, -1}) - 2.5f) - 0.5f, hq.y + 1), BLACK);  // smile
                k.detail(sdBox(hq - V2{0, -1}, {1, 0.5f}), PINK);
                k.detail(sdBox(hq - V2{-5, -2}, {1, 0.5f}), PINK); k.detail(sdBox(hq - V2{5, -2}, {1, 0.5f}), PINK);
            }
        } else if (s.yx > -115) yarnBall(k, yq, 7, s.yrot);
        k.paint(c);
    }
    if (s.state < 5) {
        Spr k;
        V2 q{wx - s.kx, py - s.ky};
        if (std::fabs(q.x) < 30 && q.y > -4 && q.y < 50) { kitten(k, q, s); k.paint(c); }
    }
    // overlays: Zzz, bonk star, "!", dizzy stars, hearts
    auto over = [&](const char* const* bm, int w, int h, float x0, float y0, float sc, C3 col) {
        if (bitmap(bm, w, h, px, py, x0, y0, sc)) c = col;
        else if (bitmap(bm, w, h, px + 1, py, x0, y0, sc) || bitmap(bm, w, h, px - 1, py, x0, y0, sc) || bitmap(bm, w, h, px, py + 1, x0, y0, sc) || bitmap(bm, w, h, px, py - 1, x0, y0, sc)) c = OUTL;
    };
    float kxs = s.kx - s.cam;
    if (s.t < STARTLE - 0.1)
        for (int i = 0; i < 3; i++) {
            float u = (float)std::fmod(s.t * 0.6 + i / 3.0, 1.0);
            over(ZED, 5, 5, kxs + 14 + u * 14 + 3 * std::sin(u * 9), GROUND + 24 + u * 34, 1 + u, {0.85f, 0.9f, 1.0f});
        }
    if (s.t > BONK && s.t < BONK + 0.4) over(STAR, 5, 5, kxs - 16, GROUND + 26, 2, {1.0f, 0.95f, 0.4f});
    if (s.t > STARTLE && s.t < CHASE0) over(BANG, 2, 8, kxs + 10, GROUND + 52, 2, {1.0f, 0.3f, 0.3f});
    if (s.t > STOP - 0.2 && s.t < POP_OUT + 0.6)
        for (int i = 0; i < 3; i++) {
            float a = t * 5 + i * 2.094f;
            over(STAR, 5, 5, s.yx - s.cam + 18 * std::cos(a) - 2.5f, GROUND + 42 + 5 * std::sin(a), 1, {1.0f, 0.95f, 0.4f});
        }
    if (s.t > HEARTS && s.t < SLEEP + 0.5)
        for (int i = 0; i < 4; i++) {
            float u = (float)((s.t - HEARTS) * 0.55 - i * 0.22);
            if (u < 0 || u > 1) continue;
            over(HEART, 7, 6, s.yx - s.cam - 20 + i * 12 + 4 * std::sin(u * 8 + i), GROUND + 40 + u * 60, 2, {1.0f, 0.30f, 0.45f});
        }
    if (s.t > SLEEP)
        for (int i = 0; i < 3; i++) {
            float u = (float)std::fmod((s.t - SLEEP) * 0.6 + i / 3.0, 1.0);
            over(ZED, 5, 5, s.yx - s.cam + 10 + u * 14, GROUND + 48 + u * 34, 1 + u, {0.85f, 0.9f, 1.0f});
        }
    return c;
}

int main(int argc, char** argv) { RAW_SRGB = true; return runFrames(argc, argv, 1, 2, prep, pixel); }
