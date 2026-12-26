"""Exercise failed loads before loading the normal SampleA01 texture."""
from pathlib import Path
import re
import shutil
import sys
import struct

if sys.argv[1] == "--verify":
    folder = Path(sys.argv[2])
    log = (folder / "th_dnh.log").read_text(encoding="utf-16")
    lines = [line[24:] for line in log.splitlines() if re.match(r"^\d{4}/", line)]
    begin = lines.index("conversions") + 1
    numbers = ["-123456.000000", "4294967297.000000", "-12.500000", "123.125000"]
    expected = ["[42.125000,-42,12345,42.125000,42.125,42.125]", "[-1234.000000,42.125000]",
                *numbers, *numbers, "48.000000", "256.000000", "512.000000", "error format",
                "4294967297", "-4294967297", "4294967297.000000", "004294967297", "-12", "error format"]
    actual = lines[begin:lines.index("conversions end")]
    assert actual == expected, actual
    start = lines.index("missing.png")
    results = [s for s in lines[start:lines.index("texture end")] if s in (
        "true", "false", "[0.000000,0.000000]", "[256.000000,64.000000]")]
    assert results == ["false", "[0.000000,0.000000]"] * 3 + ["false", "true", "[256.000000,64.000000]"], results
    startup = (folder / "th_dnh.exe.startup.log").read_text()
    assert "stage frame 180" in startup and "exception=" not in startup and startup.endswith("exit\n")
    print("Numeric conversions, binary inputs and texture recovery passed")
    sys.exit(0)

src, root = map(Path, sys.argv[1:])
sample = root / "script/sample"
sample.mkdir(parents=True)
for directory in ("resource", "script/player", "script/default_system"):
    shutil.copytree(src / directory, root / directory)
shutil.copy(src / "th_dnh.exe", root)
shutil.copy(src / "script/sample/ExRumia.png", sample)
(sample / "broken.png").write_bytes(b"invalid image")
(sample / "empty.png").touch()
(sample / "numbers.bin").write_bytes(b"".join(
    struct.pack(order + "iqfd", -123456, 4294967297, -12.5, 123.125) for order in "<>"))
config = bytearray((src / "config.dat").read_bytes())
key = b"bLogFile" + (1).to_bytes(4, "little")
config[config.index(key)+len(key)] = 1
(root / "config.dat").write_bytes(config)
code = (src / "script/sample/SampleA01.txt").read_text(encoding="utf-16")
marker = "ObjPrim_SetTexture(objEnemy, imgExRumia);"
assert marker in code
code = code.replace(marker, """
    let n = 42.125;
    WriteLog("conversions");
    WriteLog([ToString(n), IntToString(-42), itoa(12345), rtoa(n), rtos("000.000", n), vtos("6.3f", n)]);
    WriteLog([atoi("-1234"), ator("42.125")]);
    let file = ObjFile_Create(OBJ_FILE_BINARY);
    if(ObjFile_Open(file, GetCurrentScriptDirectory() ~ "numbers.bin")) {
        loop(2) {
            WriteLog(ObjFileB_ReadInteger(file));
            WriteLog(ObjFileB_ReadLong(file));
            WriteLog(ObjFileB_ReadFloat(file));
            WriteLog(ObjFileB_ReadDouble(file));
            ObjFileB_SetByteOrder(file, ENDIAN_BIG);
        }
        WriteLog(ObjFileB_GetPointer(file));
    }
    Obj_Delete(file);
    WriteLog(length(vtos("256d", 7)));
    WriteLog(length(vtos("512d", 7)));
    WriteLog(vtos("2x3d", 7));
    let big = 4294967297;
    WriteLog(itoa(big));
    WriteLog(IntToString(-big));
    WriteLog(atoi("4294967297"));
    WriteLog(vtos("012d", big));
    WriteLog(itoa(-12.75));
    WriteLog(itoa(9223372036854775808));
    WriteLog("conversions end");
    let cases = ["missing.png","broken.png","empty.png"];
    ascent(i in 0..3) {
        let path = GetCurrentScriptDirectory() ~ cases[i];
        WriteLog(cases[i]);
        WriteLog(LoadTexture(path));
        WriteLog([GetTextureWidth(path), GetTextureHeight(path)]);
        ObjPrim_SetTexture(objEnemy, path);
        ObjSprite2D_SetSourceRect(objEnemy, 0, 0, 32, 32);
        ObjSprite2D_SetDestCenter(objEnemy);
    }
    let missing = GetCurrentScriptDirectory() ~ "missing.png";
    LoadTextureInLoadThread(missing);
    ObjPrim_SetTexture(objEnemy, missing);
    ObjPrim_SetVertexUVT(objEnemy, 0, 1, 1);
    ObjSprite2D_SetSourceRect(objEnemy, 0, 0, 32, 32);
    ObjSprite2D_SetDestCenter(objEnemy);
    WriteLog(LoadTexture(missing));
    WriteLog("valid");
    LoadTextureInLoadThread(imgExRumia);
    WriteLog(LoadTexture(imgExRumia));
    WriteLog([GetTextureWidth(imgExRumia), GetTextureHeight(imgExRumia)]);
    WriteLog("texture end");
    """ + marker)
(sample / "SampleA01.txt").write_text(code, encoding="utf-16")
