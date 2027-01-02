# パッケージ（12件）

[関数索引](functions.md)

<a id="stgPackageFunction-ClosePackage"></a>

## ClosePackage

- 書式　`ClosePackage()`
- 処理　パッケージ情報に終了フラグを立てる。
- 戻り値　返却なし
- 注意　ステージだけを中断する場合は TerminateStageScene を使う。

<a id="stgPackageFunction-FinalizeStageScene"></a>

## FinalizeStageScene

- 書式　`FinalizeStageScene()`
- 処理　終了した通常プレイのステージ履歴から保存対象リプレイを作成する。
- 戻り値　返却なし
- 注意　未終了のステージならエラー。再生時や履歴が空の場合は作成しない。
- 使用例　`FinalizeStageScene()`

<a id="stgPackageFunction-GetStageSceneResult"></a>

## GetStageSceneResult

- 書式　`GetStageSceneResult()`
- 処理　パッケージの履歴から直近のステージ結果を読む。
- 戻り値　real 中断、撃墜、クリアなどの結果番号。履歴が空なら内部の未確定値。
- 注意　次のステージ用データがなければエラー。
- 使用例　`GetStageSceneResult()`

<a id="stgPackageFunction-GetStageSceneState"></a>

## GetStageSceneState

- 書式　`GetStageSceneState()`
- 処理　現在の制御先がパッケージか調べる。
- 戻り値　real パッケージ制御中は STAGE_STATE_FINISHED、それ以外は−1。
- 注意　クリアかどうかは GetStageSceneResult で調べる。
- 使用例　`GetStageSceneState()`

<a id="stgPackageFunction-InitializeStageScene"></a>

## InitializeStageScene

- 書式　`InitializeStageScene()`
- 処理　保存対象のリプレイとパッケージ内のステージ履歴をクリアし、次のステージ用データを準備する。
- 戻り値　返却なし
- 注意　通しプレイの途中で初期化すると履歴を失う。
- 使用例　`InitializeStageScene()`

<a id="stgPackageFunction-PauseStageScene"></a>

## PauseStageScene

- 書式　`PauseStageScene(pause)`
- `pause`（boolean）trueで停止、falseで再開
- 処理　ステージの一時停止状態を変更する。切替前に EV_PAUSE_ENTER または EV_PAUSE_LEAVE を一括通知する。
- 戻り値　返却なし
- 注意　ステージがなければ何もしない。同じ状態への指定では通知しない。
- 使用例　`PauseStageScene(true)`

<a id="stgPackageFunction-SetStageIndex"></a>

## SetStageIndex

- 書式　`SetStageIndex(index)`
- `index`（real）ステージ番号（整数）
- 処理　次のステージ番号を設定する。
- 戻り値　返却なし
- 注意　次のステージ用データがなければエラー。使用済みの番号や整数変換失敗はエラー。
- 使用例　`SetStageIndex(1)`

<a id="stgPackageFunction-SetStageMainScript"></a>

## SetStageMainScript

- 書式　`SetStageMainScript(path)`
- `path`（string）読み込むファイルのパス
- 処理　ファイルを読み取り次のステージのメインスクリプトに指定する。
- 戻り値　返却なし
- 注意　次のステージ用データがなければエラー。ファイルを開けない場合や情報を作成できない場合はエラー。
- 使用例　`SetStageMainScript("stage.txt")`

<a id="stgPackageFunction-SetStagePlayerScript"></a>

## SetStagePlayerScript

- 書式　`SetStagePlayerScript(path)`
- `path`（string）読み込むファイルのパス
- 処理　次のステージに自機スクリプト情報を設定する。
- 戻り値　boolean 設定処理を終えるとtrue。
- 注意　次のステージ用データがなければエラー。ファイルを開けない場合はエラー。開始時にも自機の照合がある。
- 使用例　`SetStagePlayerScript("player.txt")`

<a id="stgPackageFunction-SetStageReplayFile"></a>

## SetStageReplayFile

- 書式　`SetStageReplayFile(path)`
- `path`（string）読み込むファイルのパス
- 処理　指定ファイルをリプレイ情報として読み込み、パッケージに設定する。
- 戻り値　返却なし
- 注意　次のステージ用データがなければエラー。読込失敗はエラー。
- 使用例　`SetStageReplayFile("replay.dat")`

<a id="stgPackageFunction-StartStageScene"></a>

## StartStageScene

- 書式　`StartStageScene()`
- 処理　次のステージを開始する。再生時はステージ番号から記録を選び、自機は識別子とファイル名の両方で照合する。
- 戻り値　返却なし
- 注意　次のステージ用データがなければエラー。対応する記録や自機が見つからない場合もエラー。
- 使用例　`StartStageScene()`

<a id="stgPackageFunction-TerminateStageScene"></a>

## TerminateStageScene

- 書式　`TerminateStageScene()`
- 処理　ステージの結果を中断に設定し、終了フラグを立てる。
- 戻り値　返却なし
- 注意　ステージがなければ何もしない。
