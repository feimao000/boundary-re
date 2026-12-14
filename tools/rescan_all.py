import sys, os, json, glob, subprocess, io
paks = sorted(glob.glob(r"work\game\ProjectBoundary\Content\Paks\pakchunk*.pak"))
out = {}
def safe(s): return str(s).encode("ascii","replace").decode()
for pak in paks:
    name = os.path.basename(pak)
    tmp = os.path.join(os.environ["TEMP"], "scan_" + name + ".json")
    try:
        r = subprocess.run([sys.executable, "tools/scanpak3.py", pak, tmp],
                           capture_output=True, text=True, encoding="utf-8", errors="ignore")
        n = 0
        if os.path.exists(tmp):
            d = json.load(io.open(tmp, encoding="utf-8"))
            n = len(d); out.update(d)
        print("%-40s assets=%d" % (name, n), flush=True)
    except Exception as e:
        print(name, "ERR", safe(e), flush=True)
json.dump(out, io.open("out/kismet_corpus_v2.json","w",encoding="utf-8"), ensure_ascii=False, indent=0)
print("TOTAL assets=%d funcs=%d" % (len(out), sum(len(p["funcs"]) for p in out.values())), flush=True)
