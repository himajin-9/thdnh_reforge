"""Cross-build Windows x64 test binaries on Linux with Python 3.12 and ziglang 0.14.1."""
import hashlib
import re
import os
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import tarfile
from tempfile import TemporaryDirectory
from xml.etree import ElementTree as ET

ROOT = Path(__file__).resolve().parents[2]
WORK = ROOT / "out/zig-build"
OUT = ROOT / "out/x64/Zig"
# Retain legacy projects in source control without making them build targets.
PROJECTS = {"DnhConfig": "config.exe", "FileArchiver": "FileArchiver.exe", "DnhExecutor": "th_dnh.exe"}
ZIG = [sys.executable, "-m", "ziglang"]
ALPHA = os.environ.get("DNH_ALPHA_BUILD") == "1"
TARGET = ["-target", "x86_64-windows-gnu"]
# SHA-512 values from the vcpkg libogg and libvorbis portfiles.
PACKAGES = {
    "zlib-1.3.2": "16fea4df307a68cf0035858abe2fd550250618a97590e202037acd18a666f57afc10f8836cbbd472d54a0e76539d0e558cb26f059d53de52ff90634bbf4f47d4",
    "ogg-1.3.6": "c247e1da8b12f8b33272fafb6d7c171a1a2687c3632977439fa60b96ccc2ad751d88a2931bb3e18e1ddf2eea2e82cdd0aab087b2ec5393a9228c703476fa0167",
    "vorbis-1.3.7": "bfb6f5dbfd49ed38b2b08b3667c06d02e68f649068a050f21a3cc7e1e56b27afd546aaa3199c4f6448f03f6e66a82f9a9dc2241c826d3d1d4acbd38339b9e9fb",
}
ZLIB = [f"zlib-1.3.2/{name}.c" for name in "adler32 crc32 inflate inftrees inffast zutil".split()]
AUDIO = ["ogg-1.3.6/src/framing.c", "ogg-1.3.6/src/bitwise.c"]
AUDIO += [f"vorbis-1.3.7/lib/{name}.c" for name in (
    "analysis bitrate block codebook envelope floor0 floor1 info lookup lpc lsp "
    "mapping0 mdct psy registry res0 sharedbook smallft synthesis vorbisfile window"
).split()]


def fetch(package, digest):
    name, version = package.split("-")
    archive = Path(package + ".tar.gz")
    if not archive.exists():
        owner = "madler" if name == "zlib" else "xiph"
        url = f"https://codeload.github.com/{owner}/{name}/tar.gz/v{version}"
        subprocess.run(["curl", "-fsSL", url, "-o", archive], check=True)
    if hashlib.sha512(archive.read_bytes()).hexdigest() != digest:
        raise ValueError(f"Invalid SHA-512 for {archive}")
    with tarfile.open(archive) as src:
        src.extractall(filter="data")
    if name == "zlib":
        shutil.copyfile(Path(package) / "LICENSE", OUT / "zlib-LICENSE.txt")
        return
    shutil.copyfile(Path(package) / "COPYING", OUT / f"lib{name}-LICENSE.txt")


def build_object(path):
    obj = path.replace("/", "_") + ".obj"
    includes = ["-Izlib-1.3.2", "-Iogg-1.3.6/include", "-Ivorbis-1.3.7/include"]
    if path.endswith(".c"):
        flags = ["cc", "-O2", "-Ivorbis-1.3.7/lib"]
    else:
        flags = ["c++", "-std=c++14", "-fms-extensions", "-Wno-error=address-of-temporary",
                 "-DNDEBUG", "-U_DEBUG", "-D_int64=long long"]
        revision = os.environ.get("DNH_SOURCE_COMMIT")
        if revision is not None:
            if not re.fullmatch(r"[a-f0-9]{40}", revision):
                raise ValueError("Expected full Git revision")
            flags.append(f'-DREFORGE_COMMIT="{revision}"')
        if os.environ.get("DNH_AUDIT_CONVERSIONS") == "1":
            flags += ["-Wfloat-conversion", "-Wshorten-64-to-32", "-Wuninitialized"]
        # Keep FP contraction off in gameplay code. Profile copies use the same flags.
        if Path(path).name.removeprefix("profile_") in {
            "StgIntersection.cpp", "StgShot.cpp", "StgItem.cpp", "RenderObject.cpp", "Script.cpp", "ScriptValue.cpp",
            "ScriptParser.cpp", "ScriptMachine.cpp", "GstdUtility.cpp",
        }:
            flags += ["-O2", "-ffp-contract=off", "-fno-strict-aliasing"]
        if "/gstd/" not in path and "/FileArchiver/" not in path:
            flags += ["-include", "windows-macros.hpp"]
    if ALPHA:
        flags += ["-g0"]
    with open(obj + ".log", "w") as log:
        result = subprocess.run([*ZIG, *flags, *TARGET, *includes, "-c", path, "-o", obj], stderr=log)
        if not result.returncode and "-Wshorten-64-to-32" in flags:
            log.write(f"\nConversion audit completed: {path}\n")
    if result.returncode:
        raise RuntimeError(f"Compilation failed. See {WORK / (obj + '.log')}")
    return obj


