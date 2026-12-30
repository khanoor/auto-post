# Re-voice a finished reel with Omega and keep every picture cue on the same word:
#   ../../tts-kokoro/venv/bin/python -I tools/revoice.py s45 <folder with the old v<i>.wav> <old timeline.hpp>
# The old and the new voice say the same lines, so each line is matched sound by sound (dynamic time warping on speech
# features); every old time in the timeline is moved to the matching moment, and to the nearest real start after a pause.
# Writes out<NN>/vo + timeline<NN>.hpp in the old timeline's own layout (also timeline15.hpp of s18, which has named word times).
import pathlib, re, sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent)); sys.dont_write_bytecode = True
import math
import numpy as np
import vo11, voomega

HOP = 0.02


def feats(a):  # log-mel cepstra + slopes, normalised per line
    x = np.asarray(a, dtype=np.float32) / 32768; x = x[:len(x) // 3 * 3].reshape(-1, 3).mean(1); sr, h, n = 16000, int(16000 * HOP), 512
    x = np.pad(x, (n // 2, n)); T = (len(x) - n) // h; X = np.abs(np.fft.rfft(np.stack([x[i * h:i * h + n] for i in range(T)]) * np.hanning(n))) ** 2
    mel = lambda f: 2595 * np.log10(1 + f / 700); e = 700 * (10 ** (np.linspace(mel(80), mel(7600), 34) / 2595) - 1) / sr * n; b = np.arange(n // 2 + 1)
    F = np.stack([np.clip(np.minimum((b - e[i]) / (e[i + 1] - e[i]), (e[i + 2] - b) / (e[i + 2] - e[i + 1])), 0, None) for i in range(32)])
    L = np.log(X @ F.T + 1e-4); C = L @ np.cos(np.pi / 32 * np.outer(np.arange(32) + 0.5, np.arange(13))); C = np.hstack([C, np.gradient(C, axis=0)])
    return (C - C.mean(0)) / (C.std(0) + 1e-6)


def warp(a, b):  # old audio, new audio -> function old seconds -> new seconds, and the mean match cost
    A, B = feats(a), feats(b); n, m = len(A), len(B); c = np.sqrt(np.maximum(0, (A ** 2).sum(1)[:, None] + (B ** 2).sum(1)[None] - 2 * A @ B.T))
    c += 2.0 * np.abs(np.arange(n)[:, None] / n - np.arange(m)[None] / m); D = np.full((n + 1, m + 1), np.inf); D[0, 0] = 0
    for i in range(1, n + 1):
        d, p, q = D[i], D[i - 1], c[i - 1]
        for j in range(1, m + 1): d[j] = q[j - 1] + min(p[j - 1], p[j] + 0.6, d[j - 1] + 0.6)
    i, j, P = n, m, []
    while i and j:
        P.append((i - 1, j - 1)); k = int(np.argmin((D[i - 1, j - 1], D[i - 1, j] + 0.6, D[i, j - 1] + 0.6))); i -= k != 2; j -= k != 1
    P = np.array(P[::-1]); xs = np.arange(n); ys = np.array([P[P[:, 0] == x, 1].mean() for x in xs])
    return lambda t: float(np.interp(t / HOP, xs, ys)) * HOP


def nums(s): return [float(x) for x in re.findall(r'-?\d+(?:\.\d+)?', s)]


def main():
    rid, oldvo, oldtl = sys.argv[1], pathlib.Path(sys.argv[2]), pathlib.Path(sys.argv[3]); num = {'s18': '15'}.get(rid, rid.lstrip('s')); SR = vo11.SR; txt = oldtl.read_text()
    lines, full, V, D, PH, PS = voomega.synth(rid); vo11.save(rid if num != '15' else 's15', 'voomega', lines, full, V, D, PH, PS)
    ov = nums(re.search(r' V\[\w+\] = \{(.*?)\}', txt).group(1)); vo = vo11.SRC / f'out{num}' / 'vo'; n = len(ov); assert n == len(V), 'number of lines differs'
    old = [vo11.read(oldvo / f'v{i}.wav') for i in range(n)]; od = [len(a) / SR for a in old]; W = [warp(old[i], full[int(V[i] * SR):int((V[i] + D[i]) * SR)]) for i in range(n)]
    ons = [[V[i] + o for o in vo11.onsets(full[int(V[i] * SR):int((V[i] + D[i]) * SR)])] + PH[i] for i in range(n)]; far, used = [], {}

    def move(t, i=None):
        if i is None: i = max([k for k in range(n) if ov[k] - 0.26 <= t], default=0)
        r = t - ov[i]
        if r <= 0.05: return V[i] + min(r, 0) if i or r > -0.05 else t
        if r > od[i]: return V[i] + D[i] + r - od[i]
        x = V[i] + W[i](r); s = min([o for o in ons[i] if o > V[i] + 0.15 and used.get((i, o), t) == t] or [99], key=lambda o: abs(o - x))
        if abs(s - x) <= 0.3: used[i, s] = t; return s  # one cue per pause
        far.append((i, round(r, 2), round(x - V[i], 2))); return x

    end = math.ceil((V[-1] + D[-1] + vo11.TAIL) * 24) / 24; f = lambda a: ', '.join(f'{x:.2f}' for x in a)

    def row(i, r):  # keep the cues in order and at least most of a short old gap apart
        o = nums(r); y = [x if x >= 99 else move(x, i) for x in o]
        for j in range(1, len(y)):
            if y[j] < 99: y[j] = max(y[j], y[j - 1] + min(0.3, 0.8 * (o[j] - o[j - 1])))
        return '{' + f(y) + '}'

    rows = lambda m: m.group(1) + ', '.join(row(i, r) for i, r in enumerate(re.findall(r'\{([^{}]*)\}', m.group(2)))) + '};'
    if num == '15':  # named word times
        out = []
        for l in txt.split('\n'):
            if ' V[8]' in l: l = f'constexpr double V[8] = {{{f(V)}}};'
            elif ' SC[8]' in l: l = f'constexpr double SC[8] = {{{f([0.0] + [v - 0.25 for v in V[1:]])}}};'
            elif l.startswith('constexpr'): c, _, k = l.partition(';'); c = re.sub(r'\b\d+\.\d+\b', lambda m: f'{move(float(m.group(0))):.2f}', c); l = re.sub(r'\bEND = [\d.]+', f'END = {end:.4f}', c) + _ + k
            out.append(l)
        new = '\n'.join(out).replace('tools/vo15.sh: Aman, pitched 0.92', 'tools/revoice.py: Omega')
    else:
        new = re.sub(r'// generated by .*', f'// generated by tools/revoice.py {rid} (Omega voice, cues moved from the earlier voice) - do not edit', txt, count=1)
        for k, v in (('V', f(V)), ('D', f(D)), ('SC', f([0.0] + [v - 0.25 for v in V[1:]]))): new = re.sub(rf'( {k}\[NL\] = \{{).*?\}}', lambda m: m.group(1) + v + '}', new, count=1)
        new = re.sub(r'(PH\[NL\]\[MAXPH\] = \{)(.*)\};', rows, new); new = re.sub(r'(PS\[NL\]\[\d+\] = \{)(.*)\};', rows, new)
        new = re.sub(r'END = [\d.]+', f'END = {end:.4f}', new); new = re.sub(r'FRAMES = \d+', f'FRAMES = {round(end * 24)}', new)
        for m in re.finditer(r'PH\[NL\]\[MAXPH\] = \{(.*)\};', new):
            for i, r in enumerate(re.findall(r'\{([^{}]*)\}', m.group(1))):
                q = [x for x in nums(r) if x < 99]
                if any(b - a < 0.15 for a, b in zip(q, q[1:])): print(f'CHECK {rid}: cues of line {i} too close: {q}')
    (vo11.SRC / f'timeline{num}.hpp').write_text(new); print(f'{rid}: {end:.1f} s, cues not at a pause (line, old, new): {far}')


main()
