"""Local Reforge preflight and gated packaging. Never publishes anything."""
import argparse
from datetime import datetime, timezone
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tarfile
from tempfile import TemporaryDirectory
from zipfile import ZIP_DEFLATED, ZipFile

import ziglang
from alpha_notices import runtime_notices
from cross import PACKAGES
from editor_manifest import generate
from reforge import ROOT, TOOLS, VERSION, verify

BLOCKERS = ()  # Local packaging only. Publication requires separate approval.
DOCS = ('README.txt', 'CHANGELOG.txt', 'KNOWN-ISSUES.txt', 'TEST-GUIDE.txt')
NOTICE_DOCS = ('LICENSE-NYSL.txt', 'THIRD-PARTY-NOTICES.txt')
LIBS = ('libogg-LICENSE.txt', 'libvorbis-LICENSE.txt', 'zlib-LICENSE.txt')
ZIG_LICENSES = {
    'zig-LICENSE.txt': 'LICENSE', 'mingw-COPYING.txt': 'lib/libc/mingw/COPYING',
    'libcxx-LICENSE.txt': 'lib/libcxx/LICENSE.TXT',
    'libcxxabi-LICENSE.txt': 'lib/libcxxabi/LICENSE.TXT',
    'libunwind-LICENSE.txt': 'lib/libunwind/LICENSE.TXT',
}
NOTICES = (*NOTICE_DOCS, *LIBS, *ZIG_LICENSES, 'license.txt', 'runtime-NOTICES.txt')
ALLOWED = frozenset((*TOOLS, *DOCS, *(f'licenses/{name}' for name in NOTICES), 'original-readme.txt',
                     'th_dnh.exe.editor.json', 'profile-play-report.py', 'source-commit.txt', 'RELEASE-NOTES.txt'))
STEM = f'Danmakufu-Reforge-{VERSION}-win64'


def git(*args):
    return subprocess.check_output(['git', *args], cwd=ROOT, text=True).strip()


def build(root, sha):
    # Only tracked build inputs, never an existing runtime or its object files.
    archive = root / 'inputs.tar'
    subprocess.run(['git', 'archive', '-o', archive, sha, 'source', '*.vcxproj',
                    'build/windows/cross.py', 'build/windows/profile-play-report.py',
                    'docs/alpha', 'bin_th_dnh/license.txt', 'bin_th_dnh/readme.txt'],
                   cwd=ROOT, check=True)
    with tarfile.open(archive) as src:
        src.extractall(root, filter='data')
    work = root / 'out/zig-build'
    work.mkdir(parents=True)
    # Zig records library paths in diagnostics even with debug information stripped.
    (work / 'ziglib').symlink_to(Path(ziglang.__file__).parent / 'lib', target_is_directory=True)
    for name in PACKAGES:
        cached = ROOT / f'out/zig-build/{name}.tar.gz'
        if cached.is_file():
            shutil.copyfile(cached, work / cached.name)  # cross.py checks SHA-512
    env = dict(os.environ, DNH_ALPHA_BUILD='1', DNH_SOURCE_COMMIT=sha, ZIG_LIB_DIR='ziglib', ZIG_GLOBAL_CACHE_DIR=str(work / 'cache'),
               ZIG_LOCAL_CACHE_DIR=str(work / 'local'), DNH_AUDIT_CONVERSIONS='0')
    subprocess.run([sys.executable, '-B', 'build/windows/cross.py'], cwd=root, env=env, check=True)