def inputs(project, tag):
    return [node.attrib["Include"].replace("\\", "/")
            for node in project.findall(f".//{{*}}{tag}[@Include]")]


def link(name, project, objects):
    rc, = inputs(project, "ResourceCompile")
    res = name + ".res"
    subprocess.run([*ZIG, "rc", "/c65001", "/i", str((ROOT / rc).parent), rc, res], check=True)
    exe = OUT / PROJECTS[name]
    args = [objects[path] for path in inputs(project, "ClCompile")]
    args += [objects[path] for path in ZLIB]
    args += [res, "-lwinmm", "-lcomctl32", "-lpdh", "-lgdi32", "-lshlwapi", "-lpsapi",
             "-lole32", "-luuid", "-lcomdlg32", "-lshell32"]
    if name != "FileArchiver":
        args += [objects[path] for path in AUDIO]
        args += ["-lmsacm32", "-ld3dx9_43"]
        args += ["-ld3d9", "-ldxguid", "-ldinput8", "-ldsound"]
    if ALPHA:
        args.append("-s")
    subprocess.run([*ZIG, "c++", *TARGET, "-municode", "-Wl,--subsystem,windows",
                    *args, "-o", exe], check=True)
    data = exe.read_bytes()
    offset, = struct.unpack_from("<I", data, 60)
    if struct.unpack_from("<4sH18xH66xH", data, offset) != (b"PE\0\0", 0x8664, 0x20B, 2):
        raise ValueError(f"Expected AMD64 GUI executable: {exe}")
    print(f"Verified {exe}", flush=True)


def check_output(folder):
    # Never delete an old product or silently reuse its output directory.
    if folder.is_dir() and any(p.name.casefold() == "dnhviewer.exe" for p in folder.iterdir()):
        raise ValueError("Old Viewer output found. Use a separate, clean build directory.")


def main():
    check_output(OUT)
    WORK.mkdir(parents=True, exist_ok=True)
    OUT.mkdir(parents=True, exist_ok=True)
    os.chdir(WORK)
    os.environ.setdefault("ZIG_GLOBAL_CACHE_DIR", str(WORK / "cache"))
    for package, digest in PACKAGES.items():
        fetch(package, digest)
    # Clang reads UTF-8. Never convert the checkout or runtime scripts in place.
    for path in (ROOT / "source").rglob("*"):
        if path.is_relative_to(ROOT / "source/TouhouDanmakufu/DnhViewer"):
            continue
        if path.suffix not in {".h", ".hpp", ".cpp", ".rc", ".rc2"}:
            continue
        dest = path.relative_to(ROOT)
        dest.parent.mkdir(parents=True, exist_ok=True)
        text = path.read_text(encoding="cp932")
        if path.suffix == ".rc":
            text = text.replace("code_page(932)", "code_page(65001)")
        dest.write_text(text, encoding="utf-8")
    Path("source/icons").mkdir(parents=True, exist_ok=True)
    for icon in ("Config.ico", "FileArchiver.ico", "Reforge.ico"):
        shutil.copyfile(ROOT / "source/icons" / icon, Path("source/icons") / icon)
    # Match the Windows SDK min/max macros omitted by libc++.
    Path("windows-macros.hpp").write_text('''#include "source/GcLib/gstd/GstdConstant.hpp"
#ifndef min
#define min(a,b) (((a)<(b))?(a):(b))
#define max(a,b) (((a)>(b))?(a):(b))
#endif
''')
    projects = {name: ET.parse(ROOT / f"{name}.vcxproj") for name in PROJECTS}
    paths = sorted({p for proj in projects.values() for p in inputs(proj, "ClCompile")}) + AUDIO + ZLIB
    with ThreadPoolExecutor(max_workers=4) as pool:
        objects = dict(zip(paths, pool.map(build_object, paths)))
    for name, project in projects.items():
        link(name, project, objects)
    if ALPHA:
        return  # No original runtime assets in the alpha build.
    for item in ("resource", "script"):
        shutil.copytree(ROOT / "bin_th_dnh" / item, OUT / item, dirs_exist_ok=True)
    for item in ("license.txt", "readme.txt"):
        shutil.copyfile(ROOT / "bin_th_dnh" / item, OUT / item)


if __name__ == "__main__":
    if os.environ.get("DNH_AUDIT_CONVERSIONS") == "1":
        # Cached Zig objects can be returned without the original diagnostics.
        with TemporaryDirectory(prefix="dnh-audit-") as cache:
            os.environ["ZIG_GLOBAL_CACHE_DIR"] = cache
            main()
    else:
        main()
