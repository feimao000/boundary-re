# fetch.py - resumable downloader with retries.  usage: fetch.py URL OUT
import sys, os, time, urllib.request
def get(url, out, tries=8):
    pos = os.path.getsize(out) if os.path.exists(out) else 0
    for i in range(tries):
        try:
            req = urllib.request.Request(url, headers={'User-Agent':'Mozilla/5.0'})
            if pos: req.add_header('Range', 'bytes=%d-' % pos)
            with urllib.request.urlopen(req, timeout=60) as r, open(out, 'ab') as f:
                total = int(r.headers.get('Content-Length', 0)) + pos
                last = time.time(); t0 = time.time()
                while True:
                    b = r.read(262144)
                    if not b: break
                    f.write(b); pos += len(b)
                    if time.time() - last > 5:
                        last = time.time()
                        kbs = pos/1024/max(1e-9, time.time()-t0)
                        print('%6.1f/%.1f MB  %.0f KB/s' % (pos/1e6, total/1e6, kbs), flush=True)
            print('DONE', pos, flush=True); return 0
        except Exception as e:
            print('retry %d: %s (at %d MB)' % (i+1, str(e)[:80], pos/1e6), flush=True)
            time.sleep(3)
    return 1
sys.exit(get(sys.argv[1], sys.argv[2]))
