"""Generate protocol v1 metadata offline for the final, trusted local build."""
import hashlib
import json
from pathlib import Path
import re
import struct
import sys
import tempfile


def read_build(exe, version=None, commit=None):
    data = exe.read_bytes()
    if exe.name != "th_dnh.exe" or len(data) < 64 or data[:2] != b"MZ":
        raise ValueError("Expected th_dnh.exe")
    offset, = struct.unpack_from("<I", data, 60)
    if offset + 94 > len(data) or struct.unpack_from("<4sH18xH66xH", data, offset) != (
            b"PE\0\0", 0x8664, 0x20B, 2):
        raise ValueError("Expected AMD64 GUI executable")
    # Never launch a candidate to decide whether it supports the query.
    records = re.findall(rb'\{"protocol":1,"product":"th_dnh",[^\x00\r\n]{1,4096}\}\n\x00', data)
    if len(records) != 1:
        raise ValueError("Missing or ambiguous editor capabilities")
    record = json.loads(records[0][:-1])
    if version is not None and version != record.get("version"):
        raise ValueError("Unexpected product version")
    if commit is not None and commit != record.get("commit"):
        raise ValueError("Unexpected source revision")
    build = record["buildId"]
    if not isinstance(build, str) or not re.fullmatch(r"win11-x64-[ -~]{1,128}", build):
        raise ValueError("Invalid build ID")
    info = dict(manifestVersion=1, exe=exe.name, sha256=hashlib.sha256(data).hexdigest(),
                buildId=build, protocol=record["protocol"])
    return data, record, info


def generate(exe, version=None, commit=None):
    _, _, info = read_build(exe, version, commit)
    target = exe.with_name(exe.name + ".editor.json")
    with tempfile.TemporaryDirectory(dir=exe.parent) as tmp:
        dest = Path(tmp) / target.name
        dest.write_bytes((json.dumps(info, separators=(",", ":")) + "\n").encode("utf-8"))
        dest.replace(target)
    return target


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit("usage: editor_manifest.py path/to/th_dnh.exe")
    print(generate(Path(sys.argv[1])))
