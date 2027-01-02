# 弾幕風Reforge 2.0

Windows 11 x64 用の東方弾幕風 ph3 非公式改変版です。原版作者は mkm 氏、改変名義は himajin-9 です。原作者による公式版・公認版ではありません。

## 作品を遊ぶ・作る

1. [2.0.0 の配布ページ](https://github.com/himajin-9/thdnh_reforge/releases/tag/v2.0.0)から `Danmakufu-Reforge-2.0.0-win64-GNU.zip` と `SHA256SUMS` を取得します。`Source code` は開発用です。旧版をお使いの方は、先に[作品と設定を退避](docs/manual/migration.md)してください。
2. [導入手順](docs/manual/README.md)に沿ってファイルを照合し、空のフォルダーに展開します。作品、標準素材、必要な DirectX の追加コンポーネントは別途用意します。標準素材はご自身が利用できる ph3 のコピーから用意してください。
3. `config.exe` で設定を保存し、`th_dnh.exe` で原稿と自機を選びます。`FileArchiver.exe` で自作ファイルをアーカイブにまとめられます。

**この3製品は未署名です。** 照合が一致しない場合や、Windows または保護ソフトが警告・起動拒否した場合は中止してください。保護設定を変えたり、例外に登録したりしないでください。

## 旧作を維持しながら世代4を試す

世代の指定を省くと従来の世代3で読み込みます。作品のコピーでルート原稿に `#ScriptVersion[4]` を指定すると、新しい関数や構文を使えます。[対応エディタ](https://github.com/himajin-9/thdnh_script_editor/releases)は別配布です。本体の検査・実行には Windows 版を選び、[本体連携の手順](docs/manual/README.md#エディタと組み合わせる)を確認してください。

- [移行と旧版への復旧](docs/manual/migration.md) · [機能別スクリプトリファレンス](docs/reference/by-category/README.md) · [世代別の関数・定数](docs/reference/README.md) · [起動後の確認](TEST-GUIDE.md)
- [変更履歴](CHANGELOG.md) · [既知の制約](KNOWN-ISSUES.md) · [版の識別とソース](RELEASE-NOTES.md) · [利用条件と第三者表示](NOTICE.md)
