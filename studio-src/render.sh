#!/bin/bash
# One command: build a reel's picture + sound programs, render, encode, mux, check.
#   ./render.sh <dir> <scene.cpp> <sound.cpp> <outdir> <frames> [png|raw]
# Examples:
#   ./render.sh . paper.cpp sound1.cpp out1 480                 # 20 s reel (24 fps)
#   ./render.sh legacy/clay clay.cpp sound.cpp out 360 raw       # older raw-RGB renderers
# The sound program must write <outdir>/sound.wav (relative to <dir>).
# Final file: <dir>/<outdir>/final.mp4 (1080x1920, 24 fps, H.264 capped ~12 Mbps, AAC 48 kHz), with the round2.ai watermark (tools/watermark.sh).
set -euo pipefail
DIR=$1; SCENE=$2; SOUND=$3; OUT=$4; FRAMES=$5; MODE=${6:-png}
HERE="$(cd "$(dirname "$0")" && pwd)"
FFDIR=${FFMPEG_DIR:-$HOME/fifa-short/node_modules/@remotion/compositor-darwin-arm64}
if command -v ffmpeg >/dev/null 2>&1 && [ "$MODE" = png ]; then FF=ffmpeg; FP=ffprobe; else FF="$FFDIR/ffmpeg"; FP="$FFDIR/ffprobe"; export DYLD_LIBRARY_PATH=$FFDIR; fi
cd "$DIR"; mkdir -p "$OUT"
INC="-I$HERE"
c++ -std=c++20 -O3 -ffast-math -march=native -pthread $INC "$SCENE" -o "$OUT/render"
c++ -std=c++20 -O2 $INC "$SOUND" -o "$OUT/sound"
SOUND_OUT="$OUT/sound.wav" "./$OUT/sound" "$OUT/sound.wav"
START=$(date +%s)
if [ "$MODE" = raw ]; then
  "./$OUT/render" 1080 1920 0 "$FRAMES" 2>/dev/null | python3 "$HERE/tools/raw2png-ffmpeg.py" -hide_banner -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 1080x1920 -framerate 24 -i pipe:0 \
    -c:v libx264 -preset medium -crf 18 -maxrate 12M -bufsize 24M -pix_fmt yuv420p -movflags +faststart "$OUT/picture.mp4"
else
  "./$OUT/render" 1080 1920 0 "$FRAMES" 2>/dev/null | "$FF" -hide_banner -loglevel error -y -f image2pipe -c:v png -framerate 24 -i pipe:0 \
    -c:v libx264 -preset medium -crf 18 -maxrate 12M -bufsize 24M -pix_fmt yuv420p -movflags +faststart "$OUT/picture.mp4"
fi
"$FF" -hide_banner -loglevel error -y -i "$OUT/picture.mp4" -i "$OUT/sound.wav" -map 0:v -map 1:a -c:v copy -c:a aac -b:a 192k -shortest -movflags +faststart "$OUT/final.mp4"
# Channel watermark ("round2.ai"); WATERMARK=0 skips it.
[ "${WATERMARK:-1}" = 0 ] || "$HERE/tools/watermark.sh" "$OUT/final.mp4" "$OUT/final.mp4"
echo "render+encode: $(( $(date +%s) - START )) s"
"$FP" -v error -show_entries stream=codec_name,width,height,nb_frames:format=duration,size -of compact "$OUT/final.mp4"
SIZE=$(stat -f %z "$OUT/final.mp4")
[ "$SIZE" -lt 95000000 ] || echo "WARNING: final.mp4 is over 95 MB - GitHub rejects files over 100 MB; raise -crf or lower -maxrate"
