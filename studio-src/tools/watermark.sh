#!/bin/bash
# Burn the channel watermark into a finished reel:  ./tools/watermark.sh in.mp4 out.mp4
# "round2.ai", centred left-right, just above the bottom caption (y=1350 of 1920), white at 40% opacity
# with a soft shadow. Re-encodes the video only; the audio is copied unchanged.
# Needs an ffmpeg with drawtext: WM_FFMPEG, else ffmpeg on PATH if it has drawtext, else the imageio_ffmpeg one in ../.venv.
set -euo pipefail
IN=$1; OUT=$2
HERE="$(cd "$(dirname "$0")/.." && pwd)"
FF=${WM_FFMPEG:-}
if [ -z "$FF" ] && command -v ffmpeg >/dev/null 2>&1 && ffmpeg -hide_banner -filters 2>/dev/null | grep -q ' drawtext '; then FF=ffmpeg; fi
if [ -z "$FF" ]; then FF=$(ls "$HERE"/../../.venv/lib/python3*/site-packages/imageio_ffmpeg/binaries/ffmpeg-* 2>/dev/null | head -1); fi
[ -n "$FF" ] || { echo "watermark: no ffmpeg with drawtext found (set WM_FFMPEG)" >&2; exit 1; }
FONT=${WM_FONT:-/System/Library/Fonts/Supplemental/Arial Rounded Bold.ttf}
TMP="$OUT.wm.tmp.mp4"
"$FF" -hide_banner -loglevel error -y -i "$IN" \
  -vf "drawtext=fontfile='${FONT}':text='round2.ai':fontsize=62:fontcolor=white@0.4:shadowcolor=black@0.24:shadowx=3:shadowy=3:x=(w-text_w)/2:y=h*1350/1920" \
  -c:v libx264 -preset medium -crf 18 -maxrate 12M -bufsize 24M -pix_fmt yuv420p -c:a copy -movflags +faststart "$TMP"
mv "$TMP" "$OUT"
