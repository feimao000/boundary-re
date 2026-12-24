"""Run a single PBRecompSmoke mode and verify only its own report."""

import argparse
import os
from pathlib import Path
import re
import subprocess
import sys
import uuid


def _default_project():
    # Repo checkout builds in-repo; this workspace builds out-of-tree (PB_UE_PROJECT).
    env = os.environ.get("PB_UE_PROJECT")
    if env:
        return Path(env) / "ProjectBoundary.uproject"
    return Path(__file__).resolve().with_name("ProjectBoundary.uproject")

PROJECT = _default_project()
MODES = {
    "default": (),
    "world": ("-world",),
    "pcr": ("-world", "-pcr"),
    "lp": ("-world", "-lp"),
    "lpconfirm": ("-world", "-lp", "-lpconfirm"),
    "online": ("-world", "-lp", "-online", "-LogicServerURL=http://127.0.0.1:8000"),
}


def read_report(path: Path) -> str:
    data = path.read_bytes()
    # UE4 FFileHelper selects ANSI for ASCII output and UTF-16 for Unicode.
    if data.startswith((b"\xff\xfe", b"\xfe\xff")):
        return data.decode("utf-16")
    return data.decode("utf-8-sig")


def check_report(text: str, mode: str) -> None:
    lines = text.rstrip().splitlines()
    results = [line for line in lines if line.startswith("RESULT:")]
    if len(results) != 1 or lines[-1] != results[0]:
        raise ValueError("expected exactly one final RESULT line")
    if results[0] != "RESULT: 0 fail(s)":
        raise ValueError(results[0])
    if any(line.startswith("FAIL ") for line in lines):
        raise ValueError("failure reported alongside a zero failure count")
    if not any(line.startswith("OK   PBGameMode_Menu_BP ") for line in lines):
        raise ValueError("missing reflection checks")
    flags = MODES[mode]
    if "-world" in flags and "WORLD BeginPlay done" not in lines:
        raise ValueError("world did not reach BeginPlay")
    if "-world" in flags:
        ges = [line for line in lines if line.startswith("WORLD GES event-chain ")]
        if ges != ["WORLD GES event-chain OK broadcasts=5 deliveries=2 payload-checks=2"]:
            raise ValueError("missing or inconsistent GES event-chain checks; rebuild ProjectBoundaryEditor")
    if "-pcr" in flags and not any(line.startswith("WORLD PCR 213/208/AutoGenFunc OK ") for line in lines):
        raise ValueError("PCR checks did not finish")
    if "-lp" in flags and not re.search(r"^WORLD LP slate-create-attempt=\d slate=\d lp-create=1 setplayer=1 ", text, re.M):
        raise ValueError("LocalPlayer was not created and attached")
    if "-lpconfirm" in flags:
        required = ("WORLD LP round23 confirmflow=1 ",
                    "WORLD LP round28 confirm-delegate-bound=1 confirm-callback=1 ")
        if not all(any(line.startswith(prefix) for line in lines) for prefix in required):
            raise ValueError("confirmation flow or callback did not complete")
    if "-online" in flags:
        if not re.search(r"^ONLINE chain http-login=1 handshake=1 batch=1\(count \d+\) heartbeats=\d+ matchmaking-trio=1 presence-cycle=1 travel-ready=1 \(want all 1\)$", text, re.M):
            raise ValueError("online login-chain checks did not pass (needs a running metaserver + -LogicServerURL)")


def run_smoke(editor: Path, project: Path, mode: str) -> int:
    for path in (editor, project):
        if not path.is_file():
            print(f"Missing file: {path}", file=sys.stderr)
            return 2
    run_id = uuid.uuid4().hex
    report = project.parent / "Saved" / f"PBRecompSmoke-{run_id}.txt"
    if report.exists():
        print(f"Refusing to reuse {report}", file=sys.stderr)
        return 2
    command = [str(editor), str(project), "-run=PBRecompSmoke", f"-SmokeRunId={run_id}",
               *MODES[mode], "-stdout", "-unattended", "-nosplash", "-log"]
    print(f"Mode: {mode} | Report: {report}", flush=True)
    try:
        result = subprocess.run(command, cwd=project.parent, check=False)
    except OSError as exc:
        print(f"Editor launch failed: {exc}", file=sys.stderr)
        return 2
    print(f"Editor exit: {result.returncode}", flush=True)
    try:
        check_report(read_report(report), mode)
    except FileNotFoundError:
        print("No report for this run. Check the editor log and rebuild the commandlet.", file=sys.stderr)
        return 1
    except (OSError, ValueError) as exc:
        print(f"Invalid smoke report: {exc}", file=sys.stderr)
        return 1
    if result.returncode != 0:
        print("Smoke assertions passed, but the editor exited abnormally. Check Saved/Logs.", file=sys.stderr)
        return 1
    print(f"PASS {mode}")
    return 0


def main() -> int:
    default_root = Path(os.environ.get("ProgramFiles", r"C:\Program Files")) / "Epic Games" / "UE_4.27"
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--engine", type=Path, default=Path(os.environ.get("UE427_ROOT") or default_root))
    parser.add_argument("--mode", choices=MODES, default="default")
    parser.add_argument("--project", type=Path, default=PROJECT,
                        help="uproject path (default: PB_UE_PROJECT or the in-repo ue/ project)")
    args = parser.parse_args()
    editor = args.engine.resolve() / "Engine" / "Binaries" / "Win64" / "UE4Editor-Cmd.exe"
    return run_smoke(editor, args.project.resolve(), args.mode)


if __name__ == "__main__":
    sys.exit(main())
