#!/usr/bin/env python3
# Shim: Remotion's stripped FFmpeg lacks the rawvideo demuxer.
# Rewrites "-f rawvideo -pix_fmt rgb24 -s WxH ... -i pipe:0" into a PNG image2pipe
# and converts the raw RGB24 frames on stdin to PNGs (stdlib zlib, level 1).
import os, sys, struct, zlib, subprocess, threading
D = os.environ.get("FFMPEG_DIR", os.path.expanduser("~/fifa-short/node_modules/@remotion/compositor-darwin-arm64"))
env = dict(os.environ, DYLD_LIBRARY_PATH=D)
a = sys.argv[1:]
if "rawvideo" not in a:
    os.execve(D + "/ffmpeg", [D + "/ffmpeg"] + a, env)
i = a.index("-f"); assert a[i + 1] == "rawvideo"
w, h = map(int, a[a.index("-s") + 1].split("x"))
out = []
skip = 0
for j, x in enumerate(a):
    if skip: skip -= 1; continue
    if x in ("-f", "-pix_fmt", "-s") and j < a.index("-i"):
        skip = 1; continue
    out.append(x)
k = out.index("-i")
out[k:k] = ["-f", "image2pipe", "-c:v", "png"]
p = subprocess.Popen([D + "/ffmpeg"] + out, stdin=subprocess.PIPE, env=env)
def chunk(t, d): return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d))
ihdr = chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0))
n = w * h * 3; row = w * 3
src = sys.stdin.buffer
while True:
    buf = src.read(n)
    if not buf: break
    if len(buf) != n: sys.exit("short frame")
    raw = b"".join(b"\0" + buf[y * row:(y + 1) * row] for y in range(h))
    try:
        p.stdin.write(b"\x89PNG\r\n\x1a\n" + ihdr + chunk(b"IDAT", zlib.compress(raw, 1)) + chunk(b"IEND", b""))
    except BrokenPipeError: break
p.stdin.close()
sys.exit(p.wait())
