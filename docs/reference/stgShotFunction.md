# ショット（1 件）

Reforge 1.0.1 · 配布用ソース `66d4b383903ef7f3587757765e9a820696f4aad7` · 静的調査（実機未検証）

[関数索引に戻る](functions.md)

<a id="stgShotFunction-SetShotDeleteEventEnable"></a>

## SetShotDeleteEventEnable

- 書式　`SetShotDeleteEventEnable(event, enabled)`
- 引数
  - `event`（real） EV_DELETE_SHOT_IMMEDIATE、EV_DELETE_SHOT_TO_ITEM、EV_DELETE_SHOT_FADE
  - `enabled`（boolean） 通知するならtrue
- 処理　弾削除時のイベント通知を種類別に切り替える。
- 戻り値　返却なし
- 使用例　`SetShotDeleteEventEnable(EV_DELETE_SHOT_FADE, true)`
- 注意　整数変換できなければ何もしない。弾スクリプトで使用する。
- 根拠　[登録 stgShotFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScript.cpp#L1296) / [実装 `StgStageShotScript::Func_SetShotDeleteEventEnable`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScriptShot.cpp#L1128)
