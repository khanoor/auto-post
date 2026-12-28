# Studio reel styles: rotation guide

When the owner says **"make video"** (or "make N videos"), make each new reel in the **next style of the rotation**,
one style per video, then move the pointer. After style 9, start again at style 1.
Every reel is a **new original story** (no copyrighted characters), 9:16, 1080x1920, 24 fps, ~20 s,
for a Hindi kids' / family audience (Hinglish captions).

## Owner's rule since 23 Dec 2026: one style for everything

**Voice from 5 Feb 2027 on (owner's choice, 28 Dec 2026): "Omega"**, free and offline: write every line of `voice/sNN.md` in
Devanagari, the opening too, then `../../tts-kokoro/venv/bin/python -I tools/voomega.py sNN` (speed 1.12) in place of `tools/voflat.py`.
Reels up to s49 keep the old Aman voice described below.

**Every new studio reel uses style 9 (Flat explainer) with the same voice as "Chand ka Safar"** (`rocket.cpp` look,
`sound15.cpp` mix, `tools/vo15.sh` voice: Aman, DEEP 0.92, opening line in Hinglish Latin letters). Format: an
educational "Kya aap jaante hain?" reel, Hindi voice-over, Hinglish captions, fact cards, ending with a question +
"comment karke batao". The 9-style rotation below is paused; keep it only as a record of past reels.

## Next style

**NEXT = 2** (Claymation)
<!-- update this number after every reel; it is the only state the rotation needs -->

Next free posting date: **5 Feb 2027** (studio queue is full up to 4 Feb; s18-s49 on 4 Jan - 4 Feb are all style 9, flat explainer; s45-s49 tell the fact as a story with characters, built on `story.hpp`). One reel per day at 19:17 IST.

Every reel carries the channel watermark **round2.ai**: white, 40% opacity, Arial Rounded Bold 62 px, centred left-right at y=1350 of 1920 (just above the bottom caption). `render.sh` adds it automatically through `tools/watermark.sh` (set `WATERMARK=0` to skip); for a finished video run `./tools/watermark.sh in.mp4 out.mp4`. Reels from 4 Jan (s18) onward have it; s01-s17 do not.

## The rotation

| # | Style | Made so far | Source to start from | Render time (20 s) | Key look rules |
|---|---|---|---|---|---|
| 1 | 3D animated (cinematic, cartoon-movie look) | s01 Makdi Chef, s09 Chhotu Penguin, s17 Ped ki Kahani (`tree3d.cpp`, 12 s) | `pen.cpp` + `rm3d.hpp` + `sound7.cpp` (faster; legacy: `legacy/3d-spider/`) | ~7 min | Real 3D, soft key light, ACES, 4 spp + motion blur; characters with big expressive eyes |
| 2 | Claymation | s02 Chuzza vs Keeda, s10 Motu Haathi | `haathi.cpp` + `rm3d.hpp` + `sound8.cpp` (legacy: `legacy/clay/`) | ~10 min | Flattened clay slabs, thumbprint bumps, waxy highlight, animate on twos, light flicker |
| 3 | Paper craft (layered cut paper) | s03 Kaagaz ki Naav, s11 Laali aur Surajmukhi | `paper2.cpp` + `sound9.cpp` | ~1.5 min | Flat paper layers, drop shadows between layers, pale cut edges, paper grain, spring pop-ups |
| 4 | Glowing night (light, fireflies) | s04 Jugnu ki Roshni, s12 Chhota Taara | `taara.cpp` + `sound10.cpp` | ~1.5 min | Dark sky, additive glows + trails, light falling on silhouettes; keep exposure tame (soft knee) |
| 5 | Japanese woodblock print | s05 Mendhak ki Chhatri, s13 Kachhue ki Sawaari | `wood2.cpp` + `sound11.cpp` | ~1.5 min | Flat inks + black key lines, bokashi gradients, seigaiha waves, diagonal rain, washi fibres, print border |
| 6 | 8-bit pixel art | s06 Billi aur Oon ka Gola, s14 Bholu ka Naya Saal | `pixny.cpp` + `sound12.cpp` | <1 min | 120x213 logical canvas x9, 1-px outlines, Bayer-dithered sky, 12 fps, bitmap icons; chiptune sound |
| 7 | Crayon drawing | s07 Chhota Rocket, s15 Kukdoo ki Nayi Subah | `kukdoo.cpp` + `sound13.cpp` | ~3 min | Wax hatch fills over paper tooth, wobbly boiling outlines on twos, kid-drawing shapes; cap bitrate (big files) |
| 8 | Watercolour storybook | s08 Barfila Dost, s16 Khargosh ki Patang | `patang.cpp` + `sound14.cpp` | ~5 min | Transparent multiply washes, pigment pooling at wobbly edges, granulation, pen lines, white gouache highlights |
| 9 | Flat explainer (vector motion graphics + Hindi voice-over) | s18 Chand ka Safar (rocket Earth to Moon, 31 s, 4 Jan); s19-s28 science explainers (5-14 Jan) | s18: `rocket.cpp` + `sound15.cpp` + `timeline15.hpp`; s19+: `flatNN.cpp` + `reelNN.hpp` + `soundNN.cpp` on the shared `flat.hpp`/`soundflat.hpp` toolkit, voice lines in `voice/sNN.md`, built with `tools/voflat.py sNN` (up to s49; then `tools/voomega.py`) then `tools/flatreel.sh NN [check]` | ~4.5 min (31 s) | Flat fills + ink outlines, one character centre-stage, top banner, pinned fact cards, caption pill with saffron/green tabs, sunburst on big beats; keep text inside y -0.56..0.80 (Instagram UI) |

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
   8 hashtags, a `Keywords: a, b, c` line with at least 30 plain English keywords (Instagram caption; `yt.py` moves them to YouTube tags), `---` then "Post time: shaam 7:17 baje (DD Dec)"), append the folder to `autopost/queue_studio.txt`,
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

Shared helpers: `sfx.hpp` (chirp, boing, splash, thud, pop, sparkle, tune, chords on top of `synth.hpp`); `picture.sh <binary> <outdir> <frames>` renders the picture only, so several reels can be queued one after another.

Style 9 extras: on-screen text is rendered once with macOS CoreText (`./out15/render --texts | ./tools/textmask.sh out15/text.bin`),
and the Hindi voice-over comes from the built-in male voice Aman (en_IN, reads Devanagari), pitched down a little (DEEP 0.92; 0.84 was too deep) for a fuller male voice (owner wants male, not Lekha); write the opening line in Hinglish Latin letters (Aman read the Devanagari opening as non-Hindi), via `tools/vo15.sh out15/vo`. Time the scenes to the voice clips
(measure them first), so these reels run longer than 20 s. The Remotion ffmpeg has no `fps`/`select` filters: pull check
frames with the full build in `../.venv` (`imageio_ffmpeg`).
