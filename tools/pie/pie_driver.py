# pie_driver.py -- orchestrates a diagnostic PIE attempt on the isolated PIE scratch project.
# Flow: launch full editor (visible) -> wait for python remote-exec -> inject telemetry payload
#       -> pick trigger (real API candidate, else simulate fallback) -> monitor abslog markers
#       -> graceful/forced shutdown -> collect HighResShot pngs -> summary json.
# Read-only vs shared project; all writes land in C:\PiePIE + RE\out\pie.
import json
import os
import subprocess
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pyremote  # noqa: E402

PROJECT_DIR = r"C:\PiePIE\ProjectBoundary"
UPROJECT = os.path.join(PROJECT_DIR, "ProjectBoundary.uproject")
UE4EDITOR = r"C:\Users\33735\Epic Games\UE_4.27\Engine\Binaries\Win64\UE4Editor.exe"
MAP = "/Game/Maps/LevelsRebuilt/EA/Tutorial/Tutorial_Radar"
STATUS_PATH = r"C:\PiePIE\pie_status.json"
OUT_DIR = r"C:\Users\33735\Desktop\Daily\RE\out\pie"
TOOLS_DIR = os.path.dirname(os.path.abspath(__file__))
PAYLOAD = os.path.join(TOOLS_DIR, "pie_payload.py")
ANALYZER = os.path.join(TOOLS_DIR, "analyze_pie_log.py")

ATTEMPT = sys.argv[1] if len(sys.argv) > 1 else "pie_attempt2"
MAX_EDITOR_SECONDS = float(os.environ.get("PIE_MAX_SECONDS", "480"))
WAIT_PY_ALIVE = float(os.environ.get("PIE_WAIT_ALIVE", "300"))


def log(*a):
    print("[%s]" % time.strftime("%H:%M:%S"), *a, flush=True)


def sweep(crash_before):
    now = set()
    out = subprocess.run(["tasklist", "/FI", "IMAGENAME eq CrashReportClient.exe", "/FO", "CSV"],
                         capture_output=True, text=True).stdout
    for line in out.splitlines()[1:]:
        parts = line.split('","')
        if len(parts) > 1:
            pid = parts[1].strip('"')
            now.add(pid)
    new = now - crash_before
    for pid in new:
        subprocess.run(["taskkill", "/PID", pid, "/F"], capture_output=True)
    return new


