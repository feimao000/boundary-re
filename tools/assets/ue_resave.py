# -*- coding: utf-8 -*-
# ue_resave.py -- 在 UE4.27 编辑器里把 assets 逐个 load + save（= 转成编辑器可编辑格式）。
# 运行方式 (在 PBAssets 工程):
#   UE4Editor-Cmd.exe <PB_UE_PROJECT>\PBAssets.uproject -run=PythonScript -Script=tools/assets/ue_resave.py ...
# 参数走环境变量:
#   PBASSETS_WORK  : assets_work 目录 (默认: _paths.assets_work(); 亦可用 PBASSETS_RE_ROOT 兜底)
#   PBASSETS_LIST  : 待处理清单 TSV, 需要列 game_path (默认 <work>/resave_list.tsv)
#   PBASSETS_OUT   : 结果 TSV (默认 <work>/manifests/ue_resave.tsv)
#   PBASSETS_LIMIT : 本次最多处理多少个 (默认 100000)
# 断点续跑: 结果文件里已有的 game_path 会跳过; 进程崩溃时 .try 文件记录正在加载的资产,
# 下次启动会把它记为 crash 并跳过 (崩的资产单独排查, 不阻塞整批)。
import os
import unreal

_here = os.path.dirname(os.path.abspath(__file__))
try:
    import sys
    if _here not in sys.path:
        sys.path.insert(0, _here)
    import _paths
    W = _paths.assets_work(os.environ.get("PBASSETS_WORK", ""))
except Exception:  # UE 内嵌 python 里 import 失败时退回纯环境变量
    W = os.environ.get("PBASSETS_WORK") or os.path.abspath(os.path.join(_here, "..", "..", "..", "RE", "out", "assets_work"))
LIST = os.environ.get("PBASSETS_LIST", W + "/resave_list.tsv")
OUT = os.environ.get("PBASSETS_OUT", W + "/manifests/ue_resave.tsv")
LIMIT = int(os.environ.get("PBASSETS_LIMIT", "100000"))
RETRY_CRASH = os.environ.get("PBASSETS_RETRY_CRASH", "") == "1"  # 1 = 把 crash 行当未处理重试 (内存压力造成的假 crash)
TRY = OUT + ".try"
COLS = ["game_path", "cls", "status", "class_loaded", "secs", "note"]


def _read_out():
    done = {}
    if os.path.exists(OUT):
        for line in open(OUT, encoding="utf-8"):
            parts = line.rstrip("\n").split("\t")
            if len(parts) >= 3 and parts[0] != "game_path":
                done[parts[0]] = parts
    return done


def _append(row):
    new = not os.path.exists(OUT)
    with open(OUT, "a", encoding="utf-8", newline="") as f:
        if new:
            f.write("\t".join(COLS) + "\n")
        f.write("\t".join(str(row.get(c, "")) for c in COLS) + "\n")


def main():
    unreal.log("UE_RESAVE start work=%s list=%s out=%s" % (W, LIST, OUT))
    done = _read_out()
    if RETRY_CRASH:
        done = {k: v for k, v in done.items() if (len(v) > 2 and v[2] != "crash")}
        if os.path.exists(TRY):
            os.remove(TRY)
    # 崩溃恢复: .try 里是上次正在加载的资产 → 记为 crash
    if os.path.exists(TRY):
        tp = open(TRY, encoding="utf-8").read().strip()
        if tp and tp not in done:
            _append({"game_path": tp, "cls": "", "status": "crash", "note": "died while load_asset"})
            done[tp] = ["", "", "crash"]
            unreal.log_warning("UE_RESAVE recovered crash: %s" % tp)
    rows = []
    for line in open(LIST, encoding="utf-8"):
        parts = line.rstrip("\n").split("\t")
        if len(parts) >= 2 and parts[0] != "game_path":
            rows.append(parts)
    todo = [r for r in rows if r[0] not in done]
    unreal.log("UE_RESAVE total=%d already=%d todo=%d limit=%d" % (len(rows), len(done), len(todo), LIMIT))
    n = 0
    stats = {}
    for parts in todo[:LIMIT]:
        path, cls = parts[0], parts[1]
        with open(TRY, "w", encoding="utf-8") as f:
            f.write(path)
            f.flush()
        t0 = os.times()[4]
        status, loaded_cls, note = "saved", "", ""
        try:
            a = unreal.load_asset(path)
            if a is None:
                status = "load_none"
            else:
                loaded_cls = a.get_class().get_name()
                ok = unreal.EditorAssetLibrary.save_loaded_asset(a, only_if_is_dirty=False)
                if not ok:
                    # UserDefinedEnum / UserDefinedStruct: SaveLoadedAsset 拒绝基类; 用 save_asset(path) 可保存 (实测 True)
                    ok = unreal.EditorAssetLibrary.save_asset(path, only_if_is_dirty=False)
                if not ok:
                    status = "save_false"
        except Exception as e:  # noqa: BLE001
            status = "exc"
            note = str(e)[:180].replace("\t", " ").replace("\n", " ")
        dt = os.times()[4] - t0
        _append({"game_path": path, "cls": cls, "status": status, "class_loaded": loaded_cls,
                 "secs": "%.2f" % dt, "note": note})
        stats[status] = stats.get(status, 0) + 1
        n += 1
        if n % 50 == 0:
            unreal.log("UE_RESAVE progress %d/%d %s" % (n, len(todo[:LIMIT]), stats))
    unreal.log("UE_RESAVE done processed=%d stats=%s" % (n, stats))


main()
