import io, os, json
ENGINE = r"C:\Users\33735\Epic Games\UE_4.27\Engine"
roots = [os.path.join(ENGINE, "Source", "Runtime"), os.path.join(ENGINE, "Plugins")]
paths = set(); n = 0
for r0 in roots:
    for dirpath, dirs, files in os.walk(r0):
        if "ThirdParty" in dirpath: continue
        norm = dirpath.replace("/", "\\")
        if "\\Public\\" in norm:
            base = norm.split("\\Public\\", 1)[1]
            for fn in files:
                if fn.endswith(".h"):
                    paths.add((base + "\\" + fn).replace("\\", "/")); n += 1
        elif "\\Classes\\" in norm:
            base = norm.split("\\Classes\\", 1)[1]
            for fn in files:
                if fn.endswith(".h"):
                    paths.add((base + "\\" + fn).replace("\\", "/")); n += 1
io.open(r"C:\Users\33735\Desktop\Daily\RE\out\engine_public_headers.json","w").write(json.dumps(sorted(paths)))
print("public headers: %d" % len(paths))
