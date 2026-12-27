# パッケージ（12 件）

Reforge 1.0.1 · 配布用ソース `66d4b383903ef7f3587757765e9a820696f4aad7` · 静的調査（実機未検証）

[関数索引に戻る](functions.md)

<a id="stgPackageFunction-ClosePackage"></a>

## ClosePackage

- 書式　`ClosePackage()`
- 引数なし
- 処理　パッケージ情報に終了フラグを立てる。
- 戻り値　返却なし
- 注意　ステージだけを中断する場合は TerminateStageScene を使う。
- 根拠　[登録 stgPackageFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L60) / [実装 `StgPackageScript::Func_ClosePackage`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L98)

<a id="stgPackageFunction-FinalizeStageScene"></a>

## FinalizeStageScene

- 書式　`FinalizeStageScene()`
- 引数なし
- 処理　終了した通常プレイのステージ履歴から保存対象リプレイを作成する。
- 戻り値　返却なし
- 使用例　`FinalizeStageScene()`
- 注意　未終了のステージならエラー。再生時や履歴が空の場合は作成しない。
- 根拠　[登録 stgPackageFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L64) / [実装 `StgPackageScript::Func_FinalizeStageScene`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L124)

<a id="stgPackageFunction-GetStageSceneResult"></a>

## GetStageSceneResult

- 書式　`GetStageSceneResult()`
- 引数なし
- 処理　パッケージの履歴から直近のステージ結果を読む。
- 戻り値　real 中断、撃墜、クリアなどの結果番号。履歴が空なら内部の未確定値。
- 使用例　`GetStageSceneResult()`
- 注意　次のステージ用データがなければエラー。
- 根拠　[登録 stgPackageFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L71) / [実装 `StgPackageScript::Func_GetStageSceneResult`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L341)

<a id="stgPackageFunction-GetStageSceneState"></a>

## GetStageSceneState

- 書式　`GetStageSceneState()`
- 引数なし
- 処理　現在の制御先がパッケージか調べる。
- 戻り値　real パッケージ制御中は STAGE_STATE_FINISHED、それ以外は−1。
- 使用例　`GetStageSceneState()`
- 注意　クリアかどうかは GetStageSceneResult で調べる。
- 根拠　[登録 stgPackageFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L70) / [実装 `StgPackageScript::Func_GetStageSceneState`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L327)

<a id="stgPackageFunction-InitializeStageScene"></a>

## InitializeStageScene

- 書式　`InitializeStageScene()`
- 引数なし
- 処理　保存対象のリプレイとパッケージ内のステージ履歴をクリアし、次のステージ用データを準備する。
- 戻り値　返却なし
- 使用例　`InitializeStageScene()`
- 注意　通しプレイの途中で初期化すると履歴を失う。
- 根拠　[登録 stgPackageFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L63) / [実装 `StgPackageScript::Func_InitializeStageScene`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L110)

<a id="stgPackageFunction-PauseStageScene"></a>

## PauseStageScene

- 書式　`PauseStageScene(pause)`
- 引数
  - `pause`（boolean） trueで停止、falseで再開
- 処理　ステージの一時停止状態を変更する。切替前に EV_PAUSE_ENTER または EV_PAUSE_LEAVE を一括通知する。
- 戻り値　返却なし
- 使用例　`PauseStageScene(true)`
- 注意　ステージがなければ何もしない。同じ状態への指定では通知しない。
- 根拠　[登録 stgPackageFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L72) / [実装 `StgPackageScript::Func_PauseStageScene`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L359)

<a id="stgPackageFunction-SetStageIndex"></a>

## SetStageIndex

- 書式　`SetStageIndex(index)`
- 引数
  - `index`（real） ステージ番号（整数）
- 処理　次のステージ番号を設定する。
- 戻り値　返却なし
- 使用例　`SetStageIndex(1)`
- 注意　次のステージ用データがなければエラー。使用済みの番号や整数変換失敗はエラー。
- 根拠　[登録 stgPackageFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L66) / [実装 `StgPackageScript::Func_SetStageIndex`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L221)

<a id="stgPackageFunction-SetStageMainScript"></a>

## SetStageMainScript

- 書式　`SetStageMainScript(path)`
- 引数
  - `path`（string） 読み込むファイルのパス
- 処理　ファイルを読み取り次のステージのメインスクリプトに指定する。
- 戻り値　返却なし
- 使用例　`SetStageMainScript("stage.txt")`
- 注意　次のステージ用データがなければエラー。ファイルを開けない場合や情報を作成できない場合はエラー。
- 根拠　[登録 stgPackageFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L67) / [実装 `StgPackageScript::Func_SetStageMainScript`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L247)

<a id="stgPackageFunction-SetStagePlayerScript"></a>

## SetStagePlayerScript

- 書式　`SetStagePlayerScript(path)`
- 引数
  - `path`（string） 読み込むファイルのパス
- 処理　次のステージに自機スクリプト情報を設定する。
- 戻り値　boolean 設定処理を終えるとtrue。
- 使用例　`SetStagePlayerScript("player.txt")`
- 注意　次のステージ用データがなければエラー。ファイルを開けない場合はエラー。開始時にも自機の照合がある。
- 根拠　[登録 stgPackageFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L68) / [実装 `StgPackageScript::Func_SetStagePlayerScript`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L279)

<a id="stgPackageFunction-SetStageReplayFile"></a>

## SetStageReplayFile

- 書式　`SetStageReplayFile(path)`
- 引数
  - `path`（string） 読み込むファイルのパス
- 処理　指定ファイルをリプレイ情報として読み込み、パッケージに設定する。
- 戻り値　返却なし
- 使用例　`SetStageReplayFile("replay.dat")`
- 注意　次のステージ用データがなければエラー。読込失敗はエラー。
- 根拠　[登録 stgPackageFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L69) / [実装 `StgPackageScript::Func_SetStageReplayFile`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L308)

<a id="stgPackageFunction-StartStageScene"></a>

## StartStageScene

- 書式　`StartStageScene()`
- 引数なし
- 処理　次のステージを開始する。再生時はステージ番号から記録を選び、自機は識別子とファイル名の両方で照合する。
- 戻り値　返却なし
- 使用例　`StartStageScene()`
- 注意　次のステージ用データがなければエラー。対応する記録や自機が見つからない場合もエラー。
- 根拠　[登録 stgPackageFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L65) / [実装 `StgPackageScript::Func_StartStageScene`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L149)

<a id="stgPackageFunction-TerminateStageScene"></a>

## TerminateStageScene

- 書式　`TerminateStageScene()`
- 引数なし
- 処理　ステージの結果を中断に設定し、終了フラグを立てる。
- 戻り値　返却なし
- 注意　ステージがなければ何もしない。
- 根拠　[登録 stgPackageFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L73) / [実装 `StgPackageScript::Func_TerminateStageScene`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgPackageScript.cpp#L380)
