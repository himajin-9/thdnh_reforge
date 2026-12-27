# 演算と配列（26 件）

Reforge 1.0.1 · 配布用ソース `66d4b383903ef7f3587757765e9a820696f4aad7` · 静的調査（実機未検証）

[関数索引に戻る](functions.md)

書式は VM の登録名と引数順です。演算子の内部名には直接呼び出せないものがあります。

<a id="operations-absolute"></a>

## absolute

- 書式　`absolute(x)`
- 引数
  - `x`（real） 対象値
- 処理　絶対値を求める。
- 戻り値　real 符号を除いた大きさ
- 使用例　`absolute(-2) → 2`
- 注意　有限の入力では0以上。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L602) / [実装 `absolute`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L561)

<a id="operations-add"></a>

## add

- 書式　`add(a, b)`
- 引数
  - `a`（realまたは配列） 左辺
  - `b`（realまたは配列） 右辺
- 処理　数値を加算し、配列なら要素ごとに再帰的に加算する。
- 戻り値　realまたは配列 和
- 使用例　`2 + 3 → 5`
- 注意　配列同士の型や長さが違うとエラー。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L603) / [実装 `add`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L33)

<a id="operations-append"></a>

## append

- 書式　`append(items, item)`
- 引数
  - `items`（配列） 対象
  - `item`（要素と同型） 追加する値
- 処理　末尾に1要素を加える。
- 戻り値　配列 追加後の並び
- 使用例　`append([1], 2) → [1, 2]`
- 注意　空でない配列で要素の型が異なるとエラー。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L614) / [実装 `append`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L472)

<a id="operations-assert"></a>

## assert

- 書式　`assert(condition, message)`
- 引数
  - `condition`（boolean） 検査する条件
  - `message`（string） 失敗時のメッセージ
- 処理　条件が偽なら指定したメッセージでエラーを起こす。
- 戻り値　返却なし
- 使用例　`assert(1 == 1, "不一致")`
- 注意　真なら何もしない。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L617) / [実装 `assert_`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L578)

<a id="operations-ceil"></a>

## ceil

- 書式　`ceil(x)`
- 引数
  - `x`（real） 丸める値
- 処理　正の無限大方向に丸める。
- 戻り値　real x 以上の最小の整数
- 使用例　`ceil(-1.2) → −1`
- 注意　負数でも大きい側。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L600) / [実装 `ceil`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L545)

<a id="operations-compare"></a>

## compare

- 書式　`compare(a, b)`
- 引数
  - `a`（比較可能な値） 左辺
  - `b`（同じ型の値） 右辺
- 処理　数・文字・真偽値を比較する。配列は先頭から再帰的に比較し、共通部分が一致すれば長さを比べる。
- 戻り値　real 左辺が小さければ−1、等しければ0、大きければ1
- 使用例　`compare(1, 2) → −1`
- 注意　型不一致はエラー。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L616) / [実装 `compare`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L190)

<a id="operations-concatenate"></a>

## concatenate

- 書式　`concatenate(a, b)`
- 引数
  - `a`（配列） 先頭側
  - `b`（配列） 末尾側
- 処理　第1配列の後ろに第2配列の要素を順に連結する。
- 戻り値　配列 連結結果
- 使用例　`concatenate("a", "b") → "ab"`
- 注意　両方が空でなく型が異なるとエラー。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L615) / [実装 `concatenate`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L499)

<a id="operations-divide"></a>

## divide

- 書式　`divide(a, b)`
- 引数
  - `a`（real） 被除数
  - `b`（real） 除数（0以外）
- 処理　a を b で割る。
- 戻り値　real 商
- 使用例　`3 / 2 → 1.5`
- 注意　ゼロ除算の事前検査はない。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L606) / [実装 `divide`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L108)

<a id="operations-erase"></a>

## erase

- 書式　`erase(items, index)`
- 引数
  - `items`（配列） 対象
  - `index`（real） 0始まりの整数添字
- 処理　指定位置の1要素を除いて順に並べる。
- 戻り値　配列 除去後の並び
- 使用例　`erase("abc", 1) → "ac"`
- 注意　非配列、小数、負数、長さ以上の添字はエラー。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L613) / [実装 `erase`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L421)

<a id="operations-floor"></a>

## floor

- 書式　`floor(x)`
- 引数
  - `x`（real） 丸める値
- 処理　負の無限大方向に丸める。
- 戻り値　real x 以下の最大の整数
- 使用例　`floor(-1.2) → −2`
- 注意　負数でも小さい側。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L601) / [実装 `floor`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L553)

<a id="operations-index-bang"></a>

## index!

- 書式　`index!(items, index)`
- 引数
  - `items`（配列） 対象
  - `index`（real） 0始まりの整数添字
- 処理　書き込み用の添字演算で指定位置を参照する。
- 戻り値　要素と同型 指定位置の値
- 注意　非配列、小数、負数、長さ以上の添字はエラー。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L611) / [実装 `index_writable`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L326)

<a id="operations-index_"></a>

## index_

- 書式　`index_(items, index)`
- 引数
  - `items`（配列） 対象
  - `index`（real） 0始まりの整数添字
- 処理　指定した位置の要素を読み出す。
- 戻り値　要素と同型 指定位置の値
- 使用例　`items[0]`
- 注意　非配列、小数、負数、長さ以上の添字はエラー。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L610) / [実装 `index`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L288)

<a id="operations-length"></a>

## length