def main():
    abslog = os.path.join(OUT_DIR, ATTEMPT + ".log")
    errlog = os.path.join(OUT_DIR, ATTEMPT + ".err.log")
    meta_path = os.path.join(OUT_DIR, ATTEMPT + ".meta.json")
    shots_dir = os.path.join(OUT_DIR, ATTEMPT + "_shots")
    os.makedirs(shots_dir, exist_ok=True)
    for f in (abslog, errlog, meta_path):
        if os.path.exists(f):
            os.remove(f)
    if os.path.exists(STATUS_PATH):
        os.remove(STATUS_PATH)

    crash_before = set()
    out = subprocess.run(["tasklist", "/FI", "IMAGENAME eq CrashReportClient.exe", "/FO", "CSV"],
                         capture_output=True, text=True).stdout
    for line in out.splitlines()[1:]:
        parts = line.split('","')
        if len(parts) > 1:
            crash_before.add(parts[1].strip('"'))

    args = [UE4EDITOR, UPROJECT, MAP, "-abslog=" + abslog, "-unattended", "-nosplash", "-nosound"]
    log("launching:", " ".join(args))
    t0 = time.time()
    proc = subprocess.Popen(args, stdout=open(errlog + ".out", "w"), stderr=open(errlog, "w"),
                            cwd=PROJECT_DIR)

    inject = os.environ.get("PIE_INJECT", "pyremote")
    ep = None
    trigger_api = None
    if inject == "startup_script":
        log("PIE_INJECT=startup_script -- in-editor timeline self-driven; external monitoring only")
    else:
        ep = pyremote.EditorConnection(log=log)
        alive = ep.wait_alive(total=WAIT_PY_ALIVE, interval=5.0,
                              progress=lambda: None)
        if not alive:
            log("FATAL editor python never came alive")
            proc.kill()
            sys.exit(2)

        res = ep.execute_file(PAYLOAD, timeout=60.0)
        log("payload result success:", res.get("success"))
        if not res.get("success"):
            log("payload output:", json.dumps(res.get("output"), ensure_ascii=False)[:4000])

        # read candidates from status file written by payload
        trigger_api = None
        status = {}
        for _ in range(10):
            time.sleep(1.0)
            if os.path.exists(STATUS_PATH):
                try:
                    status = json.load(open(STATUS_PATH, encoding="utf-8"))
                except (ValueError, OSError):
                    continue
                trigger_api = status.get("real_trigger_api")
                break
        log("candidates:", json.dumps(status.get("candidates", [])))
        log("has EditorLevelUtils:", status.get("has_level_utils"), "trigger api:", trigger_api)

        if trigger_api:
            code = "import unreal\ncallable = getattr(unreal.EditorLevelLibrary, '%s')\ncallable()\n" % trigger_api
            t = ep.execute(code, timeout=30.0)
            log("REAL_PIE_TRIGGER sent:", trigger_api, "success:", t.get("success"))
        else:
            log("NO real python PIE trigger -- waiting 90s for external UIA Play invoke")
            time.sleep(90)
            st = {}
            if os.path.exists(STATUS_PATH):
                try:
                    st = json.load(open(STATUS_PATH, encoding="utf-8"))
                except (ValueError, OSError):
                    st = {}
            if not st.get("pie_entered"):
                log("UIA window passed without PIE -- simulate fallback")
                t = ep.execute("import unreal\nunreal.EditorLevelLibrary.editor_play_simulate()\n", timeout=30.0)
                log("simulate fallback success:", t.get("success"))

    # monitor until editor exits or timeout
    deadline = t0 + MAX_EDITOR_SECONDS
    while time.time() < deadline:
        rc = proc.poll()
        if rc is not None:
            log("editor exited rc=", rc, "elapsed=%.1fs" % (time.time() - t0))
            break
        time.sleep(5.0)
    else:
        log("timeout %ss -- closing editor gracefully then forcing" % MAX_EDITOR_SECONDS)
        subprocess.run(["taskkill", "/PID", str(proc.pid)], capture_output=True)
        try:
            proc.wait(timeout=10)
        except subprocess.TimeoutExpired:
            subprocess.run(["taskkill", "/PID", str(proc.pid), "/T", "/F"], capture_output=True)
            proc.wait(timeout=10)
    new_crash = sweep(crash_before)
    log("crash reporters swept:", new_crash)

    # collect screenshots (HighResShot lands in scratch Saved)
    shot_root = os.path.join(PROJECT_DIR, "Saved", "Screenshots")
    shots = []
    if os.path.isdir(shot_root):
        for root, _dirs, files in os.walk(shot_root):
            for fn in files:
                if fn.lower().endswith(".png"):
                    src = os.path.join(root, fn)
                    dst = os.path.join(shots_dir, fn)
                    try:
                        with open(src, "rb") as fi, open(dst, "wb") as fo:
                            fo.write(fi.read())
                        shots.append(dst)
                    except OSError:
                        pass
    log("shots collected:", shots)

    # analyze log
    analysis = ""
    if os.path.exists(abslog):
        try:
            analysis = subprocess.run([sys.executable, ANALYZER, abslog],
                                      capture_output=True, text=True, timeout=120).stdout
            with open(os.path.join(OUT_DIR, ATTEMPT + "_analysis.md"), "w", encoding="utf-8") as f:
                f.write(analysis)
        except Exception as e:
            log("analyzer failed:", repr(e))

    final_status = {}
    if os.path.exists(STATUS_PATH):
        try:
            final_status = json.load(open(STATUS_PATH, encoding="utf-8"))
        except (ValueError, OSError):
            pass

    meta = {
        "attempt": ATTEMPT, "project": PROJECT_DIR, "map": MAP,
        "abslog": abslog, "elapsed_sec": round(time.time() - t0, 1),
        "exit_code": proc.returncode,
        "trigger_api": trigger_api,
        "final_status": final_status,
        "shots": shots,
        "crash_swept": sorted(new_crash),
    }
    with open(meta_path, "w", encoding="utf-8") as f:
        json.dump(meta, f, ensure_ascii=False, indent=2)
    log("meta written:", meta_path)
    if ep is not None:
        ep.close()


if __name__ == "__main__":
    main()
