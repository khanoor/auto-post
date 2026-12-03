# -*- coding: utf-8 -*-
"""One-time YouTube login on the Mac -> prints the REFRESH TOKEN for GitHub Secrets.

Run in Terminal:   python3 autopost/youtube_login.py
It asks for the OAuth Client ID + Client Secret (from Google Cloud), opens the browser,
you pick the YouTube channel account and allow access, then it prints the refresh token.
Only Python's standard library is used. Nothing is saved to disk.
"""
import getpass, http.server, json, secrets, ssl, urllib.error, urllib.parse, urllib.request, webbrowser

try:  # python.org Python on macOS has no root certificates by default
    import certifi
    CTX = ssl.create_default_context(cafile=certifi.where())
except ImportError:
    CTX = ssl.create_default_context()

SCOPES = 'https://www.googleapis.com/auth/youtube.upload https://www.googleapis.com/auth/youtube.readonly'

cid = input('Client ID paste karo: ').strip()
csec = getpass.getpass('Client Secret paste karo (screen pe nahi dikhega): ').strip()
state = secrets.token_urlsafe(16)
got = {}


class H(http.server.BaseHTTPRequestHandler):
    def do_GET(self):
        q = urllib.parse.parse_qs(urllib.parse.urlparse(self.path).query)
        if q.get('state', [''])[0] == state:
            got.update({k: v[0] for k, v in q.items()})
        self.send_response(200)
        self.send_header('Content-Type', 'text/html; charset=utf-8')
        self.end_headers()
        msg = 'Ho gaya! Ab Terminal pe wapas jaao.' if 'code' in got else 'Kuch gadbad hui, Terminal dekho.'
        self.wfile.write(f'<h2 style="font-family:sans-serif">{msg}</h2>'.encode())

    def log_message(self, *a):
        pass


srv = http.server.HTTPServer(('127.0.0.1', 0), H)
redirect = f'http://127.0.0.1:{srv.server_port}'
url = 'https://accounts.google.com/o/oauth2/v2/auth?' + urllib.parse.urlencode({
    'client_id': cid, 'redirect_uri': redirect, 'response_type': 'code', 'scope': SCOPES,
    'access_type': 'offline', 'prompt': 'select_account consent', 'state': state})
print('\nBrowser khul raha hai. Agar na khule to ye link copy karke browser mein kholo:\n' + url + '\n')
webbrowser.open(url)
while 'code' not in got and 'error' not in got:
    srv.handle_request()
if 'error' in got:
    raise SystemExit(f'Google ne mana kiya: {got["error"]}')

body = urllib.parse.urlencode({'code': got['code'], 'client_id': cid, 'client_secret': csec,
                               'redirect_uri': redirect, 'grant_type': 'authorization_code'}).encode()
try:
    tok = json.load(urllib.request.urlopen('https://oauth2.googleapis.com/token', body, context=CTX))
except urllib.error.HTTPError as e:
    raise SystemExit(f'Token nahi mila: {e.read().decode()[:300]}')
if 'refresh_token' not in tok:
    raise SystemExit('Refresh token nahi mila. myaccount.google.com/permissions se app hatao aur dobara chalao.')
print('\n=== YT_REFRESH_TOKEN (isko GitHub Secret mein daalo, kisi ko mat dikhana) ===\n')
print(tok['refresh_token'])
print('\n===========================================================================\n')
