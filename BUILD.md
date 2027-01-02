# ソースから3製品を作る

弾幕風Reforge 2.0 の Windows 11 x64 版は、Linux から GNU x64 向けにクロスコンパイルします。以下はソースを変更する開発者向けです。[実行版の導入](docs/manual/README.md)にビルド作業は要りません。

## GNU x64

Linux x86-64 で Git、Bash、Python 3.12（venv を含む）、curl を用意します。新しい Git 作業コピーを使い、対象のタグとコミットを確認します。原版の CP932 ソースは保持します。ツールと依存ソースの初回取得時に PyPI と GitHub の codeload に接続します。

リポジトリのルートで次を実行します。失敗時はログを確認し、既存の出力を混ぜず別の新規コピーで作業してください。

```bash
set -eu
rev=$(git rev-parse --verify HEAD)
[[ $rev =~ ^[0-9a-f]{40}$ ]]
dirty=$(git status --porcelain --untracked-files=all)
test -z "$dirty"
test ! -e out && test ! -L out || exit 1
python3.12 -m venv out/venv
py=out/venv/bin/python
"$py" -m pip install ziglang==0.14.1
mkdir out/zig-build
lib=$("$py" -c 'import pathlib, ziglang; print(pathlib.Path(ziglang.__file__).resolve().parent / "lib")')
ln -s "$lib" out/zig-build/ziglib
DNH_ALPHA_BUILD=1 DNH_SOURCE_COMMIT="$rev" DNH_AUDIT_CONVERSIONS=0 \
  ZIG_LIB_DIR=ziglib ZIG_GLOBAL_CACHE_DIR="$PWD/out/zig-build/cache" \
  ZIG_LOCAL_CACHE_DIR="$PWD/out/zig-build/local" \
  "$py" -B build/windows/cross.py
test "$rev" = "$(git rev-parse HEAD)"
dir=out/x64/Zig
exe="$dir/th_dnh.exe"
printf '%s\n' "$rev" > "$dir/source-commit.txt"
"$py" -B build/windows/api/dictionary.py "$dir/engine-api.json"
"$py" -B build/windows/api/dictionary.py "$dir/engine-api.json" --check
"$py" -B build/windows/editor_manifest.py "$exe"
"$py" -B build/windows/editor_generations.py "$exe"
"$py" -B build/windows/editor_diagnostics.py "$exe"
"$py" -B build/windows/editor_generations.py "$exe" --check
"$py" -B build/windows/editor_diagnostics.py "$exe" --check
sha256sum "$dir"/th_dnh.exe "$dir"/config.exe "$dir"/FileArchiver.exe \
  "$dir"/*.json "$dir"/source-commit.txt
```

[ビルド処理](build/windows/cross.py)は Zig 0.14.1 の MinGW ヘッダーとターゲット `x86_64-windows-gnu` を使います。Ogg 1.3.6、Vorbis 1.3.7、zlib 1.3.2 のソースを SHA-512 で照合し、必要な部分を静的にリンクします。`DNH_ALPHA_BUILD=1` はデバッグ情報を除き、別途必要な作品・素材のコピーを省く既存の指定です。UTF-8 変換用のコピーとコンパイルログは `out/zig-build/` にあります。

`out/x64/Zig/` で3製品、辞書と連携ファイル6点、生成元を確認します。`th_dnh.exe` と `config.exe` は x64 の D3DX9_43 を使います。書庫の作成・読込や設定の保存は別の作業フォルダーで試してください。ビルド時刻や作成元が違うとファイルのハッシュや連携情報が変わります。自分で作った実行物には、そのビルドから生成した辞書・連携ファイルだけを組み合わせてください。

この出力は開発用です。再配布を検討する場合は [利用条件](NOTICE.md)と各依存の原文を確認し、静的リンク分、Vorbis の LPC、Zig・MinGW・LLVM ランタイムの通知も実物に合わせてください。

## 任意のローカルビルド（Visual Studio）

この別構成は Windows 開発者向けです。配布用 GNU x64 との実行結果やバイナリの一致は保証されません。

