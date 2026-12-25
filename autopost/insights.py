# -*- coding: utf-8 -*-
"""Insights table: Instagram + YouTube numbers for the posted reels of one series, side by side.

  python autopost/insights.py                    -> studio reels (default prefix "studio/")
  python autopost/insights.py --prefix funny/    -> any other series

Writes autopost/insights.md (committed by the workflow) and the run's summary page.
Reads only; posts nothing. Secrets: IG_ACCESS_TOKEN, IG_USER_ID (+ YT_* for YouTube columns).
"""
import argparse, datetime as dt, json, os

from post import GRAPH, HERE, TZ, load_log

# Instagram Reels metrics. If the API refuses one (names change between Graph versions), the rest still load.
IG_METRICS = ['views', 'reach', 'likes', 'comments', 'shares', 'saved', 'ig_reels_avg_watch_time']

# what each studio reel looks like, so the table says which style won
STYLES = {
    'studio/s01_18dec_makdi_chef': '3D animated',
    'studio/s02_19dec_chuzza_vs_keeda': 'Claymation',
    'studio/s03_20dec_kaagaz_ki_naav': 'Paper craft',
    'studio/s04_21dec_jugnu_ki_roshni': 'Glowing night',
    'studio/s05_22dec_mendhak_ki_chhatri': 'Woodblock print',
    'studio/s06_23dec_billi_aur_oon_ka_gola': 'Pixel art',
    'studio/s07_24dec_chhota_rocket': 'Crayon drawing',
    'studio/s08_25dec_barfila_dost': 'Watercolour',
    'studio/s09_26dec_chhotu_penguin': '3D animated',
    'studio/s10_27dec_motu_haathi': 'Claymation',
    'studio/s11_28dec_laali_surajmukhi': 'Paper craft',
    'studio/s12_29dec_chhota_taara': 'Glowing night',
    'studio/s13_30dec_kachhue_ki_sawaari': 'Woodblock print',
    'studio/s14_31dec_bholu_naya_saal': 'Pixel art',
    'studio/s15_01jan_kukdoo_ki_nayi_subah': 'Crayon drawing',
    'studio/s16_02jan_khargosh_ki_patang': 'Watercolour',
    'studio/s17_03jan_ped_ki_kahani': '3D animated',
    'studio/s18_04jan_chand_ka_safar': 'Flat explainer',
    'studio/s19_05jan_aasmaan_neela_kyun': 'Flat explainer',
    'studio/s20_06jan_baarish_kaise_hoti': 'Flat explainer',
    'studio/s21_07jan_indradhanush_kaise_banta': 'Flat explainer',
    'studio/s22_08jan_bijli_pehle_awaaz_baad': 'Flat explainer',
    'studio/s23_09jan_chaand_shakal_badalta': 'Flat explainer',
    'studio/s24_10jan_ped_khaana_kaise_banaate': 'Flat explainer',
    'studio/s25_11jan_dil_kitni_baar_dhadakta': 'Flat explainer',
    'studio/s26_12jan_machhar_zyaada_kyun_kaatte': 'Flat explainer',
    'studio/s27_13jan_hawaai_jahaaz_kaise_udta': 'Flat explainer',
    'studio/s28_14jan_patang_kaise_udti': 'Flat explainer',
    'studio/s29_15jan_internet_samundar_ke_neeche': 'Flat explainer',
    'studio/s30_16jan_jwaalamukhi_kaise_phat-ta': 'Flat explainer',
    'studio/s31_17jan_haathi_paani_kaise_peeta': 'Flat explainer',
    'studio/s32_18jan_oont_registaan_mein_kaise': 'Flat explainer',
    'studio/s33_19jan_everest_par_zinda_kaise': 'Flat explainer',
    'studio/s34_20jan_paani_se_bijli_kaise': 'Flat explainer',
    'studio/s35_21jan_titli_kaise_banti': 'Flat explainer',
    'studio/s36_22jan_machhli_saans_kaise_leti': 'Flat explainer',
    'studio/s37_23jan_samundar_khaara_kyun': 'Flat explainer',
    'studio/s38_24jan_phone_par_awaaz_kaise': 'Flat explainer',
    'studio/s39_25jan_bhookamp_kyun_aata': 'Flat explainer',
    'studio/s40_26jan_gantantra_diwas_kyun': 'Flat explainer',
    'studio/s41_27jan_hum_chheenkte_kyun': 'Flat explainer',
    'studio/s42_28jan_taare_timtimaate_kyun': 'Flat explainer',
    'studio/s43_29jan_barf_tairti_kyun': 'Flat explainer',
    'studio/s44_30jan_cheentiyaan_line_mein_kyun': 'Flat explainer',
    'studio/s45_31jan_jugnu_kaise_chamakta': 'Flat explainer',
    'studio/s46_01feb_popcorn_phootta_kyun': 'Flat explainer',
    'studio/s47_02feb_shehad_kaise_banta': 'Flat explainer',
    'studio/s48_03feb_saanp_jeebh_kyun': 'Flat explainer',
    'studio/s49_04feb_din_raat_kaise': 'Flat explainer',
}


def _get(url, params):
    import requests
    r = requests.get(url, params=params, timeout=60)
    try:
        data = r.json()
    except ValueError:
        data = {'error': {'message': r.text[:200]}}
    return r.status_code, data


def _value(item):
    if 'total_value' in item:
        return item['total_value'].get('value')
    vals = item.get('values') or [{}]
    return vals[0].get('value')


