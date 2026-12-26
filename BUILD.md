# Linux x64 から Windows x64 向けに生成する

Git、curl、Python 3.12、ziglang 0.14.1、pefile 2024.8.26 が必要です。Git のクリーンなチェックアウトで実行してください。Zig 付属の MinGW ヘッダーとインポートライブラリを使用します。MSVC、旧 DirectX SDK を使う構成は対象外です。vcxproj は Zig 用の入力一覧に縮小されています。

```sh
python3.12 -m venv ../reforge-venv
. ../reforge-venv/bin/activate
python -m pip install ziglang==0.14.1 pefile==2024.8.26
python -B build/windows/alpha.py --package "$(git rev-parse HEAD)"
d=out/alpha/Danmakufu-Reforge-1.0.0-win64
python -B build/windows/api/dictionary.py "$d/engine-api.json" --check
python -B build/windows/reforge.py "$d/expanded"
(cd "$d" && sha256sum -c SHA256SUMS)
```

初回は codeload.github.com から madler/zlib 1.3.2、xiph/ogg 1.3.6、xiph/vorbis 1.3.7 のソースを取得します。build/windows/cross.py の SHA-512 を照合します。検証済みの同名 tar.gz を out/zig-build に置くこともできます。配布先への送信はありません。既存の出力は上書きしません。ZIP を受け取った場合は expanded/ に展開し、別添4点と ZIP を親に置いて同じ照合を行います。

元の開発ソース識別子は 4941a353243830f9a03a8cb8ae81a416bef861dc。実行ファイルの照会、ログ、辞書と source-commit.txt はこの公開用ツリーをビルドした Git コミットを示します。隣接情報はその実行ファイルの SHA-256 と buildId に対応します。時刻等で値が変わるため、再ビルド時は一式を再生成してください。
