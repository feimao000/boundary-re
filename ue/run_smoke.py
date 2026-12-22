"""Run one or all PBRecompSmoke modes, checking a fresh report for each."""

import argparse
import os
from pathlib import Path
import re
import subprocess
import sys
import uuid


def project_path(value=None) -> Path:
    path = Path(value or os.environ.get("PB_UE_PROJECT") or Path(__file__).parent).expanduser()
    if path.suffix.lower() != ".uproject" or path.is_dir():
        path = path / "ProjectBoundary.uproject"
    return path.resolve()


def engine_root(value=None) -> Path:
    default = Path(os.environ.get("ProgramFiles", r"C:\Program Files")) / "Epic Games" / "UE_4.27"
    return Path(value or os.environ.get("UE427_ROOT") or default).expanduser().resolve()


MODES = {
    "default": (),
    "world": ("-world",),
    "pcr": ("-world", "-pcr"),
    "lp": ("-world", "-lp"),
    "lpconfirm": ("-world", "-lp", "-lpconfirm"),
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
    if "-pcr" in flags and not any(line.startswith("WORLD PCR 213/208/AutoGenFunc OK ") for line in lines):
        raise ValueError("PCR checks did not finish")
    if "-lp" in flags and not re.search(r"^WORLD LP slate-create-attempt=\d slate=\d lp-create=1 setplayer=1 ", text, re.M):
        raise ValueError("LocalPlayer was not created and attached")
    if "-lpconfirm" in flags:
        required = ("WORLD LP round23 confirmflow=1 ",
                    "WORLD LP round28 confirm-delegate-bound=1 confirm-callback=1 ")
        if not all(any(line.startswith(prefix) for line in lines) for prefix in required):
            raise ValueError("confirmation flow or callback did not complete")


def run_smoke(editor: Path, project: Path, mode: str) -> int:
    for path in (editor, project):
        if not path.is_file():
            print(f"Missing file: {path}", file=sys.stderr)
            return 2
    if mode != "all":
        return _run_mode(editor, project, mode)
    results = {name: _run_mode(editor, project, name) for name in MODES}
    print("Summary:")
    for name, code in results.items():
        status = "PASS" if code == 0 else f"FAIL({code})"
        print(f"  {name}: {status}")
    return max(results.values())


def _run_mode(editor: Path, project: Path, mode: str) -> int:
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
        report_text = read_report(report)
        check_report(report_text, mode)
    except FileNotFoundError:
        print("No report for this run. Check the editor log and rebuild the commandlet.", file=sys.stderr)
        return 1
    except (OSError, ValueError) as exc:
        print(f"Invalid smoke report: {exc}", file=sys.stderr)
        return 1
    for line in report_text.splitlines():
        if line.startswith("WORLD GES mode="):
            print(line)
    if result.returncode != 0:
        print("Smoke assertions passed, but the editor exited abnormally. Check Saved/Logs.", file=sys.stderr)
        return 1
    print(f"PASS {mode}")
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--engine", type=Path, help="engine root (default: UE427_ROOT or UE_4.27 under Program Files)")
    parser.add_argument("--mode", choices=(*MODES, "all"), default="default")
    parser.add_argument("--project", type=Path,
                        help=".uproject file or directory (default: PB_UE_PROJECT or the in-repo ue/ project)")
    args = parser.parse_args()
    editor = engine_root(args.engine) / "Engine" / "Binaries" / "Win64" / "UE4Editor-Cmd.exe"
    return run_smoke(editor, project_path(args.project), args.mode)


if __name__ == "__main__":
    sys.exit(main())
