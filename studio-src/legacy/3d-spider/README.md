# Spider Chef

A 15-second vertical reel (1080×1920, 24 fps, stereo AAC). A fuzzy spider in a chef's hat cooks rice,
using its legs as tools: one pours from a cup, one stirs with a spoon, one holds the lid, and one taps impatiently.
The lid rattles, the spider startles, then lifts the lid to reveal fluffy rice and hops for joy.

All picture and sound are made by the C++ in this folder. No assets or downloads are used.

## Files

- `timeline.hpp` is the single edit clock. Every beat lives here, including the grain fall times, the tap, rattle and hop
  times, and the stir angle. Picture and sound both read it, so they stay in sync.
- `scene.cpp` is a multithreaded SDF ray-marcher. `build()` poses everything for a time `t`. Legs are two-bone IK
  with fur displacement, and anything a leg holds is attached to that leg's tip. Each pixel takes four samples,
  every one at its own shutter time, which gives anti-aliasing and motion blur.
- `sound.cpp` synthesises the soundtrack: rice plips, the stir slosh and scrape, foot taps, the lid clank and rattle,
  muffled bubbles, the reveal whoosh and a marimba cue. Output is a 48 kHz WAV.
- `proof.sh` and `contact.py` render single frames or a row of frames for review.

## Build and print

Needs clang++ (C++20) and FFmpeg with libx264 and AAC.

    ./build.sh
    ./render 1080 1920 0 360 | ffmpeg -f rawvideo -pix_fmt rgb24 -s 1080x1920 -framerate 24 -i pipe:0 \
        -vf format=yuv420p -c:v libx264 -crf 17 out/picture.mp4
    ./sound out/sound.wav
    ffmpeg -i out/picture.mp4 -i out/sound.wav -c:v copy -c:a aac -b:a 192k -movflags +faststart spider-chef-reel.mp4

A full-resolution frame takes about 5 s on an 8-core Mac. For quick looks use `python3 contact.py sheet.png 240 60 180 300`.

## Adapting it

- **Retime a beat:** edit the constants in `timeline.hpp`. Both programs follow.
- **Change the character:** see `spider()` in `scene.cpp`, which builds the body, eyes, hat and legs. `BS` scales the head and body.
- **Change the colours:** see the material switch in `shade()`.
