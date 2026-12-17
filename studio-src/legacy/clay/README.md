# Tug: a claymation reel

A 15-second vertical reel (1080×1920, 24 fps, stereo AAC). A clay chick finds a worm and plays tug-of-war.
The worm stretches thin like taffy, slips free, and sends the chick backflipping onto its bottom.
A second worm sneaks up from behind, stretches the chick's head tuft and lets go, and the chick leaps.
The camera pulls back to reveal the first worm giggling in the foreground as the chick blinks at us.

The style comes from catalogue style #370 (Claymation) in the cpp-3d-styles repo:
- Pressed superellipsoid "slabs" with flattened crowns (`sdSlab`).
- Thumbprint ridges and drag marks computed in each body's own material coordinates, so marks squash and
  stretch with the clay (`thumb`).
- A waxy, broad highlight and a little light scattering through the clay.
- Poses held for two frames, like stop-motion on twos (`tl::twos`). Light flickers slightly between exposures,
  and the fingerprints shift a touch as if the clay was handled between shots.

## Files

- `timeline.hpp` is the shared clock for every beat. Picture and sound both read it.
- `clay.cpp` is the multithreaded SDF ray-marcher. `build()` poses the chick, both worms and the camera for a frame.
  The worm is a cubic Bézier tube that gets thinner as it lengthens, so its volume stays constant.
- `sound.cpp` synthesises the soundtrack: clay thuds and squelches, stick-slip rubber creaks whose pitch follows
  the stretch, chirps, a boing and pizzicato plucks (Karplus–Strong).
- `contact.py` renders a row of frames for review.

## Build and print

    ./build.sh
    ./render 1080 1920 0 360 | ffmpeg -f rawvideo -pix_fmt rgb24 -s 1080x1920 -framerate 24 -i pipe:0 \
        -vf format=yuv420p -c:v libx264 -crf 17 out/picture.mp4
    ./sound out/sound.wav
    ffmpeg -i out/picture.mp4 -i out/sound.wav -c:v copy -c:a aac -b:a 192k -movflags +faststart tug-claymation-reel.mp4
