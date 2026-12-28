# "Omega" voice (Kokoro hm_omega: free, offline, Apache 2.0), chosen 2026-12-28 for the Hindi reels:
#   ../../tts-kokoro/venv/bin/python -I tools/voomega.py s50 [speed]
# Same outputs as tools/voflat.py and tools/vophrase.py: out<NN>/vo/v<i>.wav + timeline<NN>.hpp. " | " in a line = a longer pause.
# Every line must be in Devanagari: Latin letters are read with English sounds.
# PH = starts of the parts between punctuation marks (, . ? ! :), found as the longest quiet gaps. It drives the pictures, so re-voicing a finished reel warns when a line has a different number of parts.
import pathlib, re, sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent)); sys.dont_write_bytecode = True
import array
import numpy as np
from kokoro_onnx import Kokoro
import vo11

VOICE, SPEED, INGAP = 'hm_omega', 1.12, 0.42  # speed 1.12 chosen 2026-12-28 (0.95 was the calm version)
K = vo11.SRC / '../../tts-kokoro/model'


def parts(p):  # number of parts per line in an existing timeline
    if not p.exists(): return None
    m = re.search(r'PH\[NL\]\[MAXPH\] = \{(.*)\};', p.read_text())
    return [sum(float(x) < 99 for x in r.split(',')) for r in re.findall(r'\{([^{}]*)\}', m.group(1))] if m else None


def starts(a, n):  # start of the voice and of the n parts that follow the n longest quiet gaps
    gaps, q = [], 0
    for x in range(0, len(a), 480):
        if max(map(abs, a[x:x + 480])) < 500: q += 1
        else:
            if q >= 6 and x > q * 480: gaps.append((q, x / vo11.SR))
            q = 0
    if len(gaps) < n: print(f'NOTE: only {len(gaps)} pauses found for {n} punctuation marks')
    return [0.0] + sorted(t for _, t in sorted(gaps, reverse=True)[:n])


def main():
    if len(sys.argv) not in (2, 3): sys.exit('usage: voomega.py sNN [speed]')
    rid = sys.argv[1]; speed = float(sys.argv[2]) if len(sys.argv) > 2 else SPEED; SR = vo11.SR; num = rid.lstrip('s'); lines = vo11.script(rid)
    bad = [i for i, l in enumerate(lines) if re.search('[A-Za-z]', ' '.join(l))]
    if bad: sys.exit(f'Write these lines of voice/{rid}.md in Devanagari first: {bad}')
    old = parts(vo11.SRC / f'timeline{num}.hpp'); k = Kokoro(str(K / 'kokoro-v1.0.onnx'), str(K / 'voices-v1.0.bin'))
    tmp = vo11.SRC / f'out{num}' / 'vo'; tmp.mkdir(parents=True, exist_ok=True)
    full, V, D, PH, PS = vo11.quiet(vo11.LEAD), [], [], [], []
    for l in lines:
        V.append(len(full) / SR); PH.append([]); PS.append([])
        for j, p in enumerate(l):
            a, sr = k.create(p.replace('।', '.'), voice=VOICE, speed=speed, lang='hi')  # the engine drops the danda, and the pause with it
            with vo11.wave.open(str(tmp / 'part.wav'), 'wb') as w: w.setparams((1, 2, sr, 0, 'NONE', '')); w.writeframes((np.clip(a, -1, 1) * 32767).astype('<i2').tobytes())
            vo11.ff(tmp / 'part.wav', tmp / 'part48.wav'); s = vo11.read(tmp / 'part48.wav')
            on = [n for n in range(0, len(s), 240) if max(map(abs, s[n:n + 240])) > 250]
            if not on: sys.exit(f'silent: {p}')
            s = s[max(0, on[0] - 1200):on[-1] + 3600]
            if j: full += vo11.quiet(INGAP)
            t = len(full) / SR; PS[-1].append(t); PH[-1] += [t + o for o in starts(s, len(re.findall(r'[,.?!:।]+(?=\s)', p)))]; full += s
        D.append(len(full) / SR - V[-1]); full += vo11.quiet(vo11.GAP)
    for n in ('part.wav', 'part48.wav'): (tmp / n).unlink()
    vo11.save(rid, 'voomega', lines, full, V, D, PH, PS)
    new = [len(p) for p in PH]
    if old and old != new: print(f'NOTE: parts per line changed {old} -> {new}; check every PH[..] in reel{num}.hpp before rendering')


main()
