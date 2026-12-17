// "Kukdoo ki Nayi Subah" - wax-crayon style: hatch fills over paper tooth, wobbly outlines boiling on twos.
#include "common.hpp"
#include "timeline13.hpp"
using namespace tl;

static inline float S(double a, double b, double t) { return (float)ss(a, b, t); }
static inline float E(double a, double b, double t) { return (float)ease(a, b, t); }
static const V2 POST{0.15f, -0.36f};

struct Crayon {
    V3 c; V2 p; float boil, tooth;
    float wob(float d, float amt = 0.006f) const { return d + amt * (noise(p * 22.f + V2{boil * 7.1f, boil * 3.3f}) - 0.5f); }
    void fill(float d, V3 col, float ang = 0.6f, float dens = 0.95f) {
        d = wob(d);
        float a = sstep(0.002f, -0.002f, d);
        if (a <= 0) return;
        V2 q = rot(p, ang + 0.15f * (noise(p * 3.f + V2{boil, 0}) - 0.5f));
        float h = 0.5f + 0.5f * std::sin(q.y * 430.f + 5.f * noise(p * 26.f + V2{0, boil}));
        float amt = dens * sstep(0.10f, 0.55f, h * 0.45f + tooth * 0.75f);
        amt = clampf(amt + 0.25f * sstep(-0.012f, 0.f, d), 0, 1);
        c = mix(c, col, amt * a);
    }
    void line(float d, float w, V3 col) {
        d = wob(std::fabs(d) - w, 0.004f);
        float a = sstep(0.0015f, -0.0015f, d) * sstep(0.10f, 0.45f, tooth + 0.15f);
        c = mix(c, col, a);
    }
    void outline(float d, V3 col, float w = 0.0032f) { line(d, w, col); }
};

// ---- stroke font ----
static const char* strokes(char ch) {
    switch (ch) {
        case 'K': return "-.35 .7 -.35 -.7|.35 .7 -.35 0 .35 -.7";
        case 'U': return "-.35 .7 -.35 -.4 -.2 -.65 .2 -.65 .35 -.4 .35 .7";
        case 'D': return "-.35 .7 -.35 -.7 .1 -.7 .35 -.35 .35 .35 .1 .7 -.35 .7";
        case '!': return "0 .7 0 -.3|0 -.62 0 -.68";
        case '-': return "-.25 0 .25 0";
        case '2': return "-.4 .4 -.25 .65 0 .72 .3 .62 .4 .35 .28 .05 -.42 -.7 .42 -.7";
        case '7': return "-.4 .7 .4 .7 -.1 -.7";
        case 'H': return "-.35 .7 -.35 -.7|.35 .7 .35 -.7|-.35 0 .35 0";
        case 'A': return "-.4 -.7 0 .7 .4 -.7|-.22 -.1 .22 -.1";
        case 'P': return "-.35 -.7 -.35 .7 .2 .7 .38 .45 .38 .2 .2 0 -.35 0";
        case 'Y': return "-.4 .7 0 .05 .4 .7|0 .05 0 -.7";
        case 'N': return "-.35 -.7 -.35 .7 .35 -.7 .35 .7";
        case 'E': return ".35 .7 -.35 .7 -.35 -.7 .35 -.7|-.35 0 .2 0";
        case 'W': return "-.45 .7 -.22 -.7 0 .2 .22 -.7 .45 .7";
        case 'R': return "-.35 -.7 -.35 .7 .2 .7 .38 .45 .38 .2 .2 0 -.35 0|-.05 0 .38 -.7";
        case 'Z': return "-.35 .7 .35 .7 -.35 -.7 .35 -.7";
        default: return nullptr;
    }
}
static float glyphD(char ch, V2 q) {   // q in glyph units
    if (ch == 'O' || ch == '0') return std::fabs(len(V2{q.x / 0.38f, q.y / 0.7f}) - 1.f) * 0.38f;
    const char* s = strokes(ch); if (!s) return 1e9f;
    float d = 1e9f; V2 prev{0, 0}; bool have = false;
    const char* c = s;
    while (*c) {
        if (*c == '|') { have = false; c++; continue; }
        char* e; float x = std::strtof(c, &e); c = e; float y = std::strtof(c, &e); c = e;
        V2 pt{x, y};
        if (have) d = std::min(d, sdSeg(q, prev, pt));
        prev = pt; have = true;
        while (*c == ' ') c++;
    }
    return d;
}
// distance to text centred at o, letter height 1.4*sz, showing the first `n` letters
static float textD(V2 p, const char* s, V2 o, float sz, float n = 1e9f, float wave = 0, float t = 0) {
    int L = (int)std::strlen(s); float adv = 1.05f * sz, x0 = o.x - (L - 1) * adv * 0.5f;
    if (std::fabs(p.y - o.y) > sz + std::fabs(wave) + 0.03f || std::fabs(p.x - o.x) > L * adv * 0.5f + sz) return 1e9f;
    float d = 1e9f;
    for (int i = 0; i < L && i < n; i++) {
        if (s[i] == ' ') continue;
        V2 c{x0 + i * adv, o.y + wave * std::sin(t * 8 + i * 0.9f)};
        d = std::min(d, glyphD(s[i], (p - c) * (1 / sz)) * sz);
    }
    return d;
}

