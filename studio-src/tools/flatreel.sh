#!/bin/bash
# Build + render one flat-explainer reel:  ./tools/flatreel.sh 19 [check]
#   check = only render key stills to chkNN/sheet.png (every scene start + 1 s, and the last frame)
# Needs voice/sNN.md -> timelineNN.hpp + outNN/vo (python3 -I tools/voflat.py sNN), reelNN.hpp, flatNN.cpp, soundNN.cpp.
set -euo pipefail
N=$1; cd "$(dirname "$0")/.."
mkdir -p out$N
c++ -std=c++20 -O3 -ffast-math -march=native -pthread -I. flat$N.cpp -o out$N/render
./out$N/render --texts | ./tools/textmask.sh out$N/text.bin 2>/dev/null
FR=$(grep -o 'FRAMES = [0-9]*' timeline$N.hpp | grep -o '[0-9]*')
if [ "${2:-}" = check ]; then
  mkdir -p chk$N; rm -f chk$N/f*.png
  for f in $(python3 -I -c "
import re;s=open('timeline$N.hpp').read();sc=[float(x) for x in re.search(r'SC\[NL\] = \{([^}]*)\}',s).group(1).split(',')]
fr=$FR;print(' '.join(str(min(fr-1,int((x+1.2)*24))) for x in sc)+' '+str(int((sc[-1]+3)*24))+' '+str(fr-2))"); do
    ./out$N/render 540 960 $f 1 > chk$N/f$f.png 2>/dev/null
  done
  python3 sheet.py chk$N >/dev/null; echo "chk$N/sheet.png"; exit 0
fi
./render.sh . flat$N.cpp sound$N.cpp out$N $FR
