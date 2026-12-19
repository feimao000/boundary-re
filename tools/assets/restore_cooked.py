#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""restore_cooked.py -- 把被 resave 成编辑器格式、但重载会崩的资产恢复为 pak 里的 cooked 原件.

背景 (实测): resave 后的 StaticMesh 再次 load 会在 UStaticMesh::PostLoad (StaticMesh.cpp:5242, GetRenderData()==nullptr)
处 EXCEPTION_ACCESS_VIOLATION; 而 resave 前 (cooked) 的 StaticMesh 在编辑器里能正常 load 且带 static_materials。
=> StaticMesh 不能走 resave; 从官方 pak 用 repak get 原样取回 <rel>.uasset/.uexp, 并把 ue_resave.tsv 的状态改为
   cooked_restored (note 记原因)。
依赖: paks_index.tsv (pak, path; repak list 全部 11 个 pak, chunk 升序 → 后出现的覆盖先出现的; 不存在则自动生成)
用法: python tools/assets/restore_cooked.py [--classes StaticMesh] [--status saved] [--jobs 8] [--dry-run]
"""
import argparse
import csv
import os
import subprocess
from concurrent.futures import ThreadPoolExecutor

import _paths

WORK = _paths.assets_work()
RP = _paths.repak_exe()
KEY = os.environ.get("BOUNDARY_AES_KEY", "3E7BD41F8400267816B5949C2C19B300200F4CC256C39D6252C06F53D5231F6E")
CHUNKS = ["pakchunk0", "pakchunk1", "pakchunk2", "pakchunk3", "pakchunk4", "pakchunk5", "pakchunk6",
          "pakchunk1001", "pakchunk1002", "pakchunk1003", "pakchunk1004"]
EXTS = (".uasset", ".uexp", ".ubulk", ".uptnl")


def build_index(out_tsv):
    if os.path.exists(out_tsv):
        return
    pkdir = _paths.paks_dir()
    rows = []
    for c in CHUNKS:
        pk = os.path.join(pkdir, c + "-WindowsClient.pak")
        if not os.path.exists(pk):
            continue
        p = subprocess.run([RP, "-a", KEY, "list", pk], capture_output=True)
        for ln in p.stdout.decode("utf-8", "replace").splitlines():
            if ln.strip():
                rows.append((c, ln.strip()))
    with open(out_tsv, "w", encoding="utf-8") as f:
        f.write("pak\tpath\n")
        for c, l in rows:
            f.write("%s\t%s\n" % (c, l))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--classes", default="StaticMesh")
    ap.add_argument("--status", default="saved")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()
    idx_tsv = os.path.join(WORK, "paks_index.tsv")
    build_index(idx_tsv)
    owner = {}
    for r in csv.DictReader(open(idx_tsv, encoding="utf-8"), delimiter="\t"):
        owner[r["path"]] = r["pak"]
    pkdir = _paths.paks_dir()
    content = os.path.join(WORK, "repak_content", "ProjectBoundary", "Content")
    man = os.path.join(WORK, "manifests", "ue_resave.tsv")
    rows = list(csv.DictReader(open(man, encoding="utf-8"), delimiter="\t"))
    colnames = list(rows[0].keys()) if rows else ["game_path", "cls", "status", "class_loaded", "secs", "note"]
    targets = [r for r in rows if r.get("cls") in set(args.classes.split(",")) and r.get("status") == args.status]
    print("restore targets: %d (%s, status=%s)" % (len(targets), args.classes, args.status))

    tasks = []  # (ti, ext, pkpath, pak)
    for ti, r in enumerate(targets):
        rel = r["game_path"][len("/Game/"):]
        for e in EXTS:
            pkpath = "ProjectBoundary/Content/" + rel + e
            pak = owner.get(pkpath)
            if pak:
                tasks.append((ti, e, pkpath, pak, rel + e))

    def do(t):
        ti, e, pkpath, pak, ent = t
        if args.dry_run:
            return (ti, e, ent, True, 0, "")
        p = subprocess.run([RP, "-a", KEY, "get", os.path.join(pkdir, pak + "-WindowsClient.pak"), pkpath],
                           capture_output=True)
        if p.returncode != 0 or not p.stdout:
            return (ti, e, ent, False, 0, (p.stderr or b"")[:120].decode("utf-8", "replace"))
        dst = os.path.join(content, ent.replace("/", os.sep))
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        with open(dst, "wb") as f:
            f.write(p.stdout)
        return (ti, e, ent, True, len(p.stdout), "")

    got = {}
    with ThreadPoolExecutor(max_workers=args.jobs) as ex:
        for res in ex.map(do, tasks):
            ti, e, ent, ok, n, err = res
            if ok:
                got.setdefault(ti, []).append((e, n))
            else:
                print("  get failed:", ent, err)
    done = miss = 0
    for ti, r in enumerate(targets):
        if ti not in got:
            miss += 1
            print("  NO PAK ENTRY for", r["game_path"])
            continue
        if not args.dry_run:
            r["status"] = "cooked_restored"
            r["note"] = "resave reload crashed in UStaticMesh::PostLoad (GetRenderData null); restored cooked from pak"
        done += 1
        if done <= 3 or done % 100 == 0:
            print("  restored %d/%d: %s %s" % (done, len(targets), r["game_path"], got[ti]))
    if not args.dry_run:
        with open(man, "w", encoding="utf-8", newline="") as f:
            w = csv.DictWriter(f, fieldnames=colnames, delimiter="\t", extrasaction="ignore")
            w.writeheader()
            w.writerows(rows)
        print("updated", man)
    print("restored=%d miss=%d (tasks=%d)" % (done, miss, len(tasks)))


if __name__ == "__main__":
    main()
