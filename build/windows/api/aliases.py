"""Check or rebuild the 10-B migration ledger from the v1 dictionary and native alias table."""
import argparse
from collections import Counter, defaultdict
import csv
import io
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

from dictionary import document
from inventory import HERE, ROOT, strip_comments

OUTPUT = ROOT / "docs/verification/phase10/aliases.tsv"
SOURCE = ROOT / "source/GcLib/gstd/ScriptOperations.hpp"
TABLES = {"Operations": "operations", "Client": "commonFunction",
          "Stage": "stgFunction", "Player": "stgPlayerFunction"}
# The migration ledger classifies these as operator/internal or direct-call candidates. This
# classification only governs new qualified names. Never hide a legacy entry.
OPERATORS = set("add compare concatenate divide index! index_ multiply negative not power "
                "predecessor remainder subtract successor".split())
ROW = re.compile(r'\{gstd::BuiltinTable::(\w+),\s*AliasKind::(Function|Constant),\s*'
                 r'"([^"]+)",\s*"([A-Za-z_]\w*)",\s*"([A-Za-z_]\w*)"\},', re.ASCII)


def read_aliases(source):
    blocks = re.findall(r"constexpr BuiltinAlias aliases\[\] = \{(.*?)\};", strip_comments(source), re.S)
    if len(blocks) != 1 or not blocks[0].strip():
        raise ValueError("Expected one non-empty native alias table")
    aliases = {}
    for line in blocks[0].strip().splitlines():
        row = ROW.fullmatch(line.strip())
        if not row or row[1] not in TABLES:
            raise ValueError(f"Invalid alias entry: {line}")
        key = (row[2].lower(), TABLES[row[1]], row[3])
        qualified = f"{row[4]}::{row[5]}"
        if key in aliases or qualified in aliases.values():
            raise ValueError(f"Duplicate alias or original: {key} {qualified}")
        aliases[key] = qualified
    return aliases


def classify(kind, table, name):
    if kind == "constant":
        return "内部定数" if re.fullmatch("__stg[A-Za-z]+Function__", name) else "公開定数"
    if table == "operations":
        return "内部演算候補" if name in OPERATORS else "VM名前付き関数"
    return "公開関数"


def ledger(dictionary, details, aliases):
    signatures = {}
    for row in details:
        key = (row["table"], row["name"])
        if key in signatures:
            raise ValueError(f"Duplicate signature: {key}")
        signatures[key] = len(row["parameters"].split(";")) if row["parameters"] else 0
    records = {}
    for kind in ("function", "constant"):
        for entry in dictionary[kind + "s"]:
            name, table = entry["name"], entry["table"]
            key = (kind, table, name)
            if key in records:
                raise ValueError(f"Duplicate registration: {key}")
            if kind == "function" and signatures.pop((table, name), None) != entry["argc"]:
                raise ValueError(f"Missing or inconsistent signature: {key}")
            category = classify(*key)
            state, reason = "未対応", "段階追加の候補。旧名を維持"
            if category in ("内部定数", "内部演算候補"):
                if key in aliases:
                    raise ValueError(f"Internal candidate may not be aliased: {key}")
                state, reason = "対象外", "内部登録を自動公開しない"
            elif key in aliases:
                state, reason = "対応済", "既存登録へ束縛"
            records[key] = (*key, entry.get("argc", "-"), category, aliases.get(key, "-"),
                            state, reason, 4 if key in aliases else "-",
                            "namespace-test.hpp/bindings" if key in aliases else "aliases.py")
    if signatures or aliases.keys() - records.keys():
        raise ValueError(f"Unmatched signatures or aliases: {list(signatures)}, {aliases.keys() - records.keys()}")
    return [records[key] for key in sorted(records)]


def compile_originals(records, probe):
    from examples import CONTEXT

    contexts = {**CONTEXT, "dnhFunction": "stage", "stgItemFunction": "item"}
    groups = defaultdict(list)
    for kind, table, name, argc, _, _, status, *_ in records:
        if status == "対象外":
            continue
        expression = name
        if kind == "function":
            expression += "(" + ",".join(["0"] * argc) + ")"
        lines = groups[contexts[table]]
        lines.append(f"let TestLegacy{len(lines)} = {expression};")
    prefix = [] if os.name == "nt" else ["wine"]
    for version in (None, 3, 4):
        with tempfile.TemporaryDirectory() as tmp:
            header = [f"#ScriptVersion[{version}]"] if version else []
            for context, lines in groups.items():
                event = "Initialize" if context == "event" else "Event"
                source = "\n".join([*header, f"@{event} {{", *lines, "}"])
                (Path(tmp) / f"{context}.txt").write_text(source, encoding="utf-16")
            subprocess.run([*prefix, probe.resolve(), "--registrations"], cwd=tmp, check=True, timeout=90)
            print(f"version {version or 'default'}: {sum(map(len, groups.values()))} legacy names compiled")


def registrations(write=False):
    aliases = read_aliases(SOURCE.read_text(encoding="cp932"))
    with (HERE / "details.tsv").open(encoding="utf-8", newline="") as src:
        details = list(csv.DictReader(src, delimiter="\t", quoting=csv.QUOTE_NONE))
    records = ledger(document(None), details, aliases)
    output = io.StringIO()
    writer = csv.writer(output, delimiter="\t", lineterminator="\n")
    writer.writerow("kind table oldName argc visibility qualifiedName status reason aliasSince test".split())
    writer.writerows(records)
    expected = output.getvalue().encode("utf-8")
    if write:
        OUTPUT.write_bytes(expected)
    elif OUTPUT.read_bytes().replace(b"\r\n", b"\n") != expected:
        sys.exit("Migration ledger differs from native registrations. Review before using --write.")
    return records, {(r["table"], r["name"]): r for r in details}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--write", action="store_true", help="regenerate the tracked ledger")
    mode.add_argument("--compile", type=Path, metavar="REFERENCE_TEST", help="compile legacy names without running")
    args = parser.parse_args()
    records, _ = registrations(args.write)
    statuses = Counter(row[6] for row in records)
    print(f"{len(records)} registrations, {statuses['対応済']} aliases, {dict(statuses)}")
    if args.compile:
        compile_originals(records, args.compile)


if __name__ == "__main__":
    main()