Windows 11 x64 で Git、Visual Studio 2022 の C++ デスクトップ開発（v143、Windows 11 SDK）、Python 3.12、vcpkg を用意します。旧 DirectX SDK で `D3DX_SDK_VERSION 22` の `d3dx9core.h`、`dxerr9.h`、`dmusici.h` と `Lib\x64` の対応ライブラリが利用できる環境を想定しています。現在の Windows SDK だけでは不足します。この構成を用意できない場合、他の SDK を混ぜずにビルドを中止してください。SDK・ツール・ランタイムの入手と利用は各配布元の条件を確認してください。

新しい Git 作業コピーを短いパスに用意し、対象タグとコミットを確認します。ZIP のソースだけでは対象コミットを検証できません。原版のソースは CP932 です。個別の環境設定や追加のポート、既存の出力を混ぜません。`DXSDK_DIR` は SDK のディレクトリを指すようにします。依存の初回導入には通信が必要です。

VS 2022 の Developer PowerShell（x64）でルートから実行します。コマンドが失敗したとき、警告の影響が分からないときは、続行せずに原因を確認します。

```powershell
$ErrorActionPreference = 'Stop'
function Invoke-BuildStep {
    param([string]$Command, [string[]]$Arguments)
    & $Command @Arguments
    if ($LASTEXITCODE -ne 0) { throw $Command }
}
$rev = Invoke-BuildStep git @('rev-parse','HEAD')
$dirty = Invoke-BuildStep git @('status','--porcelain','--untracked-files=all')
if ($dirty -or ($rev -cnotmatch '^[0-9a-f]{40}$') -or (Test-Path out)) { throw 'Fresh checkout required' }
if (!$env:DXSDK_DIR) { throw 'DXSDK_DIR' }
foreach ($file in 'Include\dxerr9.h','Include\dmusici.h','Lib\x64\d3dx9.lib','Lib\x64\dxerr9.lib','Lib\x64\d3dxof.lib') {
    if (!(Test-Path (Join-Path $env:DXSDK_DIR $file))) { throw $file }
}
if (!(Select-String -Path "$env:DXSDK_DIR\Include\d3dx9core.h" -Pattern '^#define\s+D3DX_SDK_VERSION\s+22\s*$' -Quiet)) { throw 'D3DX SDK' }
New-Item -ItemType Directory -Path out | Out-Null
Set-Content out\source.h ('#define REFORGE_COMMIT "' + $rev + '"') -Encoding ascii
Invoke-BuildStep vcpkg @('install','--x-manifest-root=build\windows','--x-install-root=out\vcpkg_installed','--triplet=x64-windows-static')
foreach ($project in 'DnhExecutor','DnhConfig','FileArchiver') {
    Invoke-BuildStep msbuild @("$project.vcxproj",'/t:Rebuild','/p:Configuration=Release','/p:Platform=x64','/nr:false')
}
$dir = 'out\x64\Release'
$exe = "$dir\th_dnh.exe"
Set-Content "$dir\source-commit.txt" ($rev + "`n") -Encoding ascii -NoNewline
Invoke-BuildStep python @('-B','build/windows/api/dictionary.py',"$dir\engine-api.json")
Invoke-BuildStep python @('-B','build/windows/editor_manifest.py',$exe)
Invoke-BuildStep python @('-B','build/windows/editor_generations.py',$exe)
Invoke-BuildStep python @('-B','build/windows/editor_diagnostics.py',$exe)
Get-ChildItem $dir -File | Get-FileHash -Algorithm SHA256
```

`out/x64/Release` の `th_dnh.exe`、`config.exe`、`FileArchiver.exe` と、辞書・連携ファイル6点、生成元を照合します。`out/vcpkg_installed/x64-windows-static/share` にある各ライブラリの `copyright`、[ライセンスと通知](NOTICE.md)も確認します。自分でビルドしたファイルに配布版の辞書や外部ハッシュを流用しないでください。実行ファイルが変わるたびに連携ファイルを再作成します。必要ランタイムは、実際に選ばれたライブラリと通常・遅延インポートを確認して判断します。