struct St {
    double t; float boil, dawn, sunY, sunEyes, sunSmile, sunZ, lights;
    V2 rooster; float rAng, crowOpen, puff, flap; int crowIdx; float crowU;
    float chicks, chirp, write, dance;
};

static St prep(int f) {
    St s{}; double t = f / 24.0; s.t = t; s.boil = (float)std::floor(t * 12);
    // sun: peeks twice, sinks back asleep, then rises for real
    float peek = 0;
    for (double pk : {PEEK1, PEEK2}) { float u = (float)((t - pk) / 1.4); if (u > 0 && u < 1) peek = std::max(peek, (pk == PEEK2 ? 0.13f : 0.08f) * std::sin(u * (float)PI)); }
    s.sunY = -0.42f + peek + 0.42f * E(RISE0, RISE1, t);
    s.sunEyes = t > PEEK2 + 0.3 && t < PEEK2 + 1.0 ? 0.5f : (t > RISE0 ? 1.f : 0.f);   // 0 closed, .5 one eye, 1 open
    s.sunSmile = S(RISE0 + 0.5, RISE0 + 1.0, t);
    s.sunZ = t < RISE0 ? 1.f : 0.f;
    s.dawn = E(RISE0 - 0.3, RISE1, t) * 0.85f + 0.15f * S(0, 2, t);
    s.lights = S(CHICKS0 - 0.4, CHICKS0, t);
    // rooster: hops onto the fence post, crows three times, falls, gets up
    V2 ground{-0.02f, -0.56f};
    s.rooster = ground;
    if (t >= CLIMB0) { float u = E(CLIMB0, CLIMB1, t); s.rooster = ground + (POST + V2{0, 0.02f} - ground) * u + V2{0, 0.15f * std::sin(u * (float)PI)}; s.flap = u < 1 ? std::sin((float)t * 30) : 0; }
    s.crowIdx = -1;
    for (int i = 0; i < 3; i++) if (t >= CROW[i] - 0.4 && t < CROW[i] + CROW_LEN[i]) {
        s.crowIdx = i; s.crowU = (float)((t - CROW[i]) / CROW_LEN[i]);
        float inhale = S(CROW[i] - 0.4, CROW[i], t);
        s.puff = (0.1f + 0.12f * i) * inhale * (1 - S(CROW[i] + CROW_LEN[i] * 0.7, CROW[i] + CROW_LEN[i], t));
        s.crowOpen = t >= CROW[i] ? (0.5f + 0.5f * std::fabs(std::sin((float)(t - CROW[i]) * 9))) * (1 - S(CROW[i] + CROW_LEN[i] * 0.8, CROW[i] + CROW_LEN[i], t)) : 0;
    }
    if (t >= FALL) {
        float u = (float)std::min(1.0, (t - FALL) / 0.5);
        s.rooster = POST + V2{0.08f * u, 0.02f + 0.1f * std::sin(u * (float)PI) - (POST.y + 0.02f - ground.y) * u * u};
        s.rAng = -2.6f * u;
        if (t >= GETUP) { float g = E(GETUP, GETUP + 0.4, t); s.rAng = -2.6f * (1 - g); s.rooster = s.rooster + V2{0, 0.06f * std::sin(g * (float)PI)}; }
    }
    s.chicks = S(CHICKS0, CHICKS0 + 0.6, t);
    s.chirp = (t > CHIRP && t < CHIRP + 0.8) ? 1.f : 0.f;
    if (t > CHIRP && t < CHIRP + 0.9) { s.crowIdx = 3; s.crowOpen = 0.7f; s.crowU = (float)((t - CHIRP) / 0.9); }
    s.write = (float)((t - WRITE0) / (WRITE1 - WRITE0));
    s.dance = S(DANCE0, DANCE0 + 0.3, t);
    if (s.dance > 0) { s.rooster.y += 0.03f * std::fabs((float)std::sin(t * 7)); s.flap = std::sin((float)t * 14) * s.dance; }
    return s;
}

