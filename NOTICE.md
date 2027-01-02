# 弾幕風Reforge の利用条件

原版は mkm 氏の東方弾幕風 ph3、非公式の改変版は himajin-9 名義です。原版、改変分と Reforge のアイコン3点については [NYSL 0.9982](LICENSE.txt) を参照してください。原作者による推奨や公認を意味しません。原文の C 項を保持しています。第三者の作品・素材・ロゴ等を利用する権利は各権利者に帰属します。

- `Script.hpp` は YT・mkm 両氏の冒頭の個別表示と組み込み実行ファイルの扱いを維持します。
- 原版の同梱通知、MT19937 の著作権表示・条件・免責は `licenses/license.txt` と `licenses/THIRD-PARTY-NOTICES.txt` を参照してください。素材に関する表示のあるファイルも、素材自体は収録しません。
- 静的リンクする Ogg・Vorbis・zlib は各実行用 ZIP の `licenses` に実際のビルドに対応する原文を収録します。Vorbis の [LPC の表示](licenses/vorbis-lpc.txt)も維持します。
- Windows、Visual Studio、Windows SDK、DirectX SDK、システム DLL は別途それぞれの条件が適用されます。インストーラーや SDK は収録しません。

## 実行版のランタイムと入手先

[2.0.0 の実行用 ZIP](https://github.com/himajin-9/thdnh_reforge/releases/tag/v2.0.0) の `licenses` に、依存ライブラリの原文・表示・免責を収録しています。ZIP を再配布する場合は、表示を省略せず、各ライセンスの条件を確認してください。

- `th_dnh.exe` と `config.exe` が使用する MinGW-w64 の DirectX ヘッダー由来のコードとその使用には GNU LGPL 第3版を適用しています。`DirectX-headers.txt` に著作権表示と Zig 0.14.1 の原本の取得先・照合値、`GPL-3.0.txt` と `LGPL-3.0.txt` にライセンス全文があります。
- `runtime-NOTICES.txt` と各原文には Zig、MinGW-w64、LLVM ランタイムなどの表示を、`musl-NOTICES.txt` には数学関数に関する musl と Sun の表示を収録しています。3製品ともこのファイルを保持してください。
- 3製品の対応ソースとビルド資料は [v2.0.0](https://github.com/himajin-9/thdnh_reforge/tree/v2.0.0) から取得できます。各依存の対象版は [BUILD.md](https://github.com/himajin-9/thdnh_reforge/blob/v2.0.0/BUILD.md) と実行版の各通知に記載しています。
