// Shared bits for the 2.5D layered reels: math, noise, easing, threaded frame output.
#pragma once
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <string>
#include <thread>
#include <vector>

constexpr double PI = 3.14159265358979323846;
struct V2 { float x, y; };
struct V3 { float x, y, z; };
static inline V2 operator+(V2 a, V2 b) { return {a.x + b.x, a.y + b.y}; }
static inline V2 operator-(V2 a, V2 b) { return {a.x - b.x, a.y - b.y}; }
static inline V2 operator*(V2 a, float s) { return {a.x * s, a.y * s}; }
static inline float dot(V2 a, V2 b) { return a.x * b.x + a.y * b.y; }
static inline float len(V2 a) { return std::sqrt(dot(a, a)); }
static inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
static inline V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
static inline V3 operator*(V3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
static inline V3 operator*(V3 a, V3 b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
static inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline float len(V3 a) { return std::sqrt(dot(a, a)); }
static inline V3 norm(V3 a) { float l = len(a); return l > 1e-9f ? a * (1 / l) : V3{0, 0, 1}; }
static inline float sq(float x) { return x * x; }
static inline float mixf(float a, float b, float t) { return a + (b - a) * t; }
static inline V3 mix(V3 a, V3 b, float t) { return a + (b - a) * t; }
static inline float clampf(float x, float a, float b) { return x < a ? a : x > b ? b : x; }
static inline float sstep(float a, float b, float x) { float t = clampf((x - a) / (b - a), 0, 1); return t * t * (3 - 2 * t); }
static inline V2 rot(V2 p, float a) { float c = std::cos(a), s = std::sin(a); return {c * p.x - s * p.y, s * p.x + c * p.y}; }

static inline uint32_t hash(uint32_t x) { x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; x ^= x >> 16; return x; }
static inline double rnd(uint32_t a, uint32_t b = 0) { return hash(a * 9781u + hash(b + 0x9e3779b9u)) / 4294967296.0; }
static inline float h2(int x, int y) { return hash((uint32_t)x * 73856093u ^ (uint32_t)y * 19349663u) / 4294967296.0f; }
static float noise(V2 p) {
    int ix = (int)std::floor(p.x), iy = (int)std::floor(p.y);
    float fx = p.x - ix, fy = p.y - iy;
    fx = fx * fx * (3 - 2 * fx); fy = fy * fy * (3 - 2 * fy);
    return mixf(mixf(h2(ix, iy), h2(ix + 1, iy), fx), mixf(h2(ix, iy + 1), h2(ix + 1, iy + 1), fx), fy);
}
static float fbm(V2 p, int oct = 4) { float s = 0, a = .5f; for (int i = 0; i < oct; i++) { s += a * noise(p); p = p * 2.03f + V2{1.7f, 9.2f}; a *= .5f; } return s; }

static inline double ss(double a, double b, double t) { double x = std::clamp((t - a) / (b - a), 0.0, 1.0); return x * x * (3 - 2 * x); }
static inline double ease(double a, double b, double t) {
    double x = std::clamp((t - a) / (b - a), 0.0, 1.0);
    return x < .5 ? 4 * x * x * x : 1 - std::pow(-2 * x + 2, 3) / 2;
}
// springy pop-up: overshoots then settles (0 -> 1)
static inline double spring(double a, double dur, double t) {
    double x = (t - a) / dur;
    if (x <= 0) return 0;
    return 1 - std::exp(-x * 5.5) * std::cos(x * 11.0);
}
static inline float sdBox(V2 p, V2 b) { V2 q{std::fabs(p.x) - b.x, std::fabs(p.y) - b.y}; return len(V2{std::max(q.x, 0.f), std::max(q.y, 0.f)}) + std::min(std::max(q.x, q.y), 0.f); }
static inline float sdCircle(V2 p, float r) { return len(p) - r; }
static inline float sdSeg(V2 p, V2 a, V2 b) { V2 pa = p - a, ba = b - a; float h = clampf(dot(pa, ba) / dot(ba, ba), 0, 1); return len(pa - ba * h); }
// signed distance to a polygon (any shape, counter- or clockwise)
static inline float sdPoly(const V2* v, int n, V2 p) {
    float d = dot(p - v[0], p - v[0]), sg = 1;
    for (int i = 0, j = n - 1; i < n; j = i, i++) {
        V2 e = v[j] - v[i], w = p - v[i];
        V2 b = w - e * clampf(dot(w, e) / dot(e, e), 0, 1);
        d = std::min(d, dot(b, b));
        bool c1 = p.y >= v[i].y, c2 = p.y < v[j].y, c3 = e.x * w.y > e.y * w.x;
        if ((c1 && c2 && c3) || (!c1 && !c2 && !c3)) sg = -sg;
    }
    return sg * std::sqrt(d);
}
static inline float smin(float a, float b, float k) { float h = clampf(.5f + .5f * (b - a) / k, 0, 1); return mixf(b, a, h) - k * h * (1 - h); }

static inline float aces(float x) { x *= 0.65f; return clampf((x * (2.51f * x + 0.03f)) / (x * (2.43f * x + 0.59f) + 0.14f), 0, 1); }
static bool RAW_SRGB = false;  // pixel art: colours are already display values, no tonemap
static inline uint8_t toByte(float lin, float dither) {
    float s = lin <= 0.0031308f ? lin * 12.92f : 1.055f * std::pow(lin, 1 / 2.4f) - 0.055f;
    return (uint8_t)(clampf(s + dither, 0, 1) * 255 + 0.5f);
}

// Minimal PNG writer: stored (uncompressed) deflate blocks, so encoding costs almost nothing.
static uint32_t crcTab[256];
static void crcInit() { for (uint32_t n = 0; n < 256; n++) { uint32_t c = n; for (int k = 0; k < 8; k++) c = c & 1 ? 0xedb88320u ^ (c >> 1) : c >> 1; crcTab[n] = c; } }
static uint32_t crc(const uint8_t* b, size_t n, uint32_t c = 0xffffffffu) { for (size_t i = 0; i < n; i++) c = crcTab[(c ^ b[i]) & 255] ^ (c >> 8); return c; }
static void be32(std::vector<uint8_t>& v, uint32_t x) { v.push_back(x >> 24); v.push_back(x >> 16); v.push_back(x >> 8); v.push_back(x); }
static void chunk(std::vector<uint8_t>& out, const char* t, const std::vector<uint8_t>& d) {
    be32(out, (uint32_t)d.size());
    std::vector<uint8_t> td(t, t + 4); td.insert(td.end(), d.begin(), d.end());
    out.insert(out.end(), td.begin(), td.end());
    be32(out, crc(td.data(), td.size()) ^ 0xffffffffu);
}
static std::vector<uint8_t> encodePNG(const std::vector<uint8_t>& rgb, int W, int H) {
    std::vector<uint8_t> raw; raw.reserve((size_t)(W * 3 + 1) * H);
    for (int y = 0; y < H; y++) { raw.push_back(0); raw.insert(raw.end(), rgb.begin() + (size_t)y * W * 3, rgb.begin() + (size_t)(y + 1) * W * 3); }
    std::vector<uint8_t> z{0x78, 0x01};
    uint32_t a = 1, b = 0;
    for (uint8_t c : raw) { a = (a + c) % 65521; b = (b + a) % 65521; }
    for (size_t i = 0; i < raw.size(); i += 65535) {
        size_t n = std::min<size_t>(65535, raw.size() - i);
        z.push_back(i + n >= raw.size()); z.push_back(n & 255); z.push_back(n >> 8); z.push_back(~n & 255); z.push_back((~n >> 8) & 255);
        z.insert(z.end(), raw.begin() + i, raw.begin() + i + n);
    }
    be32(z, (b << 16) | a);
    std::vector<uint8_t> out{0x89, 'P', 'N', 'G', 13, 10, 26, 10}, hd;
    be32(hd, W); be32(hd, H); hd.insert(hd.end(), {8, 2, 0, 0, 0});
    chunk(out, "IHDR", hd); chunk(out, "IDAT", z); chunk(out, "IEND", {});
    return out;
}

// Render frames FIRST..FIRST+COUNT-1 to stdout as a stream of PNGs. `pixel(frame, u, v)` gets normalized coords:
// u in [-aspect, aspect]... we pass (x, y) in units where the frame height spans [-1, 1] (y up).
// `hold` > 1 repeats each rendered pose that many frames (stop-motion on twos).
template <class Prep, class Pix>
int runFrames(int argc, char** argv, int spp, int hold, Prep prep, Pix pixel) {
    if (argc < 5) { std::fprintf(stderr, "usage: render W H FIRST COUNT\n"); return 2; }
    int W = std::stoi(argv[1]), H = std::stoi(argv[2]), first = std::stoi(argv[3]), count = std::stoi(argv[4]);
    int nth = std::max(1u, std::thread::hardware_concurrency());
    std::vector<uint8_t> out((size_t)W * H * 3), png;
    crcInit();
    int lastPose = -1;
    const float jx[4] = {-0.25f, 0.25f, -0.25f, 0.25f}, jy[4] = {-0.25f, -0.25f, 0.25f, 0.25f};
    for (int f = first; f < first + count; f++) {
        int pose = f / hold;
        if (pose != lastPose) {
            auto st = prep(pose * hold);
            std::atomic<int> row{0};
            auto work = [&]() {
                for (int y; (y = row++) < H;)
                    for (int x = 0; x < W; x++) {
                        V3 acc{0, 0, 0};
                        for (int s = 0; s < spp; s++) {
                            float px = x + 0.5f + (spp > 1 ? jx[s] : 0), py = y + 0.5f + (spp > 1 ? jy[s] : 0);
                            acc = acc + pixel(st, (2 * px - W) / H, (H - 2 * py) / H);
                        }
                        acc = acc * (1.f / spp);
                        float d = ((float)rnd((uint32_t)(x + y * 4099), (uint32_t)pose) - 0.5f) * 0.012f;
                        size_t i = ((size_t)y * W + x) * 3;
                        if (RAW_SRGB) { out[i] = (uint8_t)(clampf(acc.x, 0, 1) * 255 + .5f); out[i + 1] = (uint8_t)(clampf(acc.y, 0, 1) * 255 + .5f); out[i + 2] = (uint8_t)(clampf(acc.z, 0, 1) * 255 + .5f); }
                        else { out[i] = toByte(aces(acc.x), d); out[i + 1] = toByte(aces(acc.y), d); out[i + 2] = toByte(aces(acc.z), d); }
                    }
            };
            std::vector<std::thread> th;
            for (int i = 0; i < nth; i++) th.emplace_back(work);
            for (auto& t : th) t.join();
            lastPose = pose;
            png = encodePNG(out, W, H);
            std::fprintf(stderr, "frame %d\n", f);
        }
        std::fwrite(png.data(), 1, png.size(), stdout);
        std::fflush(stdout);
    }
    return 0;
}