static void rooster(Crayon& k, const St& s, V2 p) {
    V2 q = rot(p - s.rooster, -s.rAng) * (1 / 0.13f);   // rooster units, faces right, feet at origin
    if (std::fabs(q.x) > 2.f || q.y < -0.5f || q.y > 2.6f) return;
    V2 pp = k.p; (void)pp;
    auto F = [&](float d, V3 col, float ang = 0.6f) { k.fill(d * 0.13f, col, ang); };
    auto O = [&](float d, V3 col) { k.outline(d * 0.13f, col, 0.0028f); };
    V3 OUT{0.3f, 0.2f, 0.18f};
    // legs
    for (int sg : {-1, 1}) { float l = sdSeg(q, {0.08f * sg, 0.45f}, {0.1f * sg, 0.0f}); k.line(l * 0.13f, 0.004f, {0.95f, 0.6f, 0.1f}); }
    // tail feathers
    const V3 TC[3] = {{0.2f, 0.55f, 0.3f}, {0.2f, 0.35f, 0.7f}, {0.9f, 0.45f, 0.15f}};
    for (int i = 0; i < 3; i++) {
        V2 tq = rot(q - V2{-0.55f, 0.85f}, 0.5f - i * 0.45f + 0.1f * s.flap);
        float td = len(V2{(tq.x + 0.05f) / 0.18f, (tq.y - 0.35f) / 0.45f}) - 1.f;
        F(td * 0.18f, TC[i], 1.2f); O(td * 0.18f, OUT);
    }
    // body (puffs up before a crow)
    float pr = 1 + s.puff;
    float body = len(V2{q.x / (0.62f * pr), (q.y - 0.85f) / (0.48f * pr)}) - 1.f;
    F(body * 0.48f, {0.98f, 0.95f, 0.88f}, 0.3f); O(body * 0.48f, OUT);
    // wing
    V2 wq = rot(q - V2{-0.05f, 0.9f}, 0.3f + 0.8f * s.flap);
    float wing = len(V2{(wq.x + 0.1f) / 0.32f, wq.y / 0.2f}) - 1.f;
    F(wing * 0.2f, {0.9f, 0.82f, 0.7f}, 1.0f); O(wing * 0.2f, OUT);
    // neck + head
    V2 hc{0.42f, 1.45f};
    float head = sdCircle(q - hc, 0.3f);
    head = smin(head, sdSeg(q, {0.25f, 0.95f}, hc) - 0.2f, 0.1f);
    F(head, {0.98f, 0.95f, 0.88f}, 0.3f); O(head, OUT);
    // comb and wattle
    float comb = std::min({sdCircle(q - hc - V2{-0.1f, 0.3f}, 0.11f), sdCircle(q - hc - V2{0.05f, 0.34f}, 0.12f), sdCircle(q - hc - V2{0.2f, 0.27f}, 0.1f)});
    F(comb, {0.95f, 0.15f, 0.15f}, 1.1f); O(comb, OUT);
    float wattle = len(V2{(q.x - hc.x - 0.27f) / 0.07f, (q.y - hc.y + 0.22f) / 0.11f}) - 1.f;
    F(wattle * 0.07f, {0.95f, 0.15f, 0.15f}, 1.1f);
    // beak (opens to crow)
    float op = s.crowOpen;
    V2 b1[3] = {hc + V2{0.24f, 0.02f}, hc + V2{0.24f, -0.07f}, hc + V2{0.5f, -0.02f + 0.1f * op}};
    V2 b2[3] = {hc + V2{0.24f, -0.07f}, hc + V2{0.24f, -0.12f}, hc + V2{0.45f, -0.1f - 0.12f * op}};
    float beak = std::min(sdPoly(b1, 3, q), sdPoly(b2, 3, q));
    F(beak, {1.0f, 0.75f, 0.1f}, 0.2f); O(beak, OUT);
    // eye (squeezed shut while crowing, X when fallen)
    V2 ec = hc + V2{0.1f, 0.08f};
    if (s.rAng < -1.f) { k.line(std::min(sdSeg(q, ec - V2{0.06f, 0.06f}, ec + V2{0.06f, 0.06f}), sdSeg(q, ec - V2{0.06f, -0.06f}, ec + V2{0.06f, -0.06f})) * 0.13f, 0.003f, OUT); }
    else if (op > 0.2f) k.line(std::max(std::fabs(sdCircle(q - ec + V2{0, 0.05f}, 0.07f)), -(q.y - ec.y)) * 0.13f, 0.003f, OUT);
    else { k.fill(sdCircle(q - ec, 0.06f) * 0.13f, {0.1f, 0.08f, 0.1f}, 0.f, 1.f); }
}

