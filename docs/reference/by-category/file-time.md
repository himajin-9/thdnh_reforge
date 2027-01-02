# パス・時間関連

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`GetCurrentDateTimeS`](#commonFunction-GetCurrentDateTimeS)
- [`GetCurrentScriptDirectory`](#commonFunction-GetCurrentScriptDirectory)
- [`GetDirectoryList`](#commonFunction-GetDirectoryList)
- [`GetFileDirectory`](#commonFunction-GetFileDirectory)
- [`GetFilePathList`](#commonFunction-GetFilePathList)
- [`GetMainScriptDirectory`](#commonFunction-GetMainScriptDirectory)
- [`GetModuleDirectory`](#commonFunction-GetModuleDirectory)
- [`GetMainStgScriptDirectory`](#stgFunction-GetMainStgScriptDirectory)
- [`GetMainStgScriptPath`](#stgFunction-GetMainStgScriptPath)
- [`GetReplayFps`](#stgFunction-GetReplayFps)
- [`GetCurrentFps`](#stgControlFunction-GetCurrentFps)
- [`GetMainPackageScriptPath`](#stgControlFunction-GetMainPackageScriptPath)
- [`GetPackageTime`](#stgControlFunction-GetPackageTime)
- [`GetScriptPathList`](#stgControlFunction-GetScriptPathList)
- [`GetStageTime`](#stgControlFunction-GetStageTime)

<a id="commonFunction-GetCurrentDateTimeS"></a>

## GetCurrentDateTimeS（引数：0）

- 書式　`GetCurrentDateTimeS()`

**引数：** なし


- 処理　実行環境のローカル日時を秒単位で読み取る。
- 戻り値　string 年月日時分秒の14桁
- 注意　時差情報やミリ秒は含まない。
- 使用例　`GetCurrentDateTimeS()`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-GetCurrentDateTimeS)

---

<a id="stgControlFunction-GetCurrentFps"></a>

## GetCurrentFps（引数：0）

- 書式　`GetCurrentFps()`

**引数：** なし


- 処理　FPS制御部から現在の更新頻度を読む。
- 戻り値　real 更新回数（フレーム/秒）。
- 注意　リプレイ記録値は GetReplayFps で取得する。
- 使用例　`GetCurrentFps()`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetCurrentFps)

---

<a id="commonFunction-GetCurrentScriptDirectory"></a>

## GetCurrentScriptDirectory（引数：0）

- 書式　`GetCurrentScriptDirectory()`

**引数：** なし


- 処理　実行中の行に対応する元ファイルのパスを調べる。
- 戻り値　string 現在のスクリプトのディレクトリ
- 注意　インクルード元と異なり得る。
- 使用例　`GetCurrentScriptDirectory()`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-GetCurrentScriptDirectory)

---

<a id="commonFunction-GetDirectoryList"></a>

## GetDirectoryList（引数：1）

- 書式　`GetDirectoryList(path)`

**引数**

1. `path`（string）検索先を含むパス

- 処理　ディレクトリ部分を抽出して下位ディレクトリを列挙する。
- 戻り値　string配列 ディレクトリパスの一覧
- 注意　検索には GetFileDirectory の結果を使う。
- 使用例　`GetDirectoryList(GetCurrentScriptDirectory())`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-GetDirectoryList)

---

<a id="commonFunction-GetFileDirectory"></a>

## GetFileDirectory（引数：1）

- 書式　`GetFileDirectory(path)`

**引数**

1. `path`（string）ファイルパス

- 処理　パスからディレクトリ部分を抽出する。
- 戻り値　string ディレクトリ部分
- 注意　ファイルの読み込みは行わない。
- 使用例　`GetFileDirectory("a/b.txt")`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-GetFileDirectory)

---

<a id="commonFunction-GetFilePathList"></a>

## GetFilePathList（引数：1）

- 書式　`GetFilePathList(path)`

**引数**

1. `path`（string）検索先を含むパス

- 処理　ディレクトリ部分を抽出してファイルを列挙する。
- 戻り値　string配列 ファイルパスの一覧
- 注意　検索には GetFileDirectory の結果を使う。
- 使用例　`GetFilePathList(GetCurrentScriptDirectory())`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-GetFilePathList)

---

<a id="stgControlFunction-GetMainPackageScriptPath"></a>

## GetMainPackageScriptPath（引数：0）

- 書式　`GetMainPackageScriptPath()`

**引数：** なし


- 処理　パッケージのメインスクリプト情報を参照する。
- 戻り値　string メインファイルのパス。パッケージ制御部がなければ空文字列。
- 注意　ステージ側のパスには GetMainStgScriptPath を使う。
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetMainPackageScriptPath)

---

<a id="commonFunction-GetMainScriptDirectory"></a>

## GetMainScriptDirectory（引数：0）

- 書式　`GetMainScriptDirectory()`

**引数：** なし


- 処理　スクリプトエンジンが保持するパスからディレクトリを取り出す。
- 戻り値　string メインスクリプトのディレクトリ
- 注意　読み込み先の行位置には依存しない。
- 使用例　`GetMainScriptDirectory()`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-GetMainScriptDirectory)

---

<a id="stgFunction-GetMainStgScriptDirectory"></a>

## GetMainStgScriptDirectory（引数：0）

- 書式　`GetMainStgScriptDirectory()`

**引数：** なし


- 処理　ステージ情報のメインスクリプトパスを正規化して格納ディレクトリを取得する。
- 戻り値　string ステージのメインスクリプトの格納ディレクトリ。
- 注意　実行中の子スクリプトの位置には依存しない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetMainStgScriptDirectory)

---

<a id="stgFunction-GetMainStgScriptPath"></a>

## GetMainStgScriptPath（引数：0）

- 書式　`GetMainStgScriptPath()`

**引数：** なし


- 処理　ステージ情報のメインスクリプトパスを正規化してファイルパスを取得する。
- 戻り値　string ステージのメインスクリプトのファイルパス。
- 注意　実行中の子スクリプトの位置には依存しない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetMainStgScriptPath)

---

<a id="commonFunction-GetModuleDirectory"></a>

## GetModuleDirectory（引数：0）

- 書式　`GetModuleDirectory()`

**引数：** なし


- 処理　実行モジュールの配置場所を調べる。
- 戻り値　string モジュールのディレクトリ
- 注意　スクリプトの配置場所とは異なり得る。
- 使用例　`GetModuleDirectory()`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-GetModuleDirectory)

---

<a id="stgControlFunction-GetPackageTime"></a>

## GetPackageTime（引数：0）

- 書式　`GetPackageTime()`

**引数：** なし


- 処理　パッケージの経過時間（ミリ秒）を取得する。
- 戻り値　real 経過時間（ミリ秒）。
- 注意　パッケージ情報がなければ0。
- 使用例　`GetPackageTime()`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetPackageTime)

---

<a id="stgFunction-GetReplayFps"></a>

## GetReplayFps（引数：0）

- 書式　`GetReplayFps()`

**引数：** なし


- 処理　リプレイ再生位置に対応する60フレーム単位の記録を読む。
- 戻り値　real 記録されたFPSの整数部。通常プレイ、記録範囲外、変換不能時は0。
- 注意　再生中の実測値ではない。
- 使用例　`GetReplayFps()`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetReplayFps)

---

<a id="stgControlFunction-GetScriptPathList"></a>

## GetScriptPathList（引数：2）

- 書式　`GetScriptPathList(path, kind)`

**引数**

1. `path`（string）検索先を含むパス
2. `kind`（real）スクリプト種別または TYPE_SCRIPT_ALL

- 処理　ディレクトリ部分のファイルを調べ、認識した対象スクリプトの情報をキャッシュする。
- 戻り値　string配列 正規化したパス一覧。種別の整数変換失敗時は空配列。
- 注意　除外拡張子やスクリプト情報を読めないファイルは飛ばす。
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetScriptPathList)

---

<a id="stgControlFunction-GetStageTime"></a>

## GetStageTime（引数：0）

- 書式　`GetStageTime()`

**引数：** なし


- 処理　ステージの経過時間（ミリ秒）を取得する。
- 戻り値　real 経過時間（ミリ秒）。
- 注意　ステージ情報がなければ0。
- 使用例　`GetStageTime()`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetStageTime)

---

