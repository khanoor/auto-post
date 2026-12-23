// "Chand ka Safar": Hindi voice-over (out15/vo, tools/vo15.sh) over a light space-adventure bed + effects.
#include "sfx.hpp"
#include "timeline15.hpp"
#include <cstring>
#include <string>
using namespace tl;

// 16-bit PCM WAV -> mono floats (48 kHz expected)
static std::vector<float> readWav(const std::string& fn) {
    FILE* f = std::fopen(fn.c_str(), "rb");
    if (!f) { std::fprintf(stderr, "missing %s (run tools/vo15.sh out15/vo)\n", fn.c_str()); std::exit(1); }
    std::vector<uint8_t> b; uint8_t buf[65536]; size_t n;
    while ((n = std::fread(buf, 1, sizeof buf, f)) > 0) b.insert(b.end(), buf, buf + n);
    std::fclose(f);
    int ch = 1; size_t i = 12; std::vector<float> out;
    while (i + 8 <= b.size()) {
        uint32_t sz; std::memcpy(&sz, &b[i + 4], 4);
        if (!std::memcmp(&b[i], "fmt ", 4)) ch = b[i + 10];
        if (!std::memcmp(&b[i], "data", 4)) {
            size_t ns = std::min<size_t>(sz, b.size() - i - 8) / 2;
            for (size_t k = 0; k + ch <= ns; k += ch) { int16_t v; std::memcpy(&v, &b[i + 8 + k * 2], 2); out.push_back(v / 32768.f); }
            break;
        }
        i += 8 + sz + (sz & 1);
    }
    return out;
}

int main() {
    Mix m(END);
    // voice: louder than everything else, tiny bit of room
    float vpk = 1e-4f; std::vector<std::vector<float>> vo;
    for (int i = 0; i < 8; i++) { vo.push_back(readWav("out15/vo/v" + std::to_string(i) + ".wav")); for (float x : vo.back()) vpk = std::max(vpk, std::fabs(x)); }
    std::vector<float> duck(m.n(), 0.f);
    for (int i = 0; i < 8; i++) {
        size_t s0 = size_t(V[i] * SR);
        for (size_t k = 0; k < vo[i].size(); k++) { m.add(s0 + k, vo[i][k] / vpk * 0.62f, 0, 0.04f); if (s0 + k < duck.size()) duck[s0 + k] = 1; }
    }
    // music bed on its own Mix so it can be ducked under the voice
    Mix bed(END);
    const int ch[4][3] = {{60, 64, 67}, {55, 59, 62}, {57, 60, 64}, {53, 57, 60}};  // C G Am F
    const int arp[8] = {0, 1, 2, 1, 0, 2, 1, 2};
    for (double t = 0.0; t < END - 1.0; t += 0.25) {
        int bar = int(t / 2.0) % 4, step = int(t / 0.25) % 8;
        bool coast = t >= SC[5] && t < SC[6];
        if (!coast) pluck(bed, t, midi(ch[bar][arp[step]] + 12), 0.03f, (step % 2 ? 0.25f : -0.25f), 0.8, 0.3f, 0.55f);
        if (step == 0) for (int k = 0; k < 3; k++) pad(bed, t, 2.0, midi(ch[bar][k]), 0.012f, 0, 0.6f, 0.3);
        if (step % 4 == 0 && t > SC[1] && !coast) glide(bed, t, 0.12, 90, 50, 0.05f, 0, 0.05f, 0.2f);  // soft kick
    }
    // smooth duck envelope (attack 60 ms, release 300 ms) -> bed at ~35% under speech
    float env = 0;
    for (size_t i = 0; i < m.n(); i++) {
        float tgt = duck[i], k = tgt > env ? 1.f / (0.06f * SR) : 1.f / (0.3f * SR);
        env += (tgt - env) * k;
        float g = 1 - 0.65f * env;
        m.L[i] += bed.L[i] * g; m.R[i] += bed.R[i] * g; m.sendL[i] += bed.sendL[i] * g; m.sendR[i] += bed.sendR[i] * g;
    }
    // effects
    sparkle(m, 0.05, 6, 0, 0.025f);
    popfx(m, DIST, 0.2f, 0.07f); bell(m, DIST + 0.05, midi(88), 0.03f, 0.2f, 0.6, 0.4f);
    for (double t : SC) if (t > 0) whoosh(m, t - 0.12, 0.35, 0, 0.05f);
    for (double t : {C3, C2, C1}) bell(m, t, midi(81), 0.05f, 0, 0.5, 0.3f);
    bell(m, LIFT, midi(93), 0.05f, 0, 0.8, 0.4f);
    rumble(m, C1 + 0.2, 2.2, 0.12f);
    noise(m, LIFT, SC[3] - LIFT, 140, 260, 0.03f, 0, 0.3, 0.7, 0.1f);  // engine roar through the climb
    for (double t : {V[2] + 0.3, V[2] + 1.6, SEP - 0.05, SEP + 0.55, SC[4] + 0.35, TLI, V[6] + 0.2, SC[7] + 0.2}) popfx(m, t, 0.15f, 0.05f);
    thud(m, SEP, 0.18f); popfx(m, SEP, -0.1f, 0.09f); bell(m, SEP + 0.02, midi(55), 0.04f, 0, 0.4, 0.2f);
    glide(m, SEP + 0.1, 1.3, 900, 250, 0.025f, -0.2f, 0.3f, 0.2f);  // booster falling away
    noise(m, TLI, 1.3, 200, 500, 0.05f, 0.2f, 0.05, 0.8, 0.2f); glide(m, TLI, 1.2, 220, 520, 0.03f, 0.2f, 0.3f, 0.3f);
    for (int i = 0; i < 3; i++) { bell(m, DAY[i], midi(76 + 3 * i), 0.05f, -0.3f + 0.3f * i, 0.8, 0.5f); }
    for (int k = 0; k < 3; k++) pad(m, SC[5], SC[6] - SC[5], midi(72 + (k ? (k == 1 ? 4 : 7) : 0)), 0.012f, 0, 0.8f, 0.5);  // space shimmer
    noise(m, SC[6], TOUCH - SC[6], 300, 160, 0.035f, 0, 0.2, 0.7, 0.1f);  // retro burn
    thud(m, TOUCH, 0.2f); noise(m, TOUCH, 0.9, 900, 300, 0.05f, 0, 0.01, 0.6, 0.3f);
    popfx(m, FLAG, 0, 0.08f); sparkle(m, FLAG + 0.05, 10, 0, 0.03f);
    const int fan[] = {67, 72, 76, 79, -1, 76, 79, 84};
    tune(m, SC[7] + 0.05, 0.16, fan, 8, 0.045f, 0, 0);
    const int fin[4][3] = {{60, 64, 67}, {65, 69, 72}, {67, 71, 74}, {72, 76, 79}};
    chords(m, SC[7], 1.3, fin, 4, 0.015f);
    bell(m, ASK, midi(84), 0.04f, 0, 1.0, 0.5f);
    popfx(m, COMMENT, 0, 0.06f); bell(m, COMMENT + 0.05, midi(88), 0.035f, 0, 0.8, 0.5f);
    popfx(m, KYA2, -0.2f, 0.04f);
    finish(m, "out15/sound.wav", 0.3f);
}
