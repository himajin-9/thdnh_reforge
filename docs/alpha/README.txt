弾幕風Reforge　Windows 11 x64 1.0.0
東方弾幕風 ph3 非公式改変版　改変・配布名義 himajin-9
原版作者 mkm 氏の公式版・公認版ではありません。

Windows 11 x64（Intel / AMD）、Direct3D 9 対応環境用です。
1. 配布者から案内された入手元と版を確認します。PowerShell で
   Get-FileHash -Algorithm SHA256 -LiteralPath 'ダウンロードしたZIPのパス'
   を実行し、配布者から別途案内された SHA-256 と全文を照合します。
   未署名のため警告が出る場合があります。不一致・警告・不明点があれば起動を止め、
   保護機能を有効にしたまま配布者に確認してください。
2. 書き込み可能な新しい空フォルダーに展開します。原版や以前の版に上書きしません。
   互換性のため exe 名を維持しています。プロパティの製品名が弾幕風Reforge か確認してください。
3. 素材は同梱しません。適法に入手済みの ph3 環境の作業コピーから次のものだけを、
   新しいフォルダーの同じ相対位置にコピーします。
   resource/img、resource/script の System_SingleStage.txt と System_PluralStage.txt、
   script/default_system、script/player の標準自機。各フォルダー内の標準素材も必要です。
   元の exe、DLL、設定、セーブ、リプレイや他人の作品を持ち込まないでください。
   不足・異なる版・同名ファイルがある場合は中断し配布者に相談してください。
4. config.exe でウィンドウ表示と作品の解像度（標準640×480）を選び、
   ベンチマーク「通常」、実作品プロファイリング「無効」で OK を押します。
   TEST-GUIDE.txt に従い自作作品のコピーを置き、th_dnh.exe を起動します。
   DnhViewer.exe はスクリプト確認用、FileArchiver.exe はアーカイブ作成用です。
   D3DX9 が不足する場合は Microsoft 公式の DirectX End-User Runtimes を確認してください。
   https://www.microsoft.com/ja-jp/download/details.aspx?id=8109
5. 戻すときは全ツールを終了し、元のフォルダーから原版を起動します。
   新しいデータを原版へ戻さず、必要なテスト結果を退避した後、専用フォルダーだけを削除します。

問い合わせは案内を受けた個別の連絡経路から himajin-9 へお願いします。
版・対象ソースは RELEASE-NOTES.txt と source-commit.txt、制限は KNOWN-ISSUES.txt、
利用条件は licenses フォルダー内の LICENSE-NYSL.txt、license.txt、THIRD-PARTY-NOTICES.txt と各ライブラリ通知を参照してください。

エディタ連携（任意）
対応するWindows版エディタは別途用意します。th_dnh.exe と同じフォルダーの
th_dnh.exe.editor.json は必ず同じビルドの組で使用し、他版からコピーしないでください。
信頼できる原稿・実行ファイルのみ選択し、照合できないときは自動起動しないでください。
API辞書は別添の engine-api.json を source-commit.txt と照合して手動で取り込みます。
