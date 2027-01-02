"""Export or check D-01 sidecars offline. Never launch the supplied executable."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys

from editor_manifest import read_build

sys.path.insert(0, str(Path(__file__).resolve().parent / "api"))
from aliases import ROOT, registrations
from inventory import strip_comments

FILES = {"3": "th_dnh.g3.v2.json", "4": "th_dnh.g4.v2.json"}
MANIFEST = "th_dnh.exe.generations.json"


def encode(obj):
    return (json.dumps(obj, ensure_ascii=False, separators=(",", ":")) + "\n").encode("utf-8")


def parameter(text):
    name, kind, description = text.split(" ", 2)
    if not name.isascii() or not name.isidentifier() or not kind or not description:
        raise ValueError(f"Invalid parameter: {text}")
    # Only explicit labels from details.tsv. In particular, do not infer a
    # length unit from x/y or treat a conditional 2D/3D coordinate as px.
    label = re.search(r"（(px/フレーム²|px/フレーム|度/フレーム|px|度|秒)[）。、]", description)
    unit = label[1] if label else None
    if description.endswith(("（整数、px）", "（整数、0～8192px）")):
        unit = "px"
    elif "フレーム数（" in description or "フレーム番号（" in description:
        unit = "フレーム"
    elif "バイト数（" in description:
        unit = "バイト"
    return dict(name=name, type=kind, unit=unit)


def qualified_common():
    """Generation-4 functions that have no old name or v1 registration."""
    code = strip_comments((ROOT / "source/GcLib/gstd/ScriptClient.cpp").read_text("cp932"))
    table, = re.findall(r"std::array<function, \d+> qualifiedCommon = \{\{(.*?)\}\};", code, re.S)
    signatures = {
        "Random::Real": ("false", "real 有限の binary64 で min < max のとき [min, max) の実数。1語消費。"),
        "Random::Int": ("true", "real 整数の -2147483648 ≤ min < max ≤ 2147483648 で [min, max) の一様整数。棄却分を含め1語以上消費。"),
    }
    for line in table.strip().splitlines():
        row = re.fullmatch(r'\{"([A-Za-z]+::[A-Za-z]+)", ScriptClientBase::Func_Random<(true|false)>, 2\},',
                           line.strip())
        if not row or row[1] not in signatures:
            raise ValueError(f"Unknown or duplicate qualified registration: {line}")
        name = row[1]
        mode, result = signatures.pop(name)
        if row[2] != mode:
            raise ValueError(f"Unexpected callback for {name}")
        yield dict(kind="function", table="qualifiedCommon", name=name.split("::")[1],
                   qualifiedName=name, oldName=None, internal=False, argc=2,
                   parameters=[dict(name=n, type="real", unit=None) for n in ("min", "max")],
                   returns=result + " メインスレッド専用。型・範囲が不正なら実行時エラー、消費なし。",
                   introducedGeneration=4, removedGeneration=None)
    if signatures:
        raise ValueError(f"Missing qualified registrations: {sorted(signatures)}")


def qualified_stage(details):
    """Only stage contexts have the movement setters. Preserve their parameter units."""
    code = strip_comments((ROOT / "source/TouhouDanmakufu/Common/StgStageScript.cpp").read_text("cp932"))
    table, = re.findall(r"std::array<gstd::function, 1> qualifiedStage = \{\{(.*?)\}\};", code, re.S)
    if table.strip() != '{"Move::SetVelocity", StgStageScript::Func_Move_SetVelocity, 3},':
        raise ValueError("Unexpected qualified stage registration")
    speed, angle = (details["stgFunction", "ObjMove_Set" + suffix] for suffix in ("Speed", "Angle"))
    id1, velocity = speed["parameters"].split(";")
    id2, direction = angle["parameters"].split(";")
    if id1 != id2 or speed["result"] != angle["result"]:
        raise ValueError("Inconsistent movement setter signatures")
    yield dict(kind="function", table="qualifiedStage", name="SetVelocity", qualifiedName="Move::SetVelocity",
               oldName=None, internal=False, argc=3, parameters=list(map(parameter, (id1, velocity, direction))),
               returns=speed["result"], introducedGeneration=4, removedGeneration=None)


def qualified_dx(details):
    """Use the legacy coordinate units, including null for mixed 2D/3D coordinates."""
    code = strip_comments((ROOT / "source/GcLib/directx/DxScript.cpp").read_text("cp932"))
    table, = re.findall(r"std::array<gstd::function, 1> qualifiedDx = \{\{(.*?)\}\};", code, re.S)
    if not re.fullmatch(r'\s*\{"Render::SetTransform",\s*DxScript::Func_Render_SetTransform,\s*7\},\s*', table):
        raise ValueError("Unexpected qualified DirectX registration")
    position, scale = (details["dxFunction", "ObjRender_Set" + suffix] for suffix in ("Position", "ScaleXYZ"))
    coords, factors = ([parameter(v) for v in row["parameters"].split(";")] for row in (position, scale))
    if coords[0] != factors[0] or position["result"] != scale["result"]:
        raise ValueError("Inconsistent render setter signatures")
    params = coords + [dict(p, name="s" + p["name"]) for p in factors[1:]]
    yield dict(kind="function", table="qualifiedDx", name="SetTransform", qualifiedName="Render::SetTransform",
               oldName=None, internal=False, argc=7, parameters=params, returns=scale["result"],
               introducedGeneration=4, removedGeneration=None)


def qualified_attack():
    """Check the three actual tables, including the qualified event constant."""
    tables = {
        "qualifiedControl": ("StgControlScript", [
            ("System::GetPlayMode", "GetPlayMode", "string 通し run、練習 practice-single / practice-multi、other、unknown、独自の custom/ 名。再生中かどうかとは独立。同じパッケージ内の遷移・リトライで保持。セッション終了時に破棄し、通常リトライを含む新規開始時に初期化。"),
            ("System::SetPlayMode", "SetPlayMode", "boolean 制御元の初期化中、初回攻撃開始前に標準名または custom/ 以下の空でない名前を指定。不正・権限外・確定後は false で不変。同じパッケージ内のリトライでは再指定不可。"),
        ]),
        "qualifiedAttack": ("StgStageScript", [
            ("Attack::EnableEndEvent", "EnableEndEvent", "返却なし。所有元で一度だけの同期通知 Attack::End を事前登録。重複登録可。"),
            ("Attack::GetEndReason", "GetEndReason", "string 所有元で defeat / timeout / abort。未確定・対象外は unknown。"),
            ("Attack::GetEndDestination", "GetEndDestination", "string 実際の予定から next-attack / next-stage / result / exit。未確定・対象外は unknown。"),
            ("Attack::IsLastAttack", "IsLastAttack", "real 定義された攻撃列の末尾なら 1、それ以外は 0、未確定・対象外は -1。"),
            ("Attack::HasNextAttack", "HasNextAttack", "real 今回の遷移に次の攻撃があれば 1、なければ 0、未確定・対象外は -1。"),
            ("Attack::WaitForEffect", "WaitForEffect", "boolean 所有元の Attack::End 内で、一度だけ演出グループの完了を待つよう登録。空名・閉鎖中・整数1〜3600以外・強制終了時は false。通知フレームとポーズを数えず、期限で残る対象を停止。"),
        ]),
        "qualifiedAttackConstant": ("StgStageScript", [("Attack::End", "AttackEnd", None)]),
    }
    for table, (owner, specs) in tables.items():
        source = ROOT / "source/TouhouDanmakufu/Common" / (owner + ".cpp")
        code = strip_comments(source.read_text("cp932"))
        pattern = rf"std::array<gstd::function, {len(specs)}> {table} = \{{\{{(.*?)\}}\}};"
        rows, = re.findall(pattern, code, re.S)
        actual = [line.strip() for line in rows.strip().splitlines()]
        expected = []
        for full, func, result in specs:
            params = []
            if full == "System::SetPlayMode":
                params = [dict(name="name", type="string", unit=None)]
            elif full == "Attack::WaitForEffect":
                params = [dict(name="group", type="string", unit=None),
                          dict(name="frames", type="real", unit="論理フレーム")]
            expected.append(f'{{"{full}", {owner}::Func_{func}, {len(params)}}},')
            yield dict(kind="function" if result else "constant", table=table, name=full.split("::")[1],
                       qualifiedName=full, oldName=None, internal=False, argc=len(params) if result else None,
                       parameters=params if result else None, returns=result, introducedGeneration=4,
                       removedGeneration=None)
        if actual != expected:
            raise ValueError(f"Unexpected {table} registrations")


def qualified_tasks():
    """Per-VM operations are available to every generation-4 script client."""
    code = strip_comments((ROOT / "source/GcLib/gstd/ScriptClient.cpp").read_text("cp932"))
    body, = re.findall(r"std::array<function, 4> qualifiedTask = \{\{(.*?)\}\};", code, re.S)
    specs = {
        "SetSpawnGroup": "boolean 現在の実行文脈から起動する子 task の所属を指定。空文字で親の所属（ルートは未所属）の継承へ戻す。閉鎖中の名前も指定可。文字列以外は false。",
        "StopGroup": "boolean 同じ VM の指定グループを閉じ、全メンバーを安全点で停止。未知名と再停止も可。空文字・文字列以外は false。",
        "GetGroupCount": "real 同じ VM の未解放 task 数。実行中・休止中・停止処理中を含む。未知名は 0、空文字・文字列以外は -1。",
        "EnableGroup": "boolean 全メンバー解放後に新規起動を再許可。終了通知中に停止したグループは当該攻撃の後始末まで不可。空文字・文字列以外は false。",
    }
    rows = [line.strip() for line in body.strip().splitlines()]
    if rows != [f'{{"Task::{name}", ScriptClientBase::Func_{name}, 1}},' for name in specs]:
        raise ValueError("Unexpected qualifiedTask registrations")
    for name, result in specs.items():
        yield dict(kind="function", table="qualifiedTask", name=name, qualifiedName=f"Task::{name}",
                   oldName=None, internal=False, argc=1, parameters=[dict(name="name", type="string", unit=None)],
                   returns=result, introducedGeneration=4, removedGeneration=None)


def dictionaries(commit):
    records, details = registrations()
    legacy, extended = [], []
    for kind, table, name, argc, _, qualified, status, _, since, _ in records:
        params = result = None
        if kind == "function":
            row = details[table, name]
            params = [parameter(v) for v in row["parameters"].split(";")] if argc else []
            result = row["result"] or None
        entry = dict(kind=kind, table=table, name=name, qualifiedName=None, oldName=None,
                     internal=status == "対象外", argc=argc if kind == "function" else None,
                     parameters=params, returns=result, introducedGeneration=None, removedGeneration=None)
        legacy.append(entry)
        extended.append(entry)
        if qualified != "-":
            extended.append(dict(entry, name=qualified.split("::")[1], qualifiedName=qualified,
                                 oldName=name, introducedGeneration=since))
    extended.extend(qualified_common())
    extended.extend(qualified_stage(details))
    extended.extend(qualified_dx(details))
    # Preserve the B1 and B2 entry order even though B3 uses the same stage table.
    attack = list(qualified_attack())
    extended.extend(e for e in attack if e["qualifiedName"] != "Attack::WaitForEffect")
    extended.extend(qualified_tasks())
    extended.extend(e for e in attack if e["qualifiedName"] == "Attack::WaitForEffect")
    return {key: dict(dictionaryVersion=2, commit=commit, generation=int(key), entries=entries)
            for key, entries in (("3", legacy), ("4", extended))}


def checked_v1(exe, commit):
    if not isinstance(commit, str) or not re.fullmatch(r"[a-f0-9]{40}", commit):
        raise ValueError("Missing source revision")
    if exe.is_symlink():
        raise ValueError("Expected a local executable, not a link")
    header = (ROOT / "source/Reforge.h").read_text("ascii")
    version = re.search(r'#define REFORGE_VERSION "([^"]+)"', header)[1]
    data, v1, manifest = read_build(exe, version, commit)
    legacy = dict(protocol=1, product="th_dnh", version=version, commit=commit, buildId=v1["buildId"],
                  options=["--script", "--player", "--workdir", "--config", "--log", "--stop-event"],
                  logVersion=1, dictionaryVersion=None, checkVersion=1)
    v1_path = exe.with_name(exe.name + ".editor.json")
    if (encode(legacy) + b"\0" not in data or v1_path.is_symlink() or
            v1_path.read_bytes() != encode(manifest)):
        raise ValueError("Cannot verify v1 capabilities and manifest")
    return data, legacy, manifest["sha256"]


def capabilities(exe, commit):
    data, v1, digest = checked_v1(exe, commit)
    caps = dict(generationQueryVersion=1, protocol=1, product="th_dnh", version=v1["version"],
                commit=commit, buildId=v1["buildId"], defaultGeneration=3, generations=[3, 4],
                dictionaryVersion=2, dictionaries=FILES)
    # A v1 record, even with the right revision, does not establish support.
    if data.count(b'{"generationQueryVersion":') != 1 or encode(caps) + b"\0" not in data:
        raise ValueError("Missing, ambiguous or incompatible generation capabilities")
    return caps, digest


def sidecars(exe, commit):
    caps, digest = capabilities(exe, commit)
    docs = dictionaries(commit)
    files = {FILES[g]: encode(doc) for g, doc in docs.items()}
    hashes = {g: hashlib.sha256(files[name]).hexdigest() for g, name in FILES.items()}
    files[MANIFEST] = encode(dict(generationManifestVersion=1, exe=exe.name, sha256=digest,
                                  capabilities=caps, dictionarySha256=hashes))
    return files


def export(exe, files, check):
    # The manifest is written last, after both dictionaries. Never replace a file.
    targets = {exe.with_name(name): raw for name, raw in files.items()}
    for path, raw in targets.items():
        if check:
            if path.is_symlink() or path.read_bytes() != raw:
                raise ValueError(f"Unexpected sidecar: {path.name}")
        elif os.path.lexists(path):
            raise FileExistsError(path)
    if not check:
        for path, raw in targets.items():
            with path.open("xb") as stream:
                stream.write(raw)


def revision():
    paths = ["source", "*.vcxproj", "build/windows/api", "build/windows/editor_*.py",
             "docs/verification/phase10/aliases.tsv"]
    if subprocess.check_output(["git", "status", "--porcelain", "--untracked-files=all", "--", *paths],
                               cwd=ROOT, timeout=30):
        raise ValueError("Commit source and dictionary changes before assigning a revision")
    return subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=ROOT, text=True, timeout=30).strip()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--check", action="store_true", help="compare all bytes without writing")
    args = parser.parse_args()
    commit = revision()
    files = sidecars(args.exe, commit)
    if commit != revision():
        raise ValueError("Source changed during export")
    export(args.exe, files, args.check)
    print(f"{commit} generation query 1, dictionaries v2 for generations 3 and 4")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, KeyError, subprocess.SubprocessError) as error:
        sys.exit(str(error))
