"""Extract the extra notices from the exact source files used in the Zig build."""
from pathlib import Path

import ziglang

MINGW = Path(ziglang.__file__).parent / 'lib/libc/mingw'
GDTOA = ('dmisc.c g__fmt.c gethex.c gmisc.c hd_init.c hexnan.c misc.c smisc.c '
         'strtodg.c strtopx.c sum.c gdtoa.h gdtoaimp.h').split()
DIRECTX = ('dinput_joy.c', 'dinput_kbd.c', 'dinput_mouse.c', 'dinput_private.h', 'dxguid.c')


def leading_notice(path, marker):
    text = path.read_bytes()
    head, end, _ = text.partition(b'*/')
    if not head.startswith(b'/*') or not end or marker not in head:
        raise ValueError(f'Review notice in {path.name}')
    return head + end


def runtime_notices(work):
    notices = {}
    for directory, files, marker in (
        ('gdtoa', GDTOA, b'Lucent Technologies'),
        ('math', ('powil.c', 'x86/logl.c', 'x86/powl.c'), b'Zope Public License'),
        ('libsrc', DIRECTX, b'Filip Navara'),
    ):
        for name in files:
            rel = directory + '/' + name
            text = leading_notice(MINGW / rel, marker)
            notices.setdefault(text, []).append('mingw-w64/' + rel)
    # The LPC file requires both copyright notices, including the preserved one.
    path = 'vorbis-1.3.7/lib/lpc.c'
    header, end, _ = (work / path).read_bytes().partition(b'#include')
    if not end or b'Xiph.Org Foundation' not in header or b'Berlin, 28.11.1994' not in header:
        raise ValueError('Review libvorbis LPC notices')
    notices[header.rstrip()] = [path]
    return b''.join((', '.join(names) + '\n').encode() + text + b'\n\n'
                    for text, names in notices.items())
