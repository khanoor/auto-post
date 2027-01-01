#!/bin/bash
# Test pictures of a flat reel at chosen seconds, in one sheet:  ./tools/stills.sh 50 out.jpg 1.5 4 6.2 ...
set -euo pipefail
N=$1; OUT=$2; shift 2; cd "$(dirname "$0")/.."; mkdir -p out$N/st; rm -f out$N/st/*.png
c++ -std=c++20 -O3 -ffast-math -march=native -pthread -I. flat$N.cpp -o out$N/render
./out$N/render --texts | ./tools/textmask.sh out$N/text.bin 2>/dev/null
i=0; for s in "$@"; do ./out$N/render 360 640 $(python3 -I -c "print(int($s*24))") 1 > out$N/st/$(printf %02d $i).png 2>/dev/null; i=$((i+1)); done
FF=$(ls ../../.venv/lib/python3*/site-packages/imageio_ffmpeg/binaries/ffmpeg-* | head -1); W=6; [ $i -lt 6 ] && W=$i
"$FF" -hide_banner -loglevel error -y -framerate 1 -i out$N/st/%02d.png -vf "crop=360:480:0:50,tile=${W}x$(( (i + W - 1) / W )):padding=4" -frames:v 1 -q:v 3 "$OUT"
