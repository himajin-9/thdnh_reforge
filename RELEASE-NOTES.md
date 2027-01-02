# 弾幕風Reforge 2.0.0　Windows 11 x64

実行用の `Danmakufu-Reforge-2.0.0-win64-GNU.zip` には、GNU x64 版の本体 `th_dnh.exe`、設定 `config.exe`、書庫作成 `FileArchiver.exe` が入っています。3製品は未署名です。**警告や起動拒否があれば中止し、OS・保護ソフトの安全設定を変更しないでください。**

## 1.0.1 からの主な変更

世代3が既定です。世代4を選ぶと、修飾名、新しい乱数・移動・描画関数、攻撃終了の通知や演出とタスクの制御を使えます。専用ビューアは廃止しました。作品のコピーを本体で開いてください。[対応エディタ](https://github.com/himajin-9/thdnh_script_editor/releases)は別製品です。

## 版の確認と入手先

- [v2.0.0](https://github.com/himajin-9/thdnh_reforge/releases/tag/v2.0.0) の `SHA256SUMS` で ZIP、別添、展開後のファイルを照合できます。別添の `engine-api.json` は ZIP 内の従来形式の辞書と同じ内容です。
- ビルド時の生成元は `2be0f1190ea4c5b3daf2eadb2d872e75d40568d6` です。`source-commit.txt` に同じ値があります。[公開ソース v2.0.0](https://github.com/himajin-9/thdnh_reforge/tree/v2.0.0) は3製品に対応するファイルと資料を選んで収録しているため、公開先のコミット ID は異なります。[ビルド手順](https://github.com/himajin-9/thdnh_reforge/blob/v2.0.0/BUILD.md)を参照してください。同じバイナリの再生成は保証していません。
- 作品・標準素材・SDK は同梱していません。原版の説明書 `original-readme.txt` は当時の記録です。[利用条件](NOTICE.md)と実行用 ZIP 内の `licenses` を確認してください。

[導入と本体連携](docs/manual/README.md) · [移行と復旧](docs/manual/migration.md) · [変更履歴](CHANGELOG.md) · [制約](KNOWN-ISSUES.md) · [スクリプトリファレンス](docs/reference/README.md)
