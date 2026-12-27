# 弾幕風Reforge 1.0.1

[製品サイト](https://github.com/himajin-9/thdnh_reforge) ｜ [リリース一覧](https://github.com/himajin-9/thdnh_reforge/releases) ｜ [操作マニュアル](docs/manual/README.md) ｜ [言語・関数・定数](docs/reference/README.md)

製品 ZIP は承認後に Releases から提供します。Source code だけでは起動できません。

Windows 11 x64 向け。mkm 氏の [東方弾幕風 ph3](https://touhougc.web.fc2.com/products/th_dnh_ph3.html) を himajin-9 が改変した非公式版です。原作者による配布・サポートではありません。[変更履歴](docs/alpha/CHANGELOG.txt)・[既知の制限](docs/alpha/KNOWN-ISSUES.txt)・[利用条件](LICENSE.txt)・[権利表示](NOTICE.md) を確認してください。

[ビルドと照合](BUILD.md) 後、[導入と戻し方](docs/alpha/README.txt) を参照してください。Git のソースアーカイブに exe や素材はありません。未署名です。ZIP の入手元と SHA-256 を確認し、不一致や警告があれば起動を中止してください。原版の正規配布元から適法に入手した ph3 環境のコピーが必要です。入手できない場合は起動できません。別版の素材や第三者作品の抜き出しは想定していません。

標準配置は resource/img、resource/script の System_SingleStage.txt と System_PluralStage.txt、script/default_system、script/player の標準自機と依存素材です。既存作品の相対配置を保った専用コピーで試し、他版の設定・保存・リプレイを混ぜず、復旧時は元フォルダーから起動してください。

|本体|エディタ|対応範囲|
|---|---|---|
|1.0.1|Ph3 Editor 1.0.0 Windows|保存済み単発原稿、個別停止、診断、静的検査、手動辞書|
|1.0.1|ブラウザ版|本体の直接起動なし|
|不明・不一致|各版|自動起動せず手動確認|

protocol・manifest・log・check・辞書は v1。隣接する th_dnh.exe.editor.json と実行ファイルの組を維持し、別添 engine-api.json は source-commit.txt と照合して手動選択してください。照会の dictionaryVersion は null です。[試験例](build/windows/editor-contract/v1/) の版・ハッシュ・パス・JSONL は試験データ専用で、配布識別には使えません。

[問題報告](SECURITY.md)・[提案方法](CONTRIBUTING.md)