- 書式　`length(items)`
- 引数
  - `items`（配列） 要素数を調べる配列
- 処理　配列の長さを取得する。
- 戻り値　real 要素数
- 使用例　`length("abc") → 3`
- 注意　多次元配列では外側の長さ。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L592) / [実装 `length`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L282)

<a id="operations-modc"></a>

## modc

- 書式　`modc(x, y)`
- 引数
  - `x`（real） 被除数
  - `y`（real） 除数（0以外）
- 処理　商をゼロ方向に丸めて剰余を求める。
- 戻り値　real 剰余
- 使用例　`modc(-5, 3) → −2`
- 注意　ゼロ以外の結果は被除数と同符号。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L608) / [実装 `modc`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L126)

<a id="operations-multiply"></a>

## multiply

- 書式　`multiply(a, b)`
- 引数
  - `a`（real） 左辺
  - `b`（real） 右辺
- 処理　2数を掛ける。
- 戻り値　real 積
- 使用例　`2 * 3 → 6`
- 注意　配列の要素別処理は行わない。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L605) / [実装 `multiply`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L100)

<a id="operations-negative"></a>

## negative

- 書式　`negative(x)`
- 引数
  - `x`（real） 対象値
- 処理　数の符号を反転する。
- 戻り値　real 加法逆元
- 使用例　`-(3) → −3`
- 注意　単項の負号に対応する。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L594) / [実装 `negative`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L136)

<a id="operations-not"></a>

## not

- 書式　`not(x)`
- 引数
  - `x`（boolean） 真偽値
- 処理　論理値を反転する。
- 戻り値　boolean 入力の否定
- 注意　true と false が入れ替わる。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L593) / [実装 `not_`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L277)

<a id="operations-power"></a>

## power

- 書式　`power(base, exponent)`
- 引数
  - `base`（real） 底
  - `exponent`（real） 指数
- 処理　底を指定の指数で累乗する。
- 戻り値　real 累乗値
- 使用例　`2 ^ 3 → 8`
- 注意　負の底と非整数指数の組合せを避ける。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L609) / [実装 `power`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L144)

<a id="operations-predecessor"></a>

## predecessor

- 書式　`predecessor(x)`
- 引数
  - `x`（real・char・boolean） 元の値
- 処理　数値なら1を引き、文字なら符号単位を1減らし、真偽値ならfalseにする。
- 戻り値　入力と同型 直前の値
- 注意　配列などはエラー。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L595) / [実装 `predecessor`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L202)

<a id="operations-remainder"></a>

## remainder

- 書式　`remainder(x, y)`
- 引数
  - `x`（real） 被除数
  - `y`（real） 除数（0以外）
- 処理　絶対値の剰余に x の符号を付け、符号区分が違えば y を加える。
- 戻り値　real 補正後の剰余
- 使用例　`remainder(-6, 3) → 3`
- 注意　0は非負として扱う。負数と正数の割り切れる組でも補正する。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L607) / [実装 `remainder`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L116)

<a id="operations-round"></a>

## round

- 書式　`round(x)`
- 引数
  - `x`（real） 丸める値
- 処理　0.5 を加えて床関数を適用する。
- 戻り値　real 最寄りの整数
- 使用例　`round(-1.5) → −1`
- 注意　中間値は正の方向に丸める。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L597) / [実装 `round`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L526)

<a id="operations-slice"></a>

## slice

- 書式　`slice(items, start, end)`
- 引数
  - `items`（配列） 対象
  - `start`（real） 開始位置（0始まりの整数）
  - `end`（real） 終了位置（含まない整数）
- 処理　開始位置から終了位置の直前までを順に取り出す。
- 戻り値　配列 抜き出した部分
- 使用例　`slice("abc", 0, 2) → "ab"`
- 注意　0 ≤ start ≤ end ≤ 長さ。違反はエラー。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L612) / [実装 `slice`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L365)

<a id="operations-subtract"></a>

## subtract

- 書式　`subtract(a, b)`
- 引数
  - `a`（realまたは配列） 左辺
  - `b`（realまたは配列） 右辺
- 処理　左辺から右辺を引く。配列なら要素ごとに再帰的に引く。
- 戻り値　realまたは配列 差
- 使用例　`2 - 3 → −1`
- 注意　配列同士の型や長さが違うとエラー。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L604) / [実装 `subtract`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L65)

<a id="operations-successor"></a>

## successor

- 書式　`successor(x)`
- 引数
  - `x`（real・char・boolean） 元の値
- 処理　数値なら1を足し、文字なら符号単位を1増やし、真偽値ならtrueにする。
- 戻り値　入力と同型 直後の値
- 注意　配列などはエラー。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L596) / [実装 `successor`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L230)

<a id="operations-trunc"></a>

## trunc

- 書式　`trunc(x)`
- 引数
  - `x`（real） 丸める値
- 処理　小数部をゼロ方向に切り捨てる。
- 戻り値　real 整数部
- 使用例　`trunc(-1.9) → −1`
- 注意　truncate と同じ処理。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L598) / [実装 `truncate`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L535)

<a id="operations-truncate"></a>

## truncate

- 書式　`truncate(x)`
- 引数
  - `x`（real） 丸める値
- 処理　小数部をゼロ方向に切り捨てる。
- 戻り値　real 整数部
- 使用例　`truncate(-1.9) → −1`
- 注意　負数では floor と異なる場合がある。
- 根拠　[登録 operations](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L599) / [実装 `truncate`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/Script.cpp#L535)