static V3 pixel(const St& s, float x, float y) {
    float t = (float)s.t;
    V2 sp{x, y};
    V2 p = sp * (1 / 1.2f) + V2{-0.04f, -0.3f};   // the farm is drawn zoomed in; sky writing stays in screen space
    Crayon k; k.p = p; k.boil = s.boil;
    k.tooth = 0.6f * noise(sp * 520.f) + 0.4f * noise(sp * 160.f);
    k.c = V3{0.98f, 0.96f, 0.9f} * (0.97f + 0.03f * k.tooth);
    V3 OUT{0.25f, 0.2f, 0.28f};
    // sky: navy before dawn -> morning blue, warm band at the horizon
    V3 skyTop = mix(V3{0.16f, 0.18f, 0.45f}, V3{0.45f, 0.72f, 0.98f}, s.dawn);
    V3 skyLow = mix(V3{0.45f, 0.35f, 0.6f}, V3{1.0f, 0.78f, 0.45f}, s.dawn);
    k.fill(-1.f, mix(skyLow, skyTop, sstep(-0.3f, 0.6f, y)), 0.25f, 0.8f);
    // stars fade out
    if (s.dawn < 0.6f) {
        V2 g = p * 9.f; int gx = (int)std::floor(g.x), gy = (int)std::floor(g.y);
        if (h2(gx, gy) > 0.7f && y > 0.1f) { V2 c{(gx + 0.5f) / 9.f, (gy + 0.5f) / 9.f}; float d = len(p - c) - 0.008f; k.fill(d, {1.0f, 0.95f, 0.6f}, 0.f, 1 - s.dawn / 0.6f); }
    }
    // sun with sleepy face and rotating rays
    {
        V2 c{0.02f, s.sunY}; float R = 0.15f;
        for (int i = 0; i < 12; i++) { float a = i * 0.5236f + t * (0.2f + 0.8f * s.dance); V2 dir{std::cos(a), std::sin(a)}; k.line(sdSeg(p, c + dir * (R + 0.03f), c + dir * (R + 0.08f + 0.02f * std::sin(t * 4 + i))), 0.007f, {1.0f, 0.6f, 0.1f}); }
        float d = len(p - c) - R;
        k.fill(d, {1.0f, 0.82f, 0.2f}, 1.0f); k.outline(d, {0.95f, 0.5f, 0.1f});
        for (int sg : {-1, 1}) {
            V2 ec = c + V2{sg * 0.05f, 0.03f};
            bool open = s.sunEyes > 0.9f || (s.sunEyes > 0.4f && sg > 0);
            if (open) k.fill(len(p - ec) - 0.014f, {0.25f, 0.15f, 0.1f}, 0.f, 1.f);
            else k.line(std::max(std::fabs(len(p - ec - V2{0, 0.012f}) - 0.018f), (p.y - ec.y - 0.012f)), 0.003f, {0.5f, 0.25f, 0.1f});
        }
        float sm = s.sunSmile > 0.5f ? std::max(std::fabs(len(p - c - V2{0, 0.0f}) - 0.06f), p.y - c.y + 0.02f)
                                     : sdSeg(p, c + V2{-0.02f, -0.05f}, c + V2{0.02f, -0.05f});
        k.line(sm, 0.004f, {0.6f, 0.25f, 0.1f});
        for (int sg : {-1, 1}) k.fill(len(p - c - V2{sg * 0.085f, -0.03f}) - 0.018f, {1.0f, 0.55f, 0.45f}, 0.f, 0.7f);
        if (s.sunZ > 0 && s.sunY > -0.36f) { float u = std::fmod(t * 0.8f, 1.f); k.line(textD(p, "Z", c + V2{0.14f + 0.05f * u, 0.12f + 0.1f * u}, 0.025f + 0.02f * u), 0.003f, {0.4f, 0.45f, 0.8f}); }
    }
    // hills (cover the sun's lower part)
    float hb = y - (-0.38f + 0.08f * std::sin(x * 5.f + 2.f) + 0.03f * std::sin(x * 13.f));
    k.fill(hb, {0.45f, 0.72f, 0.3f}, -0.4f); k.outline(hb, {0.25f, 0.5f, 0.2f});
    float gr = y - (-0.52f + 0.02f * std::sin(x * 9.f));
    k.fill(gr, {0.3f, 0.62f, 0.22f}, 0.9f); k.outline(gr, {0.2f, 0.45f, 0.15f});
    // house
    {
        V2 hc{-0.32f, -0.44f};
        float wall = sdBox(p - hc - V2{0, 0.1f}, {0.13f, 0.1f});
        k.fill(wall, {0.98f, 0.85f, 0.6f}, 0.2f); k.outline(wall, OUT);
        V2 roof[3] = {hc + V2{-0.17f, 0.2f}, hc + V2{0.17f, 0.2f}, hc + V2{0, 0.35f}};
        float rf = sdPoly(roof, 3, p); k.fill(rf, {0.85f, 0.2f, 0.15f}, 1.0f); k.outline(rf, OUT);
        float win = sdBox(p - hc - V2{0.06f, 0.12f}, {0.035f, 0.035f});
        k.fill(win, mix(V3{0.3f, 0.3f, 0.5f}, V3{1.0f, 0.9f, 0.3f}, s.lights), 0.f); k.outline(win, OUT);
        float door = sdBox(p - hc - V2{-0.06f, 0.06f}, {0.03f, 0.06f}); k.fill(door, {0.6f, 0.35f, 0.2f}, 1.3f); k.outline(door, OUT);
    }
    // fence
    {
        float fence = 1e9f;
        for (int i = 0; i < 4; i++) fence = std::min(fence, sdBox(p - V2{-0.06f + i * 0.11f, -0.46f}, {0.018f, 0.1f}));
        fence = std::min({fence, sdBox(p - V2{0.11f, -0.43f}, {0.2f, 0.012f}), sdBox(p - V2{0.11f, -0.5f}, {0.2f, 0.012f})});
        fence = std::min(fence, sdBox(p - POST - V2{0, -0.1f}, {0.022f, 0.1f}));
        k.fill(fence, {0.75f, 0.5f, 0.3f}, 1.4f); k.outline(fence, OUT);
    }
    // chicks
    if (s.chicks > 0) {
        for (int i = 0; i < 3; i++) {
            V2 c{-0.17f + i * 0.07f + 0.25f * (1 - s.chicks), -0.53f + 0.025f * std::fabs(std::sin(t * 8 + i * 2))};
            float b = len(p - c - V2{0, 0.03f}) - 0.032f;
            k.fill(b, {1.0f, 0.88f, 0.2f}, 0.9f); k.outline(b, {0.85f, 0.6f, 0.1f});
            V2 bk[3] = {c + V2{0.03f, 0.04f}, c + V2{0.03f, 0.025f}, c + V2{0.05f, 0.033f - 0.006f * s.chirp}};
            k.fill(sdPoly(bk, 3, p), {1.0f, 0.5f, 0.1f}, 0.f);
            k.fill(len(p - c - V2{0.012f, 0.045f}) - 0.005f, {0.1f, 0.08f, 0.1f}, 0.f, 1.f);
        }
    }
    rooster(k, s, p);
    // falling feathers
    if (s.t > FALL && s.t < FALL + 1.8) {
        for (int i = 0; i < 5; i++) {
            float u = (float)(s.t - FALL);
            V2 c = POST + V2{-0.08f + 0.05f * i + 0.04f * std::sin(u * 3 + i), 0.12f + 0.15f * (float)rnd(i, 3) - 0.22f * u};
            float fd = len(V2{(p.x - c.x) / 0.025f, (p.y - c.y) / 0.01f}) - 1.f;
            k.fill(rot(p - c, 0.5f * std::sin(u * 4 + i)).x * 0 + fd * 0.01f, {0.98f, 0.95f, 0.9f}, 0.2f); k.outline(fd * 0.01f, OUT);
        }
    }
    // crow words above the rooster
    if (s.crowIdx >= 0) {
        static const char* W[4] = {"KOO", "KUK-DU-KOO", "KUK-DU-KOO!!", "CHU CHU!"};
        static const float SZ[4] = {0.03f, 0.038f, 0.046f, 0.032f};
        int i = s.crowIdx; float u = s.crowU;
        if (u > 0) {
            V2 o = i == 3 ? V2{-0.12f, -0.36f} : V2{0.06f - 0.05f * i, 0.0f + 0.05f * i + 0.06f * u};
            if (i == 2) o.x = 0.07f;
            float d = textD(p, W[i], o, SZ[i] * (1 + 0.3f * std::exp(-u * 6)), 1e9f, 0.01f, t);
            k.line(d, 0.004f + 0.002f * i, i == 3 ? V3{0.95f, 0.6f, 0.1f} : V3{0.9f, 0.2f, 0.15f});
        }
    }
    // the sun's rays write the new year in the sky
    if (s.write > 0) {
        float n1 = s.write * 4 * 1.4f, n2 = (s.write - 0.4f) * 14;
        Crayon k2 = k; k2.p = sp;
        float d = textD(sp, "2027", {0.0f, 0.83f}, 0.09f, n1, 0.006f * s.dance, t);
        k2.line(d, 0.01f, {0.95f, 0.3f, 0.45f});
        float d2 = textD(sp, "HAPPY", {0.0f, 0.66f}, 0.05f, n2, 0.008f * s.dance, t);
        float d3 = textD(sp, "NEW YEAR", {0.0f, 0.55f}, 0.05f, n2 - 5, 0.008f * s.dance, t);
        k2.line(std::min(d2, d3), 0.006f, {0.2f, 0.4f, 0.9f});
        k.c = k2.c;
    }
    // confetti scribbles
    if (s.dance > 0) {
        V2 g = V2{x, y + t * 0.25f} * 8.f; int gx = (int)std::floor(g.x), gy = (int)std::floor(g.y);
        if (h2(gx, gy) > 0.6f && y > -0.3f) {
            V2 c{(gx + 0.5f) / 8.f, (gy + 0.5f) / 8.f - t * 0.25f};
            static const V3 CC[4] = {{0.95f, 0.3f, 0.4f}, {0.25f, 0.6f, 0.95f}, {1.0f, 0.8f, 0.2f}, {0.4f, 0.8f, 0.3f}};
            V2 a = rot(p - c, h2(gx, gy + 4) * 6 + t * 2);
            k.line(sdSeg(a, {-0.012f, 0}, {0.012f, 0}), 0.004f, CC[(gx + gy * 3 + 400) % 4]);
        }
    }
    float vig = 1 - 0.12f * (x * x * 1.5f + y * y * 0.3f);
    return k.c * vig;
}

int main(int argc, char** argv) { RAW_SRGB = true; return runFrames(argc, argv, 1, 2, prep, pixel); }
