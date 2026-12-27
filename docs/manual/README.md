# 弾幕風Reforge 1.0.1 操作マニュアル

[入口](../../README.md) ｜ [言語・API](../reference/README.md) ｜ [既知の制限](../alpha/KNOWN-ISSUES.txt)

## 導入と更新

1. [Releases](https://github.com/himajin-9/thdnh_reforge/releases) に対象版がある場合は、製品 ZIP と SHA256SUMS を取得します。自動生成の Source code には exe がありません。未署名です。展開前に PowerShell で次の値を同じ版の SHA256SUMS の ZIP 行と照合し、不一致・警告時は中止してください。

   ```powershell
   Get-FileHash -Algorithm SHA256 -LiteralPath .\Danmakufu-Reforge-1.0.1-win64.zip
   ```

2. 書き込める新しい空フォルダーに展開します。[原作者の配布元](https://touhougc.web.fc2.com/products/th_dnh_ph3.html) から適法に入手済みの ph3 作業コピーを使い、[配置手順](../alpha/README.txt) に沿って resource/img、resource/script の System_SingleStage.txt と System_PluralStage.txt、script/default_system、script/player の標準自機と依存素材を同じ位置に置きます。素材は別途必要です。旧 exe や DLL はコピーしません。
3. 原作や利用者作品をバックアップし、作品の相対配置と保存先を確認します。設定、セーブ、リプレイは版ごとに分けます。戻す際は全ツールを終了して元フォルダーから起動します。

## 4つのツール

|実行ファイル|最初の操作|
|---|---|
|config.exe|ウィンドウ表示と作品の解像度を選び、Option でベンチマーク「通常」、実作品プロファイリング「無効」にして OK で保存します。|
|th_dnh.exe|自作の単発原稿を script 以下に置き、起動して原稿と自機を選びます。パッケージ固有の設定は作者の手順を確認します。|
|DnhViewer.exe|自機と敵のスクリプトをドラッグして登録し、対象を選んで再生します。|
|FileArchiver.exe|自作のファイルだけを作業用にまとめ、入力と別の出力先を指定します。作成後はコピーした環境で読込を確認し、原本も保管します。|

## 計測

通常プレイはまず「基本計測」で短く記録し、終了後に profiling/日時-PID/ を確認します。「API詳細」は api.csv を追加し計測負荷も増えます。同一条件で比較し、計測後は無効に戻してください。ログの作品名や個人情報は共有前に除きます。

固定条件ベンチマークには専用スクリプトが必要です。1.0.1 製品 ZIP には含まれません。対応する検証環境だけで Option のモードとシナリオを選び、保存後に本体を起動してください。通常プレイに戻すときは必ず「通常」で保存します。

## エディタ連携と FAQ

[Windows 版 Ph3 Editor](https://github.com/himajin-9/thdnh_script_editor) 1.0.0 で本体・自機・作業先・設定を登録し、保存済み単発原稿で検査します。静的検査は動的読込や実行時型を保証しません。

- 自動起動できない場合は同じ ZIP の th_dnh.exe と隣の th_dnh.exe.editor.json に戻し、ドライブ付きローカルパスで試してください。ブラウザ版の本体起動は対象外です。
- 辞書は同じ Release の engine-api.json を source-commit.txt と照合して手動取込します。辞書の commit が異なる場合は使いません。
- 素材欠落時は相対パス、原稿の文字コード、標準素材の配置を確認します。D3DX9 不足時は [公式ランタイム](https://www.microsoft.com/ja-jp/download/details.aspx?id=8109) を確認してください。
- 破損やクラッシュがあれば操作を中止し、[報告方法](../../SECURITY.md) を確認してください。
