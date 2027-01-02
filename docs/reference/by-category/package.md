# パッケージスクリプト専用関数

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`ClosePackage`](#stgPackageFunction-ClosePackage)
- [`FinalizeStageScene`](#stgPackageFunction-FinalizeStageScene)
- [`GetStageSceneResult`](#stgPackageFunction-GetStageSceneResult)
- [`GetStageSceneState`](#stgPackageFunction-GetStageSceneState)
- [`InitializeStageScene`](#stgPackageFunction-InitializeStageScene)
- [`PauseStageScene`](#stgPackageFunction-PauseStageScene)
- [`SetStageIndex`](#stgPackageFunction-SetStageIndex)
- [`SetStageMainScript`](#stgPackageFunction-SetStageMainScript)
- [`SetStagePlayerScript`](#stgPackageFunction-SetStagePlayerScript)
- [`SetStageReplayFile`](#stgPackageFunction-SetStageReplayFile)
- [`StartStageScene`](#stgPackageFunction-StartStageScene)
- [`TerminateStageScene`](#stgPackageFunction-TerminateStageScene)

<a id="stgPackageFunction-ClosePackage"></a>

## ClosePackage（引数：0）

- 書式　`ClosePackage()`

**引数：** なし


- 処理　パッケージ情報に終了フラグを立てる。
- 戻り値　返却なし
- 注意　ステージだけを中断する場合は TerminateStageScene を使う。
- 対応元　[stgPackageFunction](../stgPackageFunction.md#stgPackageFunction-ClosePackage)

---

<a id="stgPackageFunction-FinalizeStageScene"></a>

## FinalizeStageScene（引数：0）

- 書式　`FinalizeStageScene()`

**引数：** なし


- 処理　終了した通常プレイのステージ履歴から保存対象リプレイを作成する。
- 戻り値　返却なし
- 注意　未終了のステージならエラー。再生時や履歴が空の場合は作成しない。
- 使用例　`FinalizeStageScene()`
- 対応元　[stgPackageFunction](../stgPackageFunction.md#stgPackageFunction-FinalizeStageScene)

---

<a id="stgPackageFunction-GetStageSceneResult"></a>

## GetStageSceneResult（引数：0）

- 書式　`GetStageSceneResult()`

**引数：** なし


- 処理　パッケージの履歴から直近のステージ結果を読む。
- 戻り値　real 中断、撃墜、クリアなどの結果番号。履歴が空なら内部の未確定値。
- 注意　次のステージ用データがなければエラー。
- 使用例　`GetStageSceneResult()`
- 対応元　[stgPackageFunction](../stgPackageFunction.md#stgPackageFunction-GetStageSceneResult)

---

<a id="stgPackageFunction-GetStageSceneState"></a>

## GetStageSceneState（引数：0）

- 書式　`GetStageSceneState()`

**引数：** なし


- 処理　現在の制御先がパッケージか調べる。
- 戻り値　real パッケージ制御中は STAGE_STATE_FINISHED、それ以外は−1。
- 注意　クリアかどうかは GetStageSceneResult で調べる。
- 使用例　`GetStageSceneState()`
- 対応元　[stgPackageFunction](../stgPackageFunction.md#stgPackageFunction-GetStageSceneState)

---

<a id="stgPackageFunction-InitializeStageScene"></a>

## InitializeStageScene（引数：0）

- 書式　`InitializeStageScene()`

**引数：** なし


- 処理　保存対象のリプレイとパッケージ内のステージ履歴をクリアし、次のステージ用データを準備する。
- 戻り値　返却なし
- 注意　通しプレイの途中で初期化すると履歴を失う。
- 使用例　`InitializeStageScene()`
- 対応元　[stgPackageFunction](../stgPackageFunction.md#stgPackageFunction-InitializeStageScene)

---

<a id="stgPackageFunction-PauseStageScene"></a>

## PauseStageScene（引数：1）

- 書式　`PauseStageScene(pause)`

**引数**

1. `pause`（boolean）trueで停止、falseで再開

- 処理　ステージの一時停止状態を変更する。切替前に EV_PAUSE_ENTER または EV_PAUSE_LEAVE を一括通知する。
- 戻り値　返却なし
- 注意　ステージがなければ何もしない。同じ状態への指定では通知しない。
- 使用例　`PauseStageScene(true)`
- 対応元　[stgPackageFunction](../stgPackageFunction.md#stgPackageFunction-PauseStageScene)

---

<a id="stgPackageFunction-SetStageIndex"></a>

## SetStageIndex（引数：1）

- 書式　`SetStageIndex(index)`

**引数**

1. `index`（real）ステージ番号（整数）

- 処理　次のステージ番号を設定する。
- 戻り値　返却なし
- 注意　次のステージ用データがなければエラー。使用済みの番号や整数変換失敗はエラー。
- 使用例　`SetStageIndex(1)`
- 対応元　[stgPackageFunction](../stgPackageFunction.md#stgPackageFunction-SetStageIndex)

---

<a id="stgPackageFunction-SetStageMainScript"></a>

## SetStageMainScript（引数：1）

- 書式　`SetStageMainScript(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　ファイルを読み取り次のステージのメインスクリプトに指定する。
- 戻り値　返却なし
- 注意　次のステージ用データがなければエラー。ファイルを開けない場合や情報を作成できない場合はエラー。
- 使用例　`SetStageMainScript("stage.txt")`
- 対応元　[stgPackageFunction](../stgPackageFunction.md#stgPackageFunction-SetStageMainScript)

---

<a id="stgPackageFunction-SetStagePlayerScript"></a>

## SetStagePlayerScript（引数：1）

- 書式　`SetStagePlayerScript(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　次のステージに自機スクリプト情報を設定する。
- 戻り値　boolean 設定処理を終えるとtrue。
- 注意　次のステージ用データがなければエラー。ファイルを開けない場合はエラー。開始時にも自機の照合がある。
- 使用例　`SetStagePlayerScript("player.txt")`
- 対応元　[stgPackageFunction](../stgPackageFunction.md#stgPackageFunction-SetStagePlayerScript)

---

<a id="stgPackageFunction-SetStageReplayFile"></a>

## SetStageReplayFile（引数：1）

- 書式　`SetStageReplayFile(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　指定ファイルをリプレイ情報として読み込み、パッケージに設定する。
- 戻り値　返却なし
- 注意　次のステージ用データがなければエラー。読込失敗はエラー。
- 使用例　`SetStageReplayFile("replay.dat")`
- 対応元　[stgPackageFunction](../stgPackageFunction.md#stgPackageFunction-SetStageReplayFile)

---

<a id="stgPackageFunction-StartStageScene"></a>

## StartStageScene（引数：0）

- 書式　`StartStageScene()`

**引数：** なし


- 処理　次のステージを開始する。再生時はステージ番号から記録を選び、自機は識別子とファイル名の両方で照合する。
- 戻り値　返却なし
- 注意　次のステージ用データがなければエラー。対応する記録や自機が見つからない場合もエラー。
- 使用例　`StartStageScene()`
- 対応元　[stgPackageFunction](../stgPackageFunction.md#stgPackageFunction-StartStageScene)

---

<a id="stgPackageFunction-TerminateStageScene"></a>

## TerminateStageScene（引数：0）

- 書式　`TerminateStageScene()`

**引数：** なし


- 処理　ステージの結果を中断に設定し、終了フラグを立てる。
- 戻り値　返却なし
- 注意　ステージがなければ何もしない。
- 対応元　[stgPackageFunction](../stgPackageFunction.md#stgPackageFunction-TerminateStageScene)

---

