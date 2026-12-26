"""Generate an isolated SampleA01 scene and verify observable API results."""
import argparse
from pathlib import Path
import re
import struct
import subprocess
import sys

from inventory import HERE, inventory

BASE = HERE.parent / 'texture-scene.py'
BASE_TESTS = """ToString IntToString itoa rtoa rtos vtos atoi ator WriteLog length
ObjFile_Create ObjFile_Open ObjFileB_ReadInteger ObjFileB_ReadLong ObjFileB_ReadFloat
ObjFileB_ReadDouble ObjFileB_SetByteOrder ObjFileB_GetPointer LoadTexture
GetTextureWidth GetTextureHeight GetCurrentScriptDirectory""".split()


def display(x):
    if isinstance(x, list):
        return '[' + ','.join(map(display, x)) + ']'
    if isinstance(x, bool):
        return str(x).lower()
    return x if isinstance(x, str) else f'{x:.6f}'


def cases():
    yield 'let sh = ObjShader_Create();', 'Obj_GetType(sh) == OBJ_SHADER', True
    for expr, expected in [
        ('min(-3,5)', -3), ('max(-3,5)', 5), ('log(1)', 0), ('log10(100)', 2),
        ('sin(30)', .5), ('cos(60)', .5), ('tan(45)', 1), ('asin(0.5)', 30),
        ('acos(0.5)', 60), ('atan(1)', 45), ('atan2(1,-1)', 135), ('rand(7,7)', 7),
        ('round(1.75)', 2), ('trunc(-1.75)', -1), ('truncate(1.75)', 1),
        ('ceil(-1.75)', -1), ('floor(-1.75)', -2), ('absolute(-2.5)', 2.5),
        ('TrimString("  日本語  ")', '日本語'), ('SplitString("春,夏,秋",",")', '[春,夏,秋]'),
        ('GetMainScriptDirectory() == GetCurrentScriptDirectory()', True),
        ('GetFileDirectory(imgExRumia) == GetCurrentScriptDirectory()', True),
        ('GetScreenWidth()', 640), ('GetScreenHeight()', 480), ('IsReplay()', False),
    ]:
        yield '', expr, expected
    yield 'CreateCommonDataArea("api");', 'IsCommonDataAreaExists("api")', True
    yield 'SetAreaCommonData("api","k",4294967297);', 'GetAreaCommonData("api","k",0)', 4294967297
    yield 'CopyCommonDataArea("copy","api");', 'GetAreaCommonData("copy","k",0)', 4294967297
    yield 'DeleteAreaCommonData("api","k");', 'GetAreaCommonData("api","k",-7)', -7
    yield 'ClearAreaCommonData("copy");', 'length(GetCommonDataValueKeyList("copy"))', 0
    yield 'SetDefaultCommonDataArea("api"); SetCommonData("k","値");', 'GetAreaCommonData("api","k","")', '値'
    yield 'DeleteCommonData("k");', 'GetCommonData("k",5)', 5
    yield 'SetCommonData("k",9); ClearCommonData();', 'GetCommonData("k",-1)', -1
    yield 'let bf = ObjFile_Create(OBJ_FILE_BINARY);', 'ObjFile_Open(bf,GetCurrentScriptDirectory() ~ "api.bin")', True
    yield '', 'ObjFile_GetSize(bf)', 4
    yield '', 'ObjFileB_ReadBoolean(bf)', True
    yield '', 'ObjFileB_ReadByte(bf)', 123
    yield '', 'ObjFileB_ReadShort(bf)', -1234
    yield 'ObjFileB_Seek(bf,1);', 'ObjFileB_GetPointer(bf)', 1
    yield 'let ob = ObjPrim_Create(OBJ_PRIMITIVE_2D);', 'Obj_GetType(ob) == OBJ_PRIMITIVE_2D', True
    yield 'Obj_SetVisible(ob,false);', 'Obj_IsVisible(ob)', False
    yield 'Obj_SetValue(ob,"k",4294967297);', 'Obj_GetValue(ob,"k")', 4294967297
    yield '', 'Obj_IsValueExists(ob,"k")', True
    yield 'Obj_DeleteValue(ob,"k");', 'Obj_GetValueD(ob,"k",-2)', -2
    yield 'ObjPrim_SetVertexCount(ob,3);', 'ObjPrim_GetVertexCount(ob)', 3
    yield 'ObjPrim_SetVertexPosition(ob,1,7,8,9);', 'ObjPrim_GetVertexPosition(ob,1)', [7,8,0]
    yield 'ObjRender_SetBlendType(ob,BLEND_ADD_RGB);', 'ObjRender_GetBlendType(ob) == BLEND_ADD_RGB', True
    yield 'let tx = ObjText_Create(); ObjText_SetText(tx,"春abc");', 'ObjText_GetTextLength(tx)', 5
    yield 'let bullet = ObjShot_Create(OBJ_SHOT);', 'Obj_GetType(bullet) == OBJ_SHOT', True
    yield 'let laser = ObjShot_Create(OBJ_STRAIGHT_LASER);', 'Obj_GetType(laser) == OBJ_STRAIGHT_LASER', True
    for prefix, obj, pairs in [
        ('Obj_', 'ob,', [('RenderPriorityI', 17)]),
        ('ObjRender_', 'ob,', [(kind + axis, i + 2.5) for kind in ('','Angle','Scale')
                               for i, axis in enumerate('XYZ')]),
        ('ObjMove_', 'bullet,', [('X',37),('Y',52),('Speed',3.5),('Angle',45)]),
        ('ObjShot_', 'bullet,', [('Delay',13),('Damage',5),('Penetration',7)]),
        ('ObjLaser_', 'laser,', [('Length',150),('RenderWidth',24)]),
        ('ObjStLaser_', 'laser,', [('Angle',25)]),
        ('', '', [('Camera' + k, i+11) for i,k in enumerate(
            ('FocusX','FocusY','FocusZ','Radius','AzimuthAngle','ElevationAngle','Yaw','Pitch','Roll'))]),
        ('', '', [('2DCameraAngleZ',32),('2DCameraRatio',2),('2DCameraRatioX',3),('2DCameraRatioY',4)]),
        ('', '', [('Player' + k, v) for k,v in [
            ('Life',7),('Spell',6),('Power',3),('InvincibilityFrame',75),('DownStateFrame',43),
            ('RebirthFrame',12),('Speed',[6,2]),('Clip',[1,2,370,400])]]),
    ]:
        for key, val in pairs:
            args = ','.join(map(str,val)) if isinstance(val,list) else val
            yield f'{prefix}Set{key}({obj}{args});', f'{prefix}Get{key}({obj.rstrip(",")})', val
    for prefix, obj, setter, field, axes in [
        ('ObjRender_', 'ob,', 'Position','','XYZ'), ('ObjRender_', 'ob,','AngleXYZ','Angle','XYZ'),
        ('ObjRender_', 'ob,','ScaleXYZ','Scale','XYZ'), ('ObjMove_', 'bullet,','Position','','XY'),
        ('','','CameraFocusXYZ','CameraFocus','XYZ')
    ]:
        vals = [10,20,30][:len(axes)]
        getters = ','.join(f'{prefix}Get{field}{a}({obj.rstrip(",")})' for a in axes)
        yield f'{prefix}Set{setter}({obj}{",".join(map(str,vals))});', f'[{getters}]', vals
    # Historical getter returns the half-width used for collision checks.
    yield 'ObjLaser_SetIntersectionWidth(laser,14);', 'ObjLaser_GetIntersectionWidth(laser)', 7
    yield 'let tf = ObjFile_Create(OBJ_FILE_TEXT); ObjFileT_AddLine(tf,"red,blue");', 'ObjFileT_GetLineCount(tf)', 1
    yield '', 'ObjFileT_GetLineText(tf,1)', 'red,blue'
    yield '', 'ObjFileT_GetLineText(tf,0)', ''
    yield '', 'ObjFileT_SplitLineText(tf,1,",")', '[red,blue]'
    yield 'ObjFileT_AddLine(tf,"a,b,c");', 'ObjFileT_SplitLineText(tf,2,",")', '[a,b,c]'
    yield 'ObjFileT_ClearLine(tf);', 'ObjFileT_GetLineCount(tf)', 0
    yield 'let mesh = ObjPrim_Create(OBJ_PRIMITIVE_3D); ObjPrim_SetVertexCount(mesh,3); ObjPrim_SetVertexPosition(mesh,1,7,8,9);', 'ObjPrim_GetVertexPosition(mesh,1)', [7,8,9]
    yield 'ObjShot_SetSpellResist(bullet,true);', 'ObjShot_IsSpellResist(bullet)', True
    for key in ('Score','Graze','Point'):
        yield f'let old{key}=Get{key}(); Add{key}(123);', f'Get{key}()-old{key}', 123
    yield '', 'GetAllEnemyID() == [objEnemy]', True
    yield '', 'GetShotCount(TARGET_ENEMY)', 0
    yield 'let testShot = CreateShotA1(100,100,3,90,DS_BALL_S_RED,30);', 'GetShotCount(TARGET_ENEMY)', 1
    yield '', 'GetShotCount(TARGET_PLAYER)', 0
    yield '', 'ObjShot_GetImageID(testShot) == DS_BALL_S_RED', True
    yield '', 'GetStgFrameWidth()', 384
    yield '', 'GetStgFrameHeight()', 448
    yield 'Obj_Delete(ob);', 'Obj_IsDeleted(ob)', True


