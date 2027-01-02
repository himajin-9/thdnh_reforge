# イベント（5件）

[関数索引](functions.md)

<a id="eventFunction-EndScript"></a>

## EndScript

- 書式　`EndScript()`
- 処理　イベントスクリプトの終了フラグを立てる。
- 戻り値　返却なし
- 注意　即時の制御移動は行わない。
- 使用例　`EndScript()`

<a id="eventFunction-GetEventValue"></a>

## GetEventValue

- 書式　`GetEventValue(name)`
- `name`（string）既存の変数名
- 処理　イベント変数を読み、スクリプトの値に変換する。
- 戻り値　real・boolean・string 格納値
- 注意　変数がなければエラー、対応外の型なら値なし。
- 使用例　`GetEventValue("score")`

<a id="eventFunction-GetTarget"></a>

## GetTarget

- 書式　`GetTarget()`
- 処理　イベントスクリプトの対象を調べる。
- 戻り値　real 対象ID
- 注意　イベントスクリプト用。
- 使用例　`GetTarget()`

<a id="eventFunction-IsSkip"></a>

## IsSkip

- 書式　`IsSkip()`
- 処理　イベントのスキップ入力と次送り入力を調べる。
- 戻り値　boolean いずれかが有効ならtrue
- 注意　次送りでもtrueになる。
- 使用例　`IsSkip()`

<a id="eventFunction-SetEventValue"></a>

## SetEventValue

- 書式　`SetEventValue(name, item)`
- `name`（string）既存の変数名
- `item`（real・boolean・string）設定する値
- 処理　値の型に応じてイベント変数を更新する。
- 戻り値　返却なし
- 注意　変数がなければエラー。対応外の型では更新しない。
- 使用例　`SetEventValue("score", 1)`
