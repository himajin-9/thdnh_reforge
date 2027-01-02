# 弾カスタムスクリプト専用関数

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`SetShotDeleteEventEnable`](#stgShotFunction-SetShotDeleteEventEnable)

<a id="stgShotFunction-SetShotDeleteEventEnable"></a>

## SetShotDeleteEventEnable（引数：2）

- 書式　`SetShotDeleteEventEnable(event, enabled)`

**引数**

1. `event`（real）EV_DELETE_SHOT_IMMEDIATE、EV_DELETE_SHOT_TO_ITEM、EV_DELETE_SHOT_FADE
2. `enabled`（boolean）通知するならtrue

- 処理　弾削除時のイベント通知を種類別に切り替える。
- 戻り値　返却なし
- 注意　整数変換できなければ何もしない。弾スクリプトで使用する。
- 使用例　`SetShotDeleteEventEnable(EV_DELETE_SHOT_FADE, true)`
- 対応元　[stgShotFunction](../stgShotFunction.md#stgShotFunction-SetShotDeleteEventEnable)

---

