// shared edit clock for "Chand ka Safar" (flat explainer). V = Hindi voice line starts (tools/revoice.py: Omega),
// SC = scene cuts. Word times were measured from the clips' pauses; re-measure if the voice or lines change.
#pragma once
namespace tl {
constexpr double V[8] = {0.30, 6.74, 11.55, 17.10, 20.08, 23.73, 26.03, 29.20};
constexpr double SC[8] = {0.00, 6.49, 11.30, 16.85, 19.83, 23.48, 25.78, 28.95};
constexpr double KYA2 = 1.77, DIST = 3.48;                       // "chaand humse...", "poore teen laakh..."
constexpr double C3 = 6.74, C2 = 7.80, C1 = 9.05, LIFT = 10.22;   // countdown words in v1
constexpr double SEP = 17.99;                                    // booster drops ("gira do")
constexpr double TLI = 20.99;                                    // engine on towards the Moon ("phir seedha")
constexpr double DAY[3] = {23.78, 24.67, 25.32};
constexpr double TOUCH = 28.29, FLAG = 29.25, ASK = 31.78, COMMENT = 34.01, END = 36.2917;
}
