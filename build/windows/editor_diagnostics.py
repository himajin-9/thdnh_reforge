"""Export or check a trusted build's diagnostics sidecar without running it."""
import argparse
from pathlib import Path
import subprocess
import sys

from editor_generations import checked_v1, encode, export, revision

MANIFEST = "th_dnh.exe.diagnostics.json"


def sidecars(exe, commit):
    data, v1, digest = checked_v1(exe, commit)
    caps = dict(diagnosticVersion=2, protocol=1, product="th_dnh", version=v1["version"],
                commit=commit, buildId=v1["buildId"], logVersion=2, columnUnit="unicodeScalar",
                indexBase=1, maxCallers=8)
    if data.count(b'{"diagnosticVersion":') != 1 or encode(caps) + b"\0" not in data:
        raise ValueError("Missing, ambiguous or incompatible diagnostic capabilities")
    return {MANIFEST: encode(dict(diagnosticManifestVersion=1, exe=exe.name, sha256=digest,
                                  capabilities=caps))}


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
    print(f"{commit} diagnostics 2")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, KeyError, subprocess.SubprocessError) as error:
        sys.exit(str(error))
