# -*- coding: utf-8 -*-
"""YouTube Shorts auto-uploader (official YouTube Data API v3).

Mirrors reels to YouTube Shorts: every reel that Instagram has already posted (posted.json),
plus the Day 1-3 reels that were skipped on Instagram, in that order.
Paced by YouTube slots (default: same times as Instagram, 3 a day), one Short per slot, oldest first.

Modes:
  decide [--force]   -> is an upload due now? writes `yt_folder` to $GITHUB_OUTPUT
  upload --folder X [--slot S] -> uploads one reel as a Short and records it in yt_posted.json
  check              -> verifies the login and prints the channel name (uploads nothing)

Secrets (GitHub Actions env): YT_CLIENT_ID, YT_CLIENT_SECRET, YT_REFRESH_TOKEN
(get the refresh token once on the Mac with: python3 autopost/youtube_login.py)
"""
import argparse, datetime as dt, json, os, re

from post import CFG, HERE, ROOT, TZ, caption_for, load_log, queue, slots_on, write_output

# exclude 'day' = Golu series (band 17 Dec 2026), 'kitchen/' = kitchen series
YT = {'enabled': True,
      # same posting times as Instagram (Golu slots + 5 PM funny slot) -> 3 Shorts a day
      'slots': {'weekday': ['13:00', '17:00', '19:30'], 'weekend': ['10:00', '17:00', '19:00']},
      'window_minutes': 150, 'start_date': '2026-12-03',
      'exclude_prefixes': ['kitchen/', 'day'], 'made_for_kids': True, 'category_id': '1'}
YT.update(CFG.get('youtube', {}))
YT_LOG = HERE / 'yt_posted.json'
SECRETS = ('YT_CLIENT_ID', 'YT_CLIENT_SECRET', 'YT_REFRESH_TOKEN')


def load_yt():
    return json.loads(YT_LOG.read_text(encoding='utf-8')) if YT_LOG.exists() else {'uploaded': []}