def ig_insights(media_id, tok):
    """All metrics in one call; if that fails, one call per metric and skip the ones Instagram refuses."""
    url = f'{GRAPH}/{media_id}/insights'
    code, data = _get(url, {'metric': ','.join(IG_METRICS), 'access_token': tok})
    out = {}
    if code < 400 and 'data' in data:
        for item in data['data']:
            out[item['name']] = _value(item)
        return out, None
    first_err = data.get('error', {}).get('message', f'HTTP {code}')
    for m in IG_METRICS:
        code, d = _get(url, {'metric': m, 'access_token': tok})
        if code < 400 and d.get('data'):
            out[m] = _value(d['data'][0])
    return out, (None if out else first_err)


def yt_stats(video_ids):
    """viewCount / likeCount / commentCount per video id (empty if YouTube secrets are missing)."""
    if not video_ids or not all(os.environ.get(k) for k in ('YT_CLIENT_ID', 'YT_CLIENT_SECRET', 'YT_REFRESH_TOKEN')):
        return {}
    from yt import access_token, call
    tok = access_token()
    out = {}
    ids = list(video_ids)
    for i in range(0, len(ids), 50):
        res = call('GET', 'https://www.googleapis.com/youtube/v3/videos', tok,
                   params={'part': 'statistics', 'id': ','.join(ids[i:i + 50])}).json()
        for v in res.get('items', []):
            out[v['id']] = v.get('statistics', {})
    return out


def fmt(v):
    if v is None or v == '':
        return '-'
    try:
        n = float(v)
    except (TypeError, ValueError):
        return str(v)
    if n >= 10000:
        return f'{n / 1000:.1f}k'
    return f'{int(n):,}' if n == int(n) else f'{n:.1f}'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--prefix', default='studio/', help='which reels: folder prefix, e.g. studio/ or funny/')
    a = ap.parse_args()

    tok, uid = os.environ.get('IG_ACCESS_TOKEN'), os.environ.get('IG_USER_ID')
    if not tok or not uid:
        raise SystemExit('IG_ACCESS_TOKEN / IG_USER_ID secrets missing.')
    posts = [p for p in load_log()['posted'] if p['reel'].startswith(a.prefix) and p.get('media_id')]
    yt_log = json.loads((HERE / 'yt_posted.json').read_text(encoding='utf-8')) if (HERE / 'yt_posted.json').exists() else {'uploaded': []}
    yt_ids = {u['reel']: u['video_id'] for u in yt_log['uploaded'] if u['reel'].startswith(a.prefix) and u.get('video_id')}
    yt = yt_stats(set(yt_ids.values()))

    rows, notes = [], []
    for p in posts:
        ig, err = ig_insights(p['media_id'], tok)
        if err:
            notes.append(f"{p['reel']}: Instagram insights not available ({err[:120]})")
        ys = yt.get(yt_ids.get(p['reel'], ''), {})
        reach, shares, saved = ig.get('reach') or 0, ig.get('shares') or 0, ig.get('saved') or 0
        rows.append({
            'reel': p['reel'].split('/')[-1], 'style': STYLES.get(p['reel'], ''), 'posted': p.get('posted_at', p.get('slot', ''))[:10],
            'views': ig.get('views'), 'reach': ig.get('reach'), 'likes': ig.get('likes'), 'comments': ig.get('comments'),
            'shares': ig.get('shares'), 'saved': ig.get('saved'),
            'watch': (ig['ig_reels_avg_watch_time'] / 1000) if ig.get('ig_reels_avg_watch_time') is not None else None,
            'sharesave': (100 * (shares + saved) / reach) if reach else None,
            'yt_views': ys.get('viewCount'), 'yt_likes': ys.get('likeCount'),
            'link': p.get('permalink', ''),
        })
    rows.sort(key=lambda r: float(r['views'] or 0), reverse=True)

    now = dt.datetime.now(TZ).strftime('%Y-%m-%d %H:%M IST')
    lines = [f'# Reel insights: {a.prefix.rstrip("/")} series', '',
             f'Updated {now}. Sorted by Instagram views. "Share+save %" = (shares + saves) / reach, '
             'the best sign that people loved a reel.', '',
             '| # | Reel | Style | Posted | IG views | Reach | Likes | Comments | Shares | Saves | Share+save % | Avg watch (s) | YT views | YT likes |',
             '|---|---|---|---|---|---|---|---|---|---|---|---|---|---|']
    for i, r in enumerate(rows, 1):
        name = f"[{r['reel']}]({r['link']})" if r['link'] else r['reel']
        lines.append(f"| {i} | {name} | {r['style'] or '-'} | {r['posted']} | {fmt(r['views'])} | {fmt(r['reach'])} | {fmt(r['likes'])} | "
                     f"{fmt(r['comments'])} | {fmt(r['shares'])} | {fmt(r['saved'])} | {fmt(r['sharesave'])} | {fmt(r['watch'])} | "
                     f"{fmt(r['yt_views'])} | {fmt(r['yt_likes'])} |")
    if not rows:
        lines.append('| - | Abhi is series ki koi reel post nahi hui. | | | | | | | | | | | | |')
    if notes:
        lines += ['', '**Notes**', ''] + [f'- {n}' for n in notes]
    if not yt and yt_ids:
        lines += ['', 'YouTube columns are empty: YouTube secrets missing or not readable.']
    text = '\n'.join(lines) + '\n'
    print(text)
    (HERE / 'insights.md').write_text(text, encoding='utf-8')
    summary = os.environ.get('GITHUB_STEP_SUMMARY')
    if summary:
        with open(summary, 'a', encoding='utf-8') as f:
            f.write(text)


if __name__ == '__main__':
    main()
