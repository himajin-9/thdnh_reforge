# デバッグ関連

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`assert`](#operations-assert)
- [`RaiseError`](#commonFunction-RaiseError)
- [`WriteLog`](#commonFunction-WriteLog)

<a id="operations-assert"></a>

## assert（引数：2）

- 書式　`assert(condition, message)`

**引数**

1. `condition`（boolean）検査する条件
2. `message`（string）失敗時のメッセージ

- 処理　条件が偽なら指定したメッセージでエラーを起こす。
- 戻り値　返却なし
- 注意　真なら何もしない。
- 使用例　`assert(1 == 1, "不一致")`
- 対応元　[operations](../operations.md#operations-assert)

---

<a id="commonFunction-RaiseError"></a>

## RaiseError（引数：1）

- 書式　`RaiseError(message)`

**引数**

1. `message`（string）エラー本文

- 処理　実行中のスクリプトにエラーを通知する。
- 戻り値　返却なし
- 注意　通常のログ出力には WriteLog を使う。
- 使用例　`RaiseError("入力が不正です")`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-RaiseError)

---

<a id="commonFunction-WriteLog"></a>

## WriteLog（引数：1）

- 書式　`WriteLog(message)`

**引数**

1. `message`（string）ログ本文

- 処理　ログに書き込み、連携実行中は実行ログにも送る。
- 戻り値　返却なし
- 注意　ログ表示状態と書き込みは別。
- 使用例　`WriteLog("開始")`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-WriteLog)

---

