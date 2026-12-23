// Data types shared by a flat-explainer reel's header (reelNN.hpp), its picture (flatNN.cpp) and its sound (soundNN.cpp).
#pragma once
struct TDef { int font, px; const char* s; };          // on-screen text (rendered by tools/textmask.sh)
struct CapE { double t; int id; };                      // caption pill shows text `id` from time t
struct CardE { int sc, slot, t1, t2, green; double t; };  // fact card in scene sc; slot 0 left, 1 right, 2 middle
struct PillE { int sc, n, first; double t0, dt; };      // row of n pills (texts first..first+n-1), pill k lights at t0+k*dt
