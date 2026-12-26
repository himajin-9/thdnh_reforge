"""Inspect a Reforge build with pefile 2024.8.26. No execution required."""
from pathlib import Path
import re
import hashlib
import struct
import sys

import pefile

ROOT = Path(__file__).resolve().parents[2]
HEADER = (ROOT / 'source/Reforge.h').read_text('ascii')
VERSION = re.search(r'#define REFORGE_VERSION "(\d+\.\d+\.\d+)"', HEADER)[1]
NUMBERS = tuple(map(int, re.findall(r'\d+', VERSION))) + (0,)
PRODUCT = '弾幕風Reforge'
TOOLS = {'th_dnh.exe': 'Executor', 'config.exe': 'Config',
         'DnhViewer.exe': 'Viewer', 'FileArchiver.exe': 'FileArchiver'}


# Approved Reforge inputs. Reject additional groups, extra languages and
# unreferenced images as well as an icon belonging to another tool.
ICON_HASHES = {
    'Reforge': 'a7ff480d0934a44b998485a34b6c67b43f07abfc8267ff4365eb15921e185511',
    'Config': '98e26bccfab38887bd11ea9cdefef1a57da3d97b017c335bcadcbc7e98f7f7a1',
    'Viewer': '6243d0f16e0a507dba03e0762627609ad541d47cdbacf1b3960d34e4f470fe06',
    'FileArchiver': 'd2bfaeab017a09fe26d4b9134394c8a846a2fc759a1b10a2823f4096037de21e',
}


def verify_icon(name, pe):
    icon = 'Reforge' if name == 'th_dnh.exe' else TOOLS[name]
    ico = (ROOT / 'source/icons' / (icon + '.ico')).read_bytes()
    if hashlib.sha256(ico).hexdigest() != ICON_HASHES[icon]:
        raise ValueError(f'{name}: unapproved ICO input')

    def resources(kind):
        table, = [entry for entry in pe.DIRECTORY_ENTRY_RESOURCE.entries if entry.id == kind]
        result = {}
        for entry in table.directory.entries:
            lang, = entry.directory.entries
            data = lang.data.struct
            if entry.id is None or entry.id in result:
                raise ValueError(f'{name}: unexpected icon resource ID')
            result[entry.id] = pe.get_data(data.OffsetToData, data.Size)
        return result

    groups = resources(14)
    images = resources(3)
    if set(groups) != {201} or len(images) != 7:
        raise ValueError(f'{name}: unexpected icon resources')
    group = groups[201]
    if len(group) != 6 + 14 * 7 or group[:6] != ico[:6]:
        raise ValueError(f'{name}: unexpected group header')
    sizes = set()
    for i in range(7):
        src = 6 + 16 * i
        dst = 6 + 14 * i
        size, offset = struct.unpack_from('<II', ico, src + 8)
        index, = struct.unpack_from('<H', group, dst + 12)
        if (group[dst:dst+12] != ico[src:src+12] or
                images.pop(index, None) != ico[offset:offset+size]):
            raise ValueError(f'{name}: wrong icon image {i}')
        if ico[src] == ico[src+1]:
            sizes.add(ico[src] or 256)
    if sizes != {16, 24, 32, 48, 64, 128, 256}:
        raise ValueError(f'{name}: unexpected icon sizes')


def verify(name, data):
    with pefile.PE(data=data, fast_load=True) as pe:
        pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_RESOURCE']])
        if (pe.FILE_HEADER.Machine, pe.OPTIONAL_HEADER.Magic, pe.OPTIONAL_HEADER.Subsystem) != (0x8664, 0x20b, 2):
            raise ValueError(f'{name}: not an AMD64 GUI application')
        if pe.OPTIONAL_HEADER.DATA_DIRECTORY[4].Size:
            raise ValueError(f'{name}: unexpected certificate table in unsigned build')
        verify_icon(name, pe)
        fixed, = pe.VS_FIXEDFILEINFO
        major, minor, patch, revision = NUMBERS
        expected = (major << 16 | minor, patch << 16 | revision)
        if (fixed.FileVersionMS, fixed.FileVersionLS) != expected or (
                fixed.ProductVersionMS, fixed.ProductVersionLS) != expected or fixed.FileFlags != 0:
            raise ValueError(f'{name}: unexpected fixed version')
        info, = pe.FileInfo
        table, = [t for entry in info if entry.Key == b'StringFileInfo' for t in entry.StringTable]
        fields = {k.decode(): v.decode() for k, v in table.entries.items()}
        for key, value in dict(CompanyName='himajin-9', ProductName=PRODUCT, OriginalFilename=name,
                               FileDescription=f'{PRODUCT} {TOOLS[name]}', FileVersion=VERSION,
                               ProductVersion=VERSION).items():
            if fields.get(key) != value:
                raise ValueError(f'{name}: unexpected {key}')


if __name__ == '__main__':
    for name in TOOLS:
        verify(name, (Path(sys.argv[1]) / name).read_bytes())
        print(name, PRODUCT, VERSION, 'AMD64 GUI, unsigned, verified 7 icon sizes')
