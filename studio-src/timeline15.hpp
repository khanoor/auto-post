// shared edit clock for "Chand ka Safar" (flat explainer). V = Hindi voice line starts (tools/vo15.sh: Aman, pitched 0.92),
// SC = scene cuts. Word times were measured from the clips' pauses; re-measure if the voice or lines change.
#pragma once
namespace tl {
constexpr double V[8] = {0.30, 5.85, 8.87, 13.22, 15.80, 18.93, 21.22, 24.04};
constexpr double SC[8] = {0.0, 5.60, 8.62, 12.97, 15.55, 18.68, 20.97, 23.79};
constexpr double KYA2 = 1.36, DIST = 3.09;                       // "chaand humse...", "poore teen laakh..."
constexpr double C3 = 5.86, C2 = 6.48, C1 = 7.20, LIFT = 7.98;   // countdown words in v1
constexpr double SEP = 13.97;                                    // booster drops ("gira do")
constexpr double TLI = 16.71;                                    // engine on towards the Moon ("phir seedha")
constexpr double DAY[3] = {18.98, 19.63, 20.28};
constexpr double TOUCH = 23.42, FLAG = 24.09, ASK = 26.72, COMMENT = 29.27, END = 31.25;
}
