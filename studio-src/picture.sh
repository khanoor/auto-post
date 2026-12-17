#!/bin/bash
# Render only the picture: ./picture.sh <binary> <outdir> <frames>  -> <outdir>/picture.mp4
set -euo pipefail
FFDIR=${FFMPEG_DIR:-$HOME/fifa-short/node_modules/@remotion/compositor-darwin-arm64}
export DYLD_LIBRARY_PATH=$FFDIR
mkdir -p "$2"; START=$(date +%s)
"./$1" 1080 1920 0 "$3" 2>/dev/null | "$FFDIR/ffmpeg" -hide_banner -loglevel error -y -f image2pipe -c:v png -framerate 24 -i pipe:0 \
  -c:v libx264 -preset medium -crf 18 -maxrate 12M -bufsize 24M -pix_fmt yuv420p -movflags +faststart "$2/picture.mp4"
echo "$1 done in $(( $(date +%s) - START )) s"
