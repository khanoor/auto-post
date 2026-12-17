# Studio reel styles: rotation guide

When the owner says **"make video"** (or "make N videos"), make each new reel in the **next style of the rotation**,
one style per video, then move the pointer. After style 8, start again at style 1.
Every reel is a **new original story** (no copyrighted characters), 9:16, 1080x1920, 24 fps, ~20 s,
for a Hindi kids' / family audience (Hinglish captions).

## Next style

**NEXT = 1** (3D animated)
<!-- update this number after every reel; it is the only state the rotation needs -->

Next free posting date: **26 Dec 2026** (studio queue is full up to 25 Dec). One reel per day at 19:17 IST.

## The rotation

| # | Style | Made so far | Source to start from | Render time (20 s) | Key look rules |
|---|---|---|---|---|---|
| 1 | 3D animated (cinematic, cartoon-movie look) | s01 Makdi Chef | `legacy/3d-spider/` (SDF ray-march, raw mode) | ~45-60 min | Real 3D, soft key light, ACES, 4 spp + motion blur; characters with big expressive eyes |
| 2 | Claymation | s02 Chuzza vs Keeda | `legacy/clay/` (raw mode) | ~45 min | Flattened clay slabs, thumbprint bumps, waxy highlight, animate on twos, light flicker |
| 3 | Paper craft (layered cut paper) | s03 Kaagaz ki Naav | `paper.cpp` + `sound1.cpp` | ~1.5 min | Flat paper layers, drop shadows between layers, pale cut edges, paper grain, spring pop-ups |
| 4 | Glowing night (light, fireflies) | s04 Jugnu ki Roshni | `glow.cpp` + `sound2.cpp` | ~1.5 min | Dark sky, additive glows + trails, light falling on silhouettes; keep exposure tame (soft knee) |
| 5 | Japanese woodblock print | s05 Mendhak ki Chhatri | `wood.cpp` + `sound3.cpp` | ~1.5 min | Flat inks + black key lines, bokashi gradients, seigaiha waves, diagonal rain, washi fibres, print border |
| 6 | 8-bit pixel art | s06 Billi aur Oon ka Gola | `pix.cpp` + `sound4.cpp` | <1 min | 120x213 logical canvas x9, 1-px outlines, Bayer-dithered sky, 12 fps, bitmap icons; chiptune sound |
| 7 | Crayon drawing | s07 Chhota Rocket | `crayon.cpp` + `sound5.cpp` | ~3 min | Wax hatch fills over paper tooth, wobbly boiling outlines on twos, kid-drawing shapes; cap bitrate (big files) |
| 8 | Watercolour storybook | s08 Barfila Dost | `water.cpp` + `sound6.cpp` | ~5 min | Transparent multiply washes, pigment pooling at wobbly edges, granulation, pen lines, white gouache highlights |

Shared code: `common.hpp` (math, SDFs, threaded frame loop, PNG output, `RAW_SRGB` for display-colour styles),
`synth.hpp` (plucks, bells, pads, noise, glides, rumble, reverb, WAV), `sheet.py` (contact sheet of `fNNN.png`).

## Recipe for one new reel

1. Read the NEXT style above. Write a new original 20 s story with a clear hook in the first 1-2 s,
   one character with a face, one funny/surprising beat, and an ending that can loop.
2. Copy the style's source to a new `sceneN.cpp`, `soundN.cpp`, `timelineN.hpp` (beat times shared by picture and sound).
3. Check stills: build with `c++ -O3 -std=c++20 -march=native -o sceneN sceneN.cpp`, render ~10 key frames at 540x960 (`./sceneN 540 960 FRAME 1 > outN/fFRAME.png`), `python3 sheet.py outN`, look at `outN/sheet.png`, fix, repeat.
4. Full render: `./render.sh . sceneN.cpp soundN.cpp outN 480` (add `raw` for the legacy 3D/clay renderers,
   which take ~45-60 min - run them in the background).
5. Check: ffprobe line shows 480 frames / 20.0 s; pull frames from `outN/final.mp4` into a sheet and look;
   sound levels steady (no long silences, peak < 1.0). File must be < 95 MB (GitHub limit 100 MB).
6. Schedule: on a branch, add `reels/studio/sNN_DDmon_name/reel.mp4` + `caption.txt` (Hinglish line, question for comments,
   8 hashtags, `---` then "Post time: shaam 7:17 baje (DD Dec)"), append the folder to `autopost/queue_studio.txt`,
   add the folder + style name to `STYLES` in `autopost/insights.py`.
7. Simulate the bot day by day on a scratch copy (`post.py decide --now ...`, `yt.py decide --now ...` with `YT_DRY_RUN=1`)
   and confirm each studio reel lands on its own day at 19:17 on Instagram and YouTube.
8. Merge to `main` and push (the owner has asked for this every time), check the raw.githubusercontent link returns 200.
9. Update **NEXT** and "Next free posting date" in this file. Send the owner the video(s).

## Notes

- Insights: Actions -> Instagram Auto Post -> Run workflow -> `insights` builds a ranked table of all studio reels.
  Once there is real data, consider putting the winning styles more often in the rotation (ask the owner first).
- FFmpeg here is Remotion's build (`~/fifa-short/node_modules/@remotion/compositor-darwin-arm64`, or set `FFMPEG_DIR`, needs
  `DYLD_LIBRARY_PATH`); it reads PNG pipes but not raw video, hence `tools/raw2png-ffmpeg.py` for the legacy renderers.
  If a normal `ffmpeg` is installed later, `render.sh` uses it automatically.
- Only the source code is backed up to GitHub (`studio-src/.gitignore` keeps renders, binaries and frames out).
