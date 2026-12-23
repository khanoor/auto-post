// Sound for a flat-explainer reel: Hindi voice clips (out<NN>/vo, tools/voflat.py) over a light plucky bed that ducks
// under the voice, whooshes on cuts, pops on cards/pills/captions, sunburst fanfare on the last scene.
// Use: soundNN.cpp = #include "timelineNN.hpp" / "reelNN.hpp" / "soundflat.hpp" (needs tl:: and rl:: in scope).
#pragma once
#include "sfx.hpp"
#include "flatdefs.hpp"
#include <cstring>
#include <string>

static std::vector<float> readWav(const std::string& fn) {
    FILE* f = std::fopen(fn.c_str(), "rb");
    if (!f) { std::fprintf(stderr, "missing %s (run tools/voflat.py)\n", fn.c_str()); std::exit(1); }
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
    using namespace tl;
    Mix m(END);
    std::vector<std::vector<float>> vo; float vpk = 1e-4f;
    for (int i = 0; i < NL; i++) { vo.push_back(readWav(std::string(rl::OUT) + "/vo/v" + std::to_string(i) + ".wav")); for (float x : vo.back()) vpk = std::max(vpk, std::fabs(x)); }
    std::vector<float> duck(m.n(), 0.f);
    for (int i = 0; i < NL; i++) {
        size_t s0 = size_t(V[i] * SR);
        for (size_t k = 0; k < vo[i].size(); k++) { m.add(s0 + k, vo[i][k] / vpk * 0.62f, 0, 0.04f); if (s0 + k < duck.size()) duck[s0 + k] = 1; }
    }
    Mix bed(END);
    const int ch[4][3] = {{60, 64, 67}, {55, 59, 62}, {57, 60, 64}, {53, 57, 60}};
    const int arp[8] = {0, 1, 2, 1, 0, 2, 1, 2};
    for (double t = 0.0; t < END - 1.0; t += 0.25) {
        int bar = int(t / 2.0) % 4, step = int(t / 0.25) % 8;
        pluck(bed, t, midi(ch[bar][arp[step]] + 12 + rl::KEY), 0.03f, (step % 2 ? 0.25f : -0.25f), 0.8, 0.3f, 0.55f);
        if (step == 0) for (int k = 0; k < 3; k++) pad(bed, t, 2.0, midi(ch[bar][k] + rl::KEY), 0.012f, 0, 0.6f, 0.3);
        if (step % 4 == 0 && t > SC[1]) glide(bed, t, 0.12, 90, 50, 0.05f, 0, 0.05f, 0.2f);
    }
    float env = 0;
    for (size_t i = 0; i < m.n(); i++) {
        float tgt = duck[i], k = tgt > env ? 1.f / (0.06f * SR) : 1.f / (0.3f * SR);
        env += (tgt - env) * k;
        float g = 1 - 0.65f * env;
        m.L[i] += bed.L[i] * g; m.R[i] += bed.R[i] * g; m.sendL[i] += bed.sendL[i] * g; m.sendR[i] += bed.sendR[i] * g;
    }
    sparkle(m, 0.05, 6, 0, 0.025f);
    for (int i = 1; i < NL; i++) whoosh(m, SC[i] - 0.12, 0.35, 0, 0.05f);
    for (auto& k : rl::CARDS) popfx(m, k.t, k.slot == 0 ? -0.2f : 0.2f, 0.05f);
    for (auto& r : rl::PILLS) for (int k = 0; k < r.n; k++) bell(m, r.t0 + k * r.dt, midi(72 + 2 * k + rl::KEY), 0.04f, -0.3f + 0.1f * k, 0.6, 0.4f);
    for (auto& cp : rl::CAPS) if (cp.t > 0.1 && cp.t < SC[NL - 1]) popfx(m, cp.t, 0, 0.025f);
    double fin = SC[NL - 1];
    sparkle(m, fin + 0.05, 10, 0, 0.03f);
    const int fan[] = {67, 72, 76, 79, -1, 76, 79, 84};
    tune(m, fin + 0.05, 0.16, fan, 8, 0.045f, 0, 0);
    const int f4[4][3] = {{60, 64, 67}, {65, 69, 72}, {67, 71, 74}, {72, 76, 79}};
    chords(m, fin, 1.3, f4, 4, 0.015f);
    for (auto& cp : rl::CAPS) if (cp.t > fin + 0.2) bell(m, cp.t, midi(84), 0.04f, 0, 1.0, 0.5f);
    for (double t : rl::EXTRA_POPS) if (t > 0) popfx(m, t, 0, 0.06f);
    for (double t : rl::RUMBLES) if (t > 0) rumble(m, t, 1.8, 0.16f);  // thunder (reels that need it)
#ifdef RL_HEARTBEAT
    for (auto& h : rl::HEARTS)  // lub-dub stretches: {from, to, beats per minute}
        for (double t = h[0]; t < h[1]; t += 60.0 / h[2]) { glide(m, t, 0.12, 70, 45, 0.22f, 0, 0.1f, 0.1f); glide(m, t + 0.18, 0.1, 62, 40, 0.15f, 0, 0.1f, 0.1f); }
#endif
    finish(m, "sound.wav", 0.3f);
}
