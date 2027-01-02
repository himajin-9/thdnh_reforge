# ショット（1件）

[関数索引](functions.md)

<a id="stgShotFunction-SetShotDeleteEventEnable"></a>

## SetShotDeleteEventEnable

- 書式　`SetShotDeleteEventEnable(event, enabled)`
- `event`（real）EV_DELETE_SHOT_IMMEDIATE、EV_DELETE_SHOT_TO_ITEM、EV_DELETE_SHOT_FADE
- `enabled`（boolean）通知するならtrue
- 処理　弾削除時のイベント通知を種類別に切り替える。
- 戻り値　返却なし
- 注意　整数変換できなければ何もしない。弾スクリプトで使用する。
- 使用例　`SetShotDeleteEventEnable(EV_DELETE_SHOT_FADE, true)`
