# イベント（5 件）

Reforge 1.0.1 · 配布用ソース `66d4b383903ef7f3587757765e9a820696f4aad7` · 静的調査（実機未検証）

[関数索引に戻る](functions.md)

<a id="eventFunction-EndScript"></a>

## EndScript

- 書式　`EndScript()`
- 引数なし
- 処理　イベントスクリプトの終了フラグを立てる。
- 戻り値　返却なし
- 使用例　`EndScript()`
- 注意　即時の制御移動は行わない。
- 根拠　[登録 eventFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/EventScript.cpp#L14) / [実装 `DxScriptForEvent::Func_EndScript`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/EventScript.cpp#L135)

<a id="eventFunction-GetEventValue"></a>

## GetEventValue

- 書式　`GetEventValue(name)`
- 引数
  - `name`（string） 既存の変数名
- 処理　イベント変数を読み、スクリプトの値に変換する。
- 戻り値　real・boolean・string 格納値
- 使用例　`GetEventValue("score")`
- 注意　変数がなければエラー、対応外の型なら値なし。
- 根拠　[登録 eventFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/EventScript.cpp#L16) / [実装 `DxScriptForEvent::Func_GetEventValue`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/EventScript.cpp#L152)

<a id="eventFunction-GetTarget"></a>

## GetTarget

- 書式　`GetTarget()`
- 引数なし
- 処理　イベントスクリプトの対象を調べる。
- 戻り値　real 対象ID
- 使用例　`GetTarget()`
- 注意　イベントスクリプト用。
- 根拠　[登録 eventFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/EventScript.cpp#L15) / [実装 `DxScriptForEvent::Func_GetTarget`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/EventScript.cpp#L141)

<a id="eventFunction-IsSkip"></a>

## IsSkip

- 書式　`IsSkip()`
- 引数なし
- 処理　イベントのスキップ入力と次送り入力を調べる。
- 戻り値　boolean いずれかが有効ならtrue
- 使用例　`IsSkip()`
- 注意　次送りでもtrueになる。
- 根拠　[登録 eventFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/EventScript.cpp#L20) / [実装 `DxScriptForEvent::Func_IsSkip`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/EventScript.cpp#L179)

<a id="eventFunction-SetEventValue"></a>

## SetEventValue

- 書式　`SetEventValue(name, item)`
- 引数
  - `name`（string） 既存の変数名
  - `item`（real・boolean・string） 設定する値
- 処理　値の型に応じてイベント変数を更新する。
- 戻り値　返却なし
- 使用例　`SetEventValue("score", 1)`
- 注意　変数がなければエラー。対応外の型では更新しない。
- 根拠　[登録 eventFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/EventScript.cpp#L17) / [実装 `DxScriptForEvent::Func_SetEventValue`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/EventScript.cpp#L158)
