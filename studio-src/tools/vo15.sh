#!/bin/bash
# Hindi voice-over for "Chand ka Safar": ./tools/vo15.sh out15/vo
# Voice: Aman, the male en_IN macOS voice (it also reads Devanagari Hindi). The owner wants a deep, heavy male voice,
# so each clip is pitched down (DEEP=0.92 -> about 1.5 semitones, same length; 0.84 was too deep) with a little low-end weight.
# The opening line is written in Hinglish (Latin letters): Aman read the Devanagari opening with a non-Hindi sound,
# and the owner picked the Hinglish take. Other lines sound fine in Devanagari.
#   VOICE=Lekha DEEP=1 ./tools/vo15.sh out15/vo   -> the original female hi_IN voice, untouched
# Writes v0.wav..v7.wav (48 kHz mono); sound15.cpp places them at tl::V[i].
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
FF=${FFMPEG:-}
if [ -z "$FF" ]; then  # full ffmpeg build (Remotion's has no asetrate/atempo); comes with imageio-ffmpeg in ../../.venv
  FF=$("$HERE/../../../.venv/bin/python" -I -c "import imageio_ffmpeg; print(imageio_ffmpeg.get_ffmpeg_exe())")
fi
DEEP=${DEEP:-0.92}
mkdir -p "$1"; cd "$1"
i=0
while IFS= read -r line; do
  say -v "${VOICE:-Aman}" -r "${RATE:-180}" --file-format=WAVE --data-format=LEI16@48000 -o "raw$i.wav" "$line"
  if [ "$DEEP" = 1 ]; then cp "raw$i.wav" "v$i.wav"; else
    "$FF" -hide_banner -loglevel error -y -i "raw$i.wav" -af \
      "asetrate=48000*$DEEP,aresample=48000,atempo=1/$DEEP,highpass=f=60,lowshelf=g=4:f=180,equalizer=f=3000:t=q:w=1:g=-2,acompressor=threshold=0.125:ratio=3:attack=5:release=80:makeup=1.5" \
      -ar 48000 -ac 1 -c:a pcm_s16le "v$i.wav"
  fi
  echo "v$i $(afinfo "v$i.wav" | grep -o 'duration: [0-9.]*')"
  i=$((i+1))
done <<'LINES'
Kya aap jaante hain? Chaand humse kitna door hai? Poore teen laakh chauraasi hazaar kilometer!
तीन... दो... एक... उड़ान!
धरती से छूटने के लिए, चालीस हज़ार किलोमीटर प्रति घंटे की रफ़्तार!
खाली हिस्से गिरा दो... रॉकेट हल्का!
धरती का एक चक्कर, फिर सीधा चाँद की ओर!
तीन दिन का लंबा सफ़र।
इंजन उल्टा चलाओ... और सॉफ्ट लैंडिंग!
धरती से चाँद तक... मिशन पूरा! आप चाँद पे क्या ले जाना चाहते हो? कमेंट करके बताओ!
LINES
rm -f raw*.wav
