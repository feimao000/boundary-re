"""Check a ProjectBoundary checkout; optionally build and smoke-test the same project."""

import argparse
import json
from pathlib import Path
import re
import subprocess
import sys

import run_smoke


INCLUDE = re.compile(r'^\s*#\s*include\s+["<]([^">]+)[">]')
MODULES = ("ProjectBoundary", "PBDataTable")
CHECKOUT = Path(__file__).resolve().parent


def read_object(path):
    try:
        data = json.loads(path.read_text(encoding="utf-8-sig"))
    except ValueError as exc:
        raise ValueError(f"{path}: {exc}") from exc
    if not isinstance(data, dict):
        raise ValueError(f"Expected a JSON object: {path}")
    return data


def entries(data, key):
    values = data.get(key, [])
    if not isinstance(values, list) or not all(
            isinstance(item, dict) and isinstance(item.get("Name"), str) and item["Name"] for item in values):
        raise ValueError(f"Invalid {key} list in .uproject")
    return values


def check_includes(path):
    # 只检查本工程的直接引用；引擎头和跨模块可见性由 UBT 判断。
    lines = path.read_text(encoding="utf-8-sig").splitlines()
    if not lines:
        yield f"Empty source file: {path}"
        return
    generated = False
    for number, line in enumerate(lines, 1):
        match = INCLUDE.match(line)
        if not match:
            continue
        name = match[1]
        where = f"{path}:{number}"
        if generated:
            yield f"{where}: include after .generated.h: {name}"
        if name.endswith(".generated.h"):
            generated = True
            if name != path.stem + ".generated.h":
                yield f"{where}: unexpected generated header: {name}"
        elif name.startswith(("PB", "ProjectBoundary")) and not (path.parent / name).is_file():
            # 支持紧邻的可选头守卫，不把未受保护的同名引用当作可选。
            if number > 1 and lines[number - 2].strip() == f'#if __has_include("{name}")':
                continue
            yield f"{where}: missing local header: {name}"
    if path.suffix == ".h" and not generated and any(
            re.match(r"^\s*U(CLASS|STRUCT|ENUM|INTERFACE)\s*\(", line) for line in lines):
        yield f"{path}: missing {path.stem}.generated.h"


def compare_checkout(root):
    """只对比两份源码，不向外部工程写入文件。"""
    for path in sorted((CHECKOUT / "Source").rglob("*")):
        if path.suffix not in (".cpp", ".h", ".cs") or not path.is_file():
            continue
        other = root / path.relative_to(CHECKOUT)
        if not other.is_file():
            yield f"Missing in external project: {other}"
        elif path.read_bytes().replace(b"\r\n", b"\n") != other.read_bytes().replace(b"\r\n", b"\n"):
            yield f"Source differs from checkout: {other}"


def check_source(project, descriptor):
    root = project.parent
    source = root / "Source"
    modules = {item["Name"] for item in entries(descriptor, "Modules")}
    if descriptor.get("EngineAssociation") != "4.27":
        yield f"{project}: expected EngineAssociation 4.27"
    for name in MODULES:
        if name not in modules:
            yield f"{project}: missing module: {name}"
    required = [root / "Config/DefaultEngine.ini", source / "ProjectBoundary/PBGenerated.h",
                source / "ProjectBoundary/PBRecompSmokeCommandlet.cpp"]
    for suffix in ("", "Editor"):
        required.append(source / f"ProjectBoundary{suffix}.Target.cs")
    for name in MODULES:
        required.append(source / name / f"{name}.Build.cs")
        required.append(source / name / f"{name}.cpp")
    for path in required:
        if not path.is_file() or not path.stat().st_size:
            yield f"Missing or empty: {path}"
    for ext in (".h", ".cpp"):
        paths = sorted(source.rglob("*" + ext))
        print(f"Source {ext}: {len(paths)}")
        for path in paths:
            yield from check_includes(path)


