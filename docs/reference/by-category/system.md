# ゲーム制御（ポーズ・終了・リプレイ保存画面の設定）

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`SetEndSceneScriptPath`](#stgControlFunction-SetEndSceneScriptPath)
- [`SetPauseScriptPath`](#stgControlFunction-SetPauseScriptPath)
- [`SetReplaySaveSceneScriptPath`](#stgControlFunction-SetReplaySaveSceneScriptPath)

<a id="stgControlFunction-SetEndSceneScriptPath"></a>

## SetEndSceneScriptPath（引数：1）

- 書式　`SetEndSceneScriptPath(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　終了画面で使うスクリプトのパスをシステム情報に設定する。
- 戻り値　返却なし
- 注意　設定時にスクリプトの読込や実行は行わない。
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-SetEndSceneScriptPath)

---

<a id="stgControlFunction-SetPauseScriptPath"></a>

## SetPauseScriptPath（引数：1）

- 書式　`SetPauseScriptPath(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　ポーズ画面で使うスクリプトのパスをシステム情報に設定する。
- 戻り値　返却なし
- 注意　設定時にスクリプトの読込や実行は行わない。
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-SetPauseScriptPath)

---

<a id="stgControlFunction-SetReplaySaveSceneScriptPath"></a>

## SetReplaySaveSceneScriptPath（引数：1）

- 書式　`SetReplaySaveSceneScriptPath(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　リプレイ保存画面で使うスクリプトのパスをシステム情報に設定する。
- 戻り値　返却なし
- 注意　設定時にスクリプトの読込や実行は行わない。
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-SetReplaySaveSceneScriptPath)

---