def save_yt(log):
    YT_LOG.write_text(json.dumps(log, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')


def candidates(ig_log, yt_log):
    """Reels to mirror, oldest first: Day 1-3 (never on Instagram) then Instagram's posting order."""
    done = {u['reel'] for u in yt_log['uploaded']}
    order = list(CFG.get('skip', [])) + [p['reel'] for p in ig_log['posted']]
    out, seen = [], set()
    for r in order:
        if r in seen or r in done or any(r.startswith(x) for x in YT['exclude_prefixes']):
            continue
        seen.add(r)
        out.append(r)
    return out


def due_yt_slot(now, yt_log):
    """The YouTube slot due right now that has no upload yet, else None."""
    used = {u.get('slot') for u in yt_log['uploaded']}
    start = dt.date.fromisoformat(YT['start_date'])
    for day in (now.date() - dt.timedelta(days=1), now.date()):
        if day < start:
            continue
        for s in slots_on(day, YT['slots']):
            key = s.strftime('%Y-%m-%dT%H:%M')
            if s <= now < s + dt.timedelta(minutes=YT['window_minutes']) and key not in used:
                return key
    return None


def same_time_due(now, yt_log):
    """Series marked "youtube_same_time": true go to YouTube at their own Instagram slot times
    (e.g. studio reels at 19:17), ahead of the mirror backlog. Returns (reel, slot) or (None, None)."""
    done = {u['reel'] for u in yt_log['uploaded']}
    used = {u.get('slot') for u in yt_log['uploaded']}
    for name, ser in CFG.get('series', {}).items():
        if not ser.get('youtube_same_time') or ser.get('paused'):
            continue
        start = dt.date.fromisoformat(ser['start_date'])
        for day in (now.date() - dt.timedelta(days=1), now.date()):
            if day < start:
                continue
            for s in slots_on(day, ser['slots']):
                key = s.strftime('%Y-%m-%dT%H:%M')
                if s <= now < s + dt.timedelta(minutes=YT['window_minutes']) and key not in used:
                    reel = next((r for r in queue(ser['queue']) if r not in done), None)
                    if reel:
                        return reel, key
    return None, None


def decide(now, force=False):
    if not all(os.environ.get(k) for k in SECRETS) and not os.environ.get('YT_DRY_RUN'):
        print('YouTube secrets abhi set nahi hain, YouTube upload skip.')
        return write_output(yt_folder='', yt_slot='')
    if not YT['enabled'] and not force:
        print('YouTube upload config mein band hai ("enabled": false).')
        return write_output(yt_folder='', yt_slot='')
    yt_log = load_yt()
    if not force:
        reel, slot = same_time_due(now, yt_log)
        if reel:
            print(f'YouTube: same-time series slot {slot}, ab upload: {reel}')
            return write_output(yt_folder=reel, yt_slot=slot)
    todo = candidates(load_log(), yt_log)
    if not todo:
        print('YouTube: sab reels upload ho chuki hain, kuch baaki nahi.')
        return write_output(yt_folder='', yt_slot='')
    slot = 'manual-' + now.strftime('%Y-%m-%dT%H:%M')
    if not force:
        slot = due_yt_slot(now, yt_log)
        if not slot:
            print(f'{now:%Y-%m-%d %H:%M} IST: abhi koi YouTube slot due nahi hai.')
            return write_output(yt_folder='', yt_slot='')
    print(f'YouTube: {len(todo)} reels baaki, ab upload: {todo[0]}')
    write_output(yt_folder=todo[0], yt_slot=slot)


# ---------------- YouTube API ----------------
def access_token():
    import requests
    miss = [k for k in SECRETS if not os.environ.get(k)]
    if miss:
        raise SystemExit(f'Secrets missing: {", ".join(miss)}. YouTube setup guide dekho.')
    r = requests.post('https://oauth2.googleapis.com/token', timeout=60, data={
        'client_id': os.environ['YT_CLIENT_ID'], 'client_secret': os.environ['YT_CLIENT_SECRET'],
        'refresh_token': os.environ['YT_REFRESH_TOKEN'], 'grant_type': 'refresh_token'})
    if r.status_code != 200:
        raise SystemExit(f'YouTube login fail ({r.status_code}): {r.text[:300]}\n'
                         'Refresh token expire/galat ho sakta hai: youtube_login.py dobara chalao.')
    return r.json()['access_token']


def call(method, url, tok, **kw):
    import requests
    r = requests.request(method, url, headers={'Authorization': f'Bearer {tok}', **kw.pop('headers', {})}, timeout=600, **kw)
    if r.status_code >= 400:
        raise SystemExit(f'YouTube API error ({r.status_code}) on {url.split("?")[0]}: {r.text[:800]}')
    return r


def check():
    tok = access_token()
    d = call('GET', 'https://www.googleapis.com/youtube/v3/channels?part=snippet,statistics&mine=true', tok).json()
    if not d.get('items'):
        raise SystemExit('Login sahi hai par is Google account pe koi YouTube channel nahi mila.')
    ch = d['items'][0]
    print(f"OK: YouTube channel: {ch['snippet']['title']} ({ch['statistics'].get('videoCount', '?')} videos)")
    todo = candidates(load_log(), load_yt())
    print(f'YouTube pe baaki reels: {len(todo)}; agli: {todo[0] if todo else "-"}')


def fit_tags(tags, limit=480):
    # YouTube allows 500 characters of tags; a tag with a space counts 2 more (quotes), each comma 1. Over the limit the upload fails.
    out, used = [], 0
    for t in dict.fromkeys(t.strip() for t in tags):
        n = len(t) + (2 if ' ' in t else 0) + 1
        if t and used + n <= limit:
            out.append(t)
            used += n
    return out


def metadata(folder):
    cap = caption_for(folder)
    # "Keywords: a, b, c" stays in the Instagram caption; YouTube bans keyword lists in descriptions, so there they become tags
    m = re.search(r'^Keywords:(.*)$', cap, re.M)
    words = m.group(1).split(',') if m else []
    cap = re.sub(r'\n*^Keywords:.*$', '', cap, flags=re.M).strip()
    lines = [l.strip() for l in cap.splitlines() if l.strip()]
    tags = re.findall(r'#(\w+)', cap)
    first = next((l for l in lines if not l.startswith('#')), folder.split('/')[-1].replace('_', ' '))
    first = first.replace('<', '').replace('>', '')
    title = first if len(first) <= 88 else first[:85].rstrip() + '...'
    desc = cap.replace('<', '').replace('>', '') + '\n\n#Shorts'
    return {
        'snippet': {'title': f'{title} #Shorts', 'description': desc[:4900], 'tags': fit_tags(words + tags) if words else tags[:15],
                    'categoryId': YT['category_id'], 'defaultLanguage': 'hi', 'defaultAudioLanguage': 'hi'},
        'status': {'privacyStatus': 'public', 'selfDeclaredMadeForKids': YT['made_for_kids'], 'embeddable': True},
    }


def upload(folder, slot=''):
    video = ROOT / 'reels' / folder / 'reel.mp4'
    size = video.stat().st_size
    meta = metadata(folder)
    print(f'Uploading {folder} ({size / 1e6:.1f} MB) -> "{meta["snippet"]["title"]}"')
    tok = access_token()
    init = call('POST', 'https://www.googleapis.com/upload/youtube/v3/videos?uploadType=resumable&part=snippet,status', tok,
                headers={'Content-Type': 'application/json; charset=UTF-8', 'X-Upload-Content-Type': 'video/mp4',
                         'X-Upload-Content-Length': str(size)},
                data=json.dumps(meta, ensure_ascii=False).encode('utf-8'))
    with open(video, 'rb') as f:
        res = call('PUT', init.headers['Location'], tok, headers={'Content-Type': 'video/mp4'}, data=f).json()
    vid = res['id']
    st = res.get('status', {})
    print(f"Uploaded: https://youtube.com/shorts/{vid}  (privacy: {st.get('privacyStatus')}, upload: {st.get('uploadStatus')})")
    log = load_yt()
    log['uploaded'].append({'reel': folder, 'slot': slot, 'video_id': vid, 'url': f'https://youtube.com/shorts/{vid}',
                            'privacy': st.get('privacyStatus'), 'uploaded_at': dt.datetime.now(TZ).strftime('%Y-%m-%dT%H:%M')})
    save_yt(log)
    if st.get('privacyStatus') != 'public':
        print('WARNING: video public nahi hai! YouTube Studio mein check karo.')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('mode', choices=['decide', 'upload', 'check'])
    ap.add_argument('--folder')
    ap.add_argument('--slot', default='')
    ap.add_argument('--force', action='store_true', help='decide: ignore pacing, pick next reel now')
    ap.add_argument('--now', help='testing only: pretend current IST time, e.g. 2026-12-02T13:10')
    a = ap.parse_args()
    if a.mode == 'check':
        return check()
    if a.mode == 'upload':
        return upload(a.folder, a.slot)
    now = dt.datetime.fromisoformat(a.now).replace(tzinfo=TZ) if a.now else dt.datetime.now(TZ)
    decide(now, a.force)


if __name__ == '__main__':
    main()