def check_engine(engine, project, plugins):
    if not engine.is_dir():
        yield f"Missing engine directory: {engine} (set UE427_ROOT or --engine)"
        return
    for path in (engine / "Build/BatchFiles/Build.bat", engine / "Binaries/Win64/UE4Editor.exe",
                 engine / "Binaries/Win64/UE4Editor-Cmd.exe", engine / "Content/Maps/Entry.umap"):
        if not path.is_file():
            yield f"Missing: {path}"
    version = engine / "Build/Build.version"
    if not version.is_file():
        yield f"Missing: {version} (set UE427_ROOT or --engine)"
    else:
        data = read_object(version)
        actual = tuple(data.get(k) for k in ("MajorVersion", "MinorVersion", "PatchVersion"))
        if actual != (4, 27, 2):
            yield f"{version}: expected 4.27.2, got {'.'.join(map(str, actual))}"
        else:
            print("Engine version: 4.27.2")
    available = {p.stem.lower() for root in (engine, project.parent)
                 for p in (root / "Plugins").rglob("*.uplugin") if p.is_file()}
    for name in plugins:
        if name.lower() not in available:
            yield f"Missing enabled plugin: {name}.uplugin"


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--project", type=Path, help="ProjectBoundary.uproject file or project directory")
    parser.add_argument("--engine", type=Path, help="UE 4.27.2 installation root")
    action = parser.add_mutually_exclusive_group()
    action.add_argument("--source-only", action="store_true", help="skip engine checks")
    action.add_argument("--build", action="store_true", help="build ProjectBoundaryEditor Win64 Development")
    parser.add_argument("--compare-source", action="store_true", help="require external sources to match this checkout")
    parser.add_argument("--smoke", choices=(*run_smoke.MODES, "all"), help="run only after a successful --build")
    args = parser.parse_args(argv)
    if args.smoke and not args.build:
        parser.error("--smoke requires --build; use run_smoke.py for existing binaries")
    project = run_smoke.project_path(args.project)
    print(f"Project: {project}")
    if project.name.lower() != "projectboundary.uproject":
        parser.error("expected ProjectBoundary.uproject, not another editor target")
    try:
        descriptor = read_object(project)
        plugins = sorted(item["Name"] for item in entries(descriptor, "Plugins")
                         if item.get("Enabled") and not item.get("Optional"))
        errors = list(check_source(project, descriptor))
        if args.compare_source and project.parent != CHECKOUT:
            errors.extend(compare_checkout(project.parent))
        print("Required plugins:", ", ".join(plugins))
        if not (project.parent / "Source/ProjectBoundary/PBRecompGES.h").is_file():
            print("NOTE: PBRecompGES.h absent; world smoke covers the boundary only, not the event chain.")
        if not (project.parent / "Content").is_dir():
            print("NOTE: no project Content directory; game maps and assets are not checked.")
        if not args.source_only:
            engine = run_smoke.engine_root(args.engine) / "Engine"
            print(f"Engine: {engine}")
            errors.extend(check_engine(engine, project, plugins))
        if errors:
            for error in errors:
                print(f"ERROR: {error}", file=sys.stderr)
            return 2
        print("PASS source layout only" if args.source_only else "PASS project and engine preflight", flush=True)
        if args.build:
            # Build.bat 最终交给 cmd.exe；仓库或安装目录中的命令字符不能直接传给它。
            if any(char in str(path) for char in '&|<>^%!"\r\n' for path in (engine, project)):
                raise ValueError("Move the checkout and engine to paths without cmd.exe metacharacters.")
            command = [str(engine / "Build/BatchFiles/Build.bat"), "ProjectBoundaryEditor",
                       "Win64", "Development", f"-Project={project}", "-WaitMutex"]
            result = subprocess.run(command, cwd=project.parent, check=False)
            if result.returncode:
                print(f"Build failed: {result.returncode}", file=sys.stderr)
                return result.returncode
            if args.smoke:
                return run_smoke.run_smoke(engine / "Binaries/Win64/UE4Editor-Cmd.exe", project, args.smoke)
    except (ValueError, OSError) as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main())
