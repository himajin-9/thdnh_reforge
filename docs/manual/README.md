# 2.0.0 導入と基本操作

## 照合と展開

1. [v2.0.0](https://github.com/himajin-9/thdnh_reforge/releases/tag/v2.0.0) で `Danmakufu-Reforge-2.0.0-win64-GNU.zip` と `SHA256SUMS` を同じ場所に保存します。ファイル名・サイズを確認し、SHA-256 を一覧の同名の行と比べます。
2. Windows ではファイルを右クリックして「すべて展開」を選びます。書き込み可能な短いローカルパスを使い、既存の本体フォルダーに重ねないでください。`SHA256SUMS` の `extracted/` は展開先を指します。`th_dnh.exe` と `config.exe` が並ぶ階層が基準です。
3. ZIP と展開後の EXE などの SHA-256 は、エクスプローラーでそのファイルのフォルダーを開き、ターミナルの PowerShell で次のように確認できます。ファイル名を確認したいものに置き換えてください。英字の大文字・小文字は区別しません。

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath '.\Danmakufu-Reforge-2.0.0-win64-GNU.zip' | Select-Object -ExpandProperty Hash
```

3製品は未署名です。SHA-256 の一致は発行元や実行時の安全性を保証しません。値が異なる場合や Windows、保護ソフトが警告・起動拒否した場合は中止してください。保護機能や設定を変更せず、例外も追加しないでください。

## 環境と素材の準備

- Intel / AMD の Windows 11 x64 と Direct3D 9 を使います。起動時に x64 版 D3DX9_43 など旧 DirectX の追加コンポーネントが求められた場合は [Microsoft の案内](https://www.microsoft.com/ja-jp/download/details.aspx?id=8109)を確認してください。個別の DLL 配布サイトは使わないでください。
- 使用許可のある ph3 のコピーから次の標準素材を同じ相対位置に置きます。作品・素材を使う権利は各提供元の条件を確認してください。旧版の EXE、DLL、設定やセーブは混ぜません。

| 展開先からの場所 | 用意する内容 |
|---|---|
| `resource/img/` | 標準の画像と必要な付属ファイル |
| `resource/script/` | `System_SingleStage.txt` と `System_PluralStage.txt` および依存ファイル |
| `script/default_system/` | 既定システム一式 |
| `script/player/` | 使用する標準自機と依存素材 |

## 動作を確かめる

1. `config.exe` でウィンドウ表示、作品の解像度と入力を選びます。最初はベンチマークを通常、実作品プロファイリングを無効にします。OK で保存し、再度開いて設定を確認します。
2. 自作の単発原稿と必要なファイルを相対配置を保って `script` 以下にコピーします。`th_dnh.exe` で原稿と自機を選び、移動、描画、効果音、ポーズ、再開、終了を確かめます。パッケージでは作品ごとの起動手順を使います。
3. アーカイブを使う場合は `FileArchiver.exe` で自作ファイルの作業用フォルダーを指定し、別の空の場所へ出力します。元のファイルがない別の作業コピーで本体から読み込めることを確かめます。原稿は残してください。

## エディタと組み合わせる

[対応エディタ](https://github.com/himajin-9/thdnh_script_editor/releases) の Windows 版（生成元 `870f4677`）を本体・旧版と別の空フォルダーに展開します。Windows 版には WebView2 Runtime が必要です。ブラウザ版は編集・ダウンロード保存用です。

1. Windows 版で単発原稿のコピーを開き、文字コードと改行を確認して別名で保存します。「本体連携」→「本体フォルダを選択…」で今回の `th_dnh.exe` のある場所を指定します。
2. 「照合（起動なし）」で確認します。世代4を使う場合は、信頼できる本体か、場所が合っているかを確かめて「起動して照会…」を使います。対応する世代を確認できなければ中止してください。
3. 原本を保護する一時変換を有効にしたまま「静的検査…」を実行します。診断は「元の行へ」で確認できます。自機と設定は静的検査には不要です。
4. 実行時は `config.exe` で保存した `config.dat` と自機を確認し、「現在の原稿を実行…」を選びます。停止するときは「本体連携」→「この実行を停止」を押し、終了表示を待ちます。

本体の横の `th_dnh.exe.editor.json`、`th_dnh.exe.generations.json`、`th_dnh.exe.diagnostics.json` と `th_dnh.g3.v2.json`・`th_dnh.g4.v2.json` は同じ版のまま置いてください。`engine-api.json` は従来形式です。原稿の位置の表示は、補助文字を含む場合に Unicode スカラーと UTF-16 で異なることがあります。

[移行と復旧](migration.md) ・ [関数と定数](../reference/README.md) ・ [既知の制約](../../KNOWN-ISSUES.md)