def collect(root, sha):
    runtime = root / 'out/x64/Zig'
    files = {name: (runtime / name).read_bytes() for name in (*TOOLS, *LIBS)}
    for name in TOOLS:
        verify(name, files[name])
        lower = files[name].lower()
        for path in ('/workspace/', '/home/', '/tmp/', '/Users/', '\\Users\\', '.pdb',
                     str(root), str(Path.home()), str(Path(ziglang.__file__).parent)):
            if any(path.lower().encode(enc) in lower for enc in ('utf-8', 'utf-16le')):
                raise ValueError(f'{name}: possible local path or debug reference')
    files.update({name: (root / 'docs/alpha' / name).read_bytes() for name in (*DOCS, *NOTICE_DOCS)})
    files.update({name: (Path(ziglang.__file__).parent / path).read_bytes()
                  for name, path in ZIG_LICENSES.items()})
    files['runtime-NOTICES.txt'] = runtime_notices(root / 'out/zig-build')
    files['license.txt'] = (root / 'bin_th_dnh/license.txt').read_bytes()
    for name in NOTICES:
        files[f'licenses/{name}'] = files.pop(name)
    files['original-readme.txt'] = (root / 'bin_th_dnh/readme.txt').read_bytes()
    files['profile-play-report.py'] = (root / 'build/windows/profile-play-report.py').read_bytes()
    files['th_dnh.exe.editor.json'] = generate(runtime / 'th_dnh.exe', VERSION, sha).read_bytes()
    files['source-commit.txt'] = (sha + '\n').encode()
    date = datetime.now(timezone.utc).date()
    files['RELEASE-NOTES.txt'] = (
        f'弾幕風Reforge {VERSION} / himajin-9 / 1.0 系初の一般配布予定版\n{sha}\n'
        f'作成日 {date} UTC / Linux x64 / Zig 0.14.1 / Windows x64 / 未署名 / 配布日未定\n'
        '標準素材は別途必要です。README.txt と KNOWN-ISSUES.txt を確認してください。\n'
    ).encode()
    if files.keys() != ALLOWED or not all(files.values()):
        raise ValueError('Incomplete candidate inputs')
    return files


def check_zip(path, files):
    with ZipFile(path) as z:
        if sorted(z.namelist()) != sorted(ALLOWED) or z.testzip():
            raise ValueError('Unexpected, duplicate or damaged ZIP entries')
        for name in ALLOWED:
            if z.read(name) != files[name]:
                raise ValueError(f'Mismatch: {name}')


def package(destination, files):
    if BLOCKERS:
        raise ValueError('Approval pending: ' + ', '.join(BLOCKERS))
    if files.keys() != ALLOWED or b'Reforge' not in files['RELEASE-NOTES.txt']:
        raise ValueError('Unapproved inputs')
    destination.mkdir(parents=True, exist_ok=False)
    path = destination / (STEM + '.zip')
    with ZipFile(path, 'x', compression=ZIP_DEFLATED) as z:
        for name in sorted(ALLOWED):
            z.writestr(name, files[name])
    check_zip(path, files)
    for name in ('source-commit.txt', 'RELEASE-NOTES.txt'):
        (destination / name).write_bytes(files[name])
    dictionary = destination / 'engine-api.json'
    command = [sys.executable, '-B', ROOT / 'build/windows/api/dictionary.py', dictionary]
    subprocess.run(command, check=True)
    subprocess.run([*command, '--check'], check=True)
    if files['source-commit.txt'] != (git('rev-parse', 'HEAD') + '\n').encode():
        raise ValueError('Source changed while generating dictionary')
    with ZipFile(path) as archive:
        archive.extractall(destination / 'expanded')
    with (destination / 'SHA256SUMS').open('x', encoding='ascii') as sums:
        for item in [path, dictionary, destination / 'source-commit.txt', destination / 'RELEASE-NOTES.txt',
                     *(destination / 'expanded' / name for name in sorted(files))]:
            digest = hashlib.sha256(item.read_bytes()).hexdigest()
            print(digest, item.relative_to(destination).as_posix(), sep='  ', file=sums)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--package', metavar='FULL_SHA', help='local only, requires exact HEAD')
    args = parser.parse_args()
    if args.package is not None and args.package != git('rev-parse', 'HEAD'):
        parser.error('Packaging requires the full HEAD revision')
    if args.package and BLOCKERS:
        parser.error('Packaging blocked: ' + ', '.join(BLOCKERS))
    if git('status', '--porcelain'):
        parser.error('Use a clean checkout')
    if subprocess.check_output([sys.executable, '-m', 'ziglang', 'version']).strip() != b'0.14.1':
        parser.error('Zig 0.14.1 required')
    sha = git('rev-parse', 'HEAD')
    with TemporaryDirectory() as temp:
        root = Path(temp)
        build(root, sha)
        files = collect(root, sha)
        if git('rev-parse', 'HEAD') != sha or git('status', '--porcelain'):
            parser.error('Checkout changed during build')
        print(STEM, sha)
        for name, data in sorted(files.items()):
            print(hashlib.sha256(data).hexdigest(), name)
        if args.package:
            package(ROOT / 'out/alpha' / STEM, files)
        else:
            print('No ZIP generated.')


if __name__ == '__main__':
    main()
