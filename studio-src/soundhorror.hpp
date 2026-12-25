// Sound for a horror-story reel: voice clips over a low drone, wind and a slow music box in a minor key, plus cues.
// Use: soundh1.cpp = #include "timelineh1.hpp" / "reelh1.hpp" / "soundhorror.hpp" (needs rl::OUT, rl::KEY, rl::CUES).
#pragma once
#include "sfx.hpp"
#include "flatdefs.hpp"
#include "hcues.hpp"
#ifndef PULSE
#define PULSE 0          // 1 = suspense reel (set in soundmN.cpp)
#endif
#ifndef WARM_AT
#define WARM_AT 1e9      // time from which the music turns warm and major
#endif
#include <algorithm>
#include <cstring>
#include <string>
static std::vector<float> readWav(const std::string& fn) {
    FILE* f = std::fopen(fn.c_str(), "rb"); if (!f) { std::fprintf(stderr, "missing %s\n", fn.c_str()); std::exit(1); }
    std::vector<uint8_t> b; uint8_t buf[65536]; size_t n; while ((n = std::fread(buf, 1, sizeof buf, f)) > 0) b.insert(b.end(), buf, buf + n); std::fclose(f);
    std::vector<float> out;
    for (size_t i = 12; i + 8 <= b.size();) { uint32_t sz; std::memcpy(&sz, &b[i + 4], 4); if (!std::memcmp(&b[i], "data", 4)) { for (size_t k = i + 8; k + 1 < std::min<size_t>(b.size(), i + 8 + sz); k += 2) { int16_t v; std::memcpy(&v, &b[k], 2); out.push_back(v / 32768.f); } break; } i += 8 + sz + (sz & 1); }
    return out;
}
static void creak(Mix& m, double t0, double dur, float a, float pan) {  // stick-slip: clicks whose rate wanders, through a woody resonance
    size_t s0 = size_t(t0 * SR), n = size_t(dur * SR); double ph = 0, y1 = 0, y2 = 0;
    for (size_t i = 0; i < n; i++) {
        double u = double(i) / n, f = 38 + 50 * std::sin(u * 5.1) * std::sin(u * 2.2) + 26 * u; ph += f / SR; double x = 0; if (ph >= 1) { ph -= 1; x = 1; }
        double w = TAU * (620 + 380 * std::sin(u * 4)) / SR, r = 0.992, y = x + 2 * r * std::cos(w) * y1 - r * r * y2; y2 = y1; y1 = y;
        m.add(s0 + i, float(y * a * 0.35 * std::min(1.0, u * 12) * std::min(1.0, (1 - u) * 8)), pan, 0.5f);
    }
}
static void cue(Mix& m, const CueE& q) {
    double t = q.t; float a = q.a;
    switch (q.k) {
    case CREAK: creak(m, t, 1.7, 0.16f * a, 0.2f); break;
    case STING: for (int n : {50, 51, 57, 63}) pad(m, t, 1.1, midi(n), 0.05f * a, 0, 0.8f, 0.02); thud(m, t, 0.3f * a); rumble(m, t, 1.6, 0.14f * a); break;
    case CHIME: bell(m, t, midi(45), 0.14f * a, 0, 3.2, 0.7f); bell(m, t, midi(57.3), 0.05f * a, 0, 2.2, 0.7f); break;
    case OWL: glide(m, t, 0.22, 420, 390, 0.05f * a, 0.5f, 0.7f, 0.1f); glide(m, t + 0.36, 0.5, 430, 370, 0.06f * a, 0.5f, 0.7f, 0.1f); break;
    case SLAM: thud(m, t, 0.5f * a); noise(m, t, 0.3, 900, 150, 0.3f * a, 0, 0.002, 0.8, 0.7f); rumble(m, t, 1.4, 0.16f * a); break;
    case TICK: noise(m, t, 0.035, 3400, 2600, 0.22f * a, 0.1f, 0.001, 3, 0.4f); glide(m, t, 0.03, 1900, 1500, 0.04f * a, 0.1f, 0.4f); break;
    case GIGGLE: for (int k = 0; k < 6; k++) glide(m, t + k * 0.13, 0.1, 760 - 34 * k, 620 - 34 * k, 0.05f * a, -0.5f + 0.15f * k, 0.8f, 0.4f); break;
    case WHISPER: for (int k = 0; k < 4; k++) noise(m, t + k * 0.19, 0.24, 2600 - 300 * (k % 2), 1500, 0.09f * a, k % 2 ? 0.5f : -0.5f, 0.05, 2, 0.9f); break;
    case THUNDER: rumble(m, t, 2.6, 0.3f * a); break;
    case STEP: thud(m, t, 0.09f * a); noise(m, t, 0.07, 900, 400, 0.05f * a, 0, 0.004, 1, 0.3f); break;
    case CALL: glide(m, t, 0.7, 330, 262, 0.045f * a, -0.2f, 0.95f, 0.5f); glide(m, t + 0.8, 1.0, 349, 247, 0.045f * a, 0.2f, 0.95f, 0.5f); break;
    case CLOTH: noise(m, t, 0.6, 900, 2600, 0.12f * a, 0, 0.15, 0.8, 0.4f); break;
    case SHIMMER: for (int k = 0; k < 9; k++) bell(m, t + 0.07 * k, midi(74 + (k * 7) % 17), 0.02f * a, 0.12f * (k - 4), 1.3, 0.9f); break;
    case RING: for (int r = 0; r < 2; r++) for (int k = 0; k < 9; k++) bell(m, t + r * 0.62 + k * 0.045, k & 1 ? 1320 : 1050, 0.028f * a, 0.1f, 0.12, 0.35f); break;
    case DING: bell(m, t, midi(81), 0.09f * a, 0.1f, 1.2, 0.6f); bell(m, t + 0.32, midi(77), 0.08f * a, 0.1f, 1.6, 0.6f); break;
    case PING: bell(m, t, midi(88), 0.06f * a, 0.1f, 0.35, 0.4f); bell(m, t + 0.09, midi(93), 0.06f * a, 0.1f, 0.6, 0.4f); break;
    case WHINE: glide(m, t, 0.28, 620, 940, 0.045f * a, -0.1f, 0.4f, 0.2f); glide(m, t + 0.32, 0.4, 900, 560, 0.045f * a, -0.1f, 0.4f, 0.2f); break;
    case LOCK: noise(m, t, 0.05, 2600, 1400, 0.25f * a, 0, 0.001, 2, 0.3f); thud(m, t + 0.09, 0.16f * a); noise(m, t + 0.1, 0.05, 1800, 900, 0.22f * a, 0, 0.001, 2, 0.3f); break;
    case HUM: glide(m, t, 2.6, 70, 128, 0.11f * a, 0, 0.3f, 0.3f); noise(m, t, 2.6, 240, 420, 0.06f * a, 0, 0.4, 1.2, 0.3f); break;
    case BEAT: for (int k = 0; k < 2; k++) { glide(m, t + 0.19 * k, 0.13, 74, 44, 0.3f * a * (1 - 0.3f * k), 0, 0.1f, 0.15f); } break;
    }
}
int main() {
    using namespace tl;
    Mix m(END), bed(END); float vpk = 1e-4f; std::vector<std::vector<float>> vo;
    for (int i = 0; i < NL; i++) { vo.push_back(readWav(std::string(rl::OUT) + "/vo/v" + std::to_string(i) + ".wav")); for (float x : vo.back()) vpk = std::max(vpk, std::fabs(x)); }
    std::vector<float> duck(m.n(), 0.f);
    for (int i = 0; i < NL; i++) { size_t s0 = size_t(V[i] * SR); for (size_t k = 0; k < vo[i].size(); k++) { m.add(s0 + k, vo[i][k] / vpk * 0.62f, 0, 0.1f); if (s0 + k < duck.size() && std::fabs(vo[i][k]) > 0.02f) duck[s0 + k] = 1; } }
    const int root[4] = {38, 38, 34, 37};
    for (int b = 0; b * 4.0 < END; b++) { int r = root[b % 4] + rl::KEY; double t = b * 4.0; if (t > WARM_AT - 2) break; for (int n : {r, r + 7, r + 12, r + 15}) pad(bed, t, 4.0, midi(n), n == r ? 0.05f : 0.022f, 0.2f * ((n & 1) ? 1 : -1), 0.8f, 1.2); }
    for (double t = 0; t < END; t += 5.3) noise(bed, t, 5.5, 380, 520, 0.035f, (float)std::sin(t), 2.2, 1.6, 0.5f);
    const int box[16] = {74, 0, 77, 0, 81, 0, 80, 0, 77, 0, 74, 0, 73, 0, 0, 0};
    if (PULSE) {
        const int arp[8] = {62, 69, 65, 69, 62, 70, 65, 68};
        for (int k = 0; k * 0.5 < std::min<double>(END - 1.5, WARM_AT); k++) { noise(bed, k * 0.5, 0.03, k & 1 ? 2400 : 3300, 1800, 0.05f, k & 1 ? 0.25f : -0.25f, 0.001, 3, 0.3f); if (k > 7) bell(bed, k * 0.5, midi(arp[k % 8] + rl::KEY), 0.02f, 0.25f * (k & 1 ? 1 : -1), 0.7, 0.5f); }
        const int ch[4][3] = {{50, 57, 66}, {47, 54, 62}, {43, 55, 59}, {45, 57, 64}}, mel[16] = {78, 0, 81, 0, 86, 0, 85, 81, 79, 0, 83, 0, 81, 0, 0, 0};
        for (int b = 0; WARM_AT + b * 3.0 < END; b++) for (int n : ch[b % 4]) pad(bed, WARM_AT + b * 3.0, std::min(3.2, END - WARM_AT - b * 3.0), midi(n), 0.034f, 0.2f * ((n & 1) ? 1 : -1), 0.7f, 0.8);
        for (int k = 0; WARM_AT + k * 0.375 < END - 0.8; k++) if (mel[k % 16]) bell(bed, WARM_AT + k * 0.375, midi(mel[k % 16]), 0.032f, 0.3f * (float)std::sin(k), 1.4, 0.7f);
    } else
    for (int k = 0; k * 0.5 < END - 1.5; k++) if (box[k % 16]) bell(bed, 0.2 + k * 0.5, midi(box[k % 16] + rl::KEY), 0.026f, 0.3f * (float)std::sin(k), 1.6, 0.8f);
    float env = 0;
    for (size_t i = 0; i < m.n(); i++) { env += (duck[i] - env) * (duck[i] > env ? 1.f / (0.05f * SR) : 1.f / (0.35f * SR)); float g = 1 - 0.5f * env; m.L[i] += bed.L[i] * g; m.R[i] += bed.R[i] * g; m.sendL[i] += bed.sendL[i] * g; m.sendR[i] += bed.sendR[i] * g; }
    for (int i = 1; i < NL; i++) whoosh(m, SC[i] - 0.15, 0.4, 0, 0.025f);
    for (auto& q : rl::CUES) if (q.t > 0 && q.t < END) cue(m, q);
    finish(m, "sound.wav", 0.38f);
}