def suite():
    code, expected = [], []
    covered = set(BASE_TESTS)
    for i, (setup, expr, result) in enumerate(cases()):
        covered.update(re.findall(r'\b(\w+)\(', setup + expr))
        tag = f'API|{i}|'
        code.append(f'{setup} WriteLog("{tag}" ~ ToString({expr}));')
        expected.append(tag + display(result))
    return '\n'.join(code), expected, covered


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('folder', type=Path)
    parser.add_argument('--prepare', type=Path, metavar='RUNTIME')
    args = parser.parse_args()
    code, expected, covered = suite()
    funcs = inventory()
    if covered - funcs.keys():
        raise ValueError(covered - funcs.keys())
    if args.prepare:
        subprocess.run([sys.executable, BASE, args.prepare, args.folder], check=True)
        sample = args.folder / 'script/sample'
        (sample / 'api.bin').write_bytes(struct.pack('<?Bh', True, 123, -1234))
        script = sample / 'SampleA01.txt'
        src = script.read_text(encoding='utf-16')
        marker = 'ObjSprite2D_SetDestCenter(objEnemy);'
        pos = src.rindex(marker) + len(marker)
        script.write_text(src[:pos] + '\n' + code + '\n' + src[pos:], encoding='utf-16')
        return
    subprocess.run([sys.executable, BASE, '--verify', args.folder], check=True)
    lines = (args.folder / 'th_dnh.log').read_text(encoding='utf-16').splitlines()
    actual = [s[24:] for s in lines if s[24:].startswith('API|')]
    if actual != expected:
        from difflib import unified_diff
        sys.exit('\n'.join(unified_diff(expected, actual, n=0)))
    for vm in (False, True):
        names = {k for k,v in funcs.items() if (v[0] == 'operations') == vm}
        print('VM' if vm else 'API', len(names & covered), '/', len(names))


if __name__ == '__main__':
    main()
