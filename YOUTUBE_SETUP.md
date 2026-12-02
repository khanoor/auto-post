# YouTube Shorts auto-upload: setup (ek baar)

Bot har reel ko, Instagram pe post hone ke baad, YouTube Shorts pe bhi daal dega.
- Din 1–3 wali reels (jo Insta pe nahi gayi thi) sabse pehle jayengi, phir baaki purani reels order mein.
- Ek din mein max 6 Shorts, 2 ghante ke gap pe, subah 8 se raat 10:30 ke beech. Purani reels ~2 hafte mein catch-up ho jayengi.
- Kitchen reels YouTube pe nahi jayengi.
- Har video "Made for kids" mark hogi (bachchon ka content hai, YouTube ka kanoon hai).

Jab tak neeche ke 3 secrets GitHub mein nahi daaloge, YouTube wala hissa kuch nahi karega. Instagram pe koi asar nahi.

## Step 1: YouTube channel
youtube.com pe usi Google account se login karo jisse channel chahiye → profile pic → **Create a channel** → naam "Nanhe Kisse".
(Channel pehle se hai to skip.)

## Step 2: Google Cloud project
1. console.cloud.google.com kholo (same Google account).
2. Upar project dropdown → **New Project** → naam `nanhe-kisse-youtube` → **Create**. Phir upar se wahi project select karo.
3. Search bar mein `YouTube Data API v3` likho → kholo → **Enable**.

## Step 3: OAuth consent screen (Google Auth Platform)
1. Left menu → **APIs & Services → OAuth consent screen** (naye UI mein "Google Auth Platform") → **Get started**.
2. App name: `Nanhe Kisse Uploader`, support email: apna email → Next.
3. Audience: **External** → Next → contact email: apna email → Agree → **Create**.
4. **Audience** tab → **Publish app** → Confirm. (Status "In production" hona zaroori hai, warna login 7 din mein expire ho jayega.)

## Step 4: OAuth Client
1. **Clients** tab (ya Credentials → Create credentials → OAuth client ID).
2. Application type: **Desktop app**, naam `mac-login` → **Create**.
3. Client ID aur Client Secret dikhenge. Ye kisi ko mat dikhana, screenshot mat bhejna. Window khuli rakho.

## Step 5: Mac pe login (ek baar)
Terminal mein:
```
cd ~/projects/reel/insta-autopost && python3 autopost/youtube_login.py
```
- Client ID paste karo, Enter.
- Client Secret paste karo (screen pe nahi dikhega), Enter.
- Browser khulega → channel wala account chuno → "Google hasn't verified this app" aaye to **Advanced → Go to Nanhe Kisse Uploader (unsafe)** (ye aapki apni app hai) → dono checkbox tick → **Continue**.
- Terminal mein ek lamba **refresh token** print hoga.

## Step 6: GitHub Secrets
github.com/khanoor/auto-post → **Settings → Secrets and variables → Actions → New repository secret**, teen baar:
| Name | Value |
|---|---|
| `YT_CLIENT_ID` | Step 4 ka Client ID |
| `YT_CLIENT_SECRET` | Step 4 ka Client Secret |
| `YT_REFRESH_TOKEN` | Step 5 ka token |

## Step 7: Test
Actions → **Instagram Auto Post** → **Run workflow** → mode `yt-check` → Run. Green ho aur log mein "OK: YouTube channel: …" aaye to setup pura.
Pehla Short turant chahiye to mode `yt-upload-now` chalao. Warna cron-job.org wala trigger subah 8 baje se khud shuru kar dega.

## Rokna ho to
`autopost/config.json` mein `"youtube": {"enabled": false}` daal do.
