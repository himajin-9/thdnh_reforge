# 演算と配列（26件）

[関数索引](functions.md)

<a id="operations-absolute"></a>

## absolute

- 書式　`absolute(x)`
- `x`（real）対象値
- 処理　絶対値を求める。
- 戻り値　real 符号を除いた大きさ
- 注意　有限の入力では0以上。
- 使用例　`absolute(-2) → 2`

<a id="operations-add"></a>

## add（内部演算）

- `a`（realまたは配列）左辺
- `b`（realまたは配列）右辺
- 処理　数値を加算し、配列なら要素ごとに再帰的に加算する。
- 戻り値　realまたは配列 和
- 注意　配列同士の型や長さが違うとエラー。

<a id="operations-append"></a>

## append

- 書式　`append(items, item)`
- `items`（配列）対象
- `item`（要素と同型）追加する値
- 処理　末尾に1要素を加える。
- 戻り値　配列 追加後の並び
- 注意　空でない配列で要素の型が異なるとエラー。
- 使用例　`append([1], 2) → [1, 2]`

<a id="operations-assert"></a>

## assert

- 書式　`assert(condition, message)`
- `condition`（boolean）検査する条件
- `message`（string）失敗時のメッセージ
- 処理　条件が偽なら指定したメッセージでエラーを起こす。
- 戻り値　返却なし
- 注意　真なら何もしない。
- 使用例　`assert(1 == 1, "不一致")`

<a id="operations-ceil"></a>

## ceil

- 書式　`ceil(x)`
- `x`（real）丸める値
- 処理　正の無限大方向に丸める。
- 戻り値　real x 以上の最小の整数
- 注意　負数でも大きい側。
- 使用例　`ceil(-1.2) → −1`

<a id="operations-compare"></a>

## compare（内部演算）

- `a`（比較可能な値）左辺
- `b`（同じ型の値）右辺
- 処理　数・文字・真偽値を比較する。配列は先頭から再帰的に比較し、共通部分が一致すれば長さを比べる。
- 戻り値　real 左辺が小さければ−1、等しければ0、大きければ1
- 注意　型不一致はエラー。

<a id="operations-concatenate"></a>

## concatenate（内部演算）

- `a`（配列）先頭側
- `b`（配列）末尾側
- 処理　第1配列の後ろに第2配列の要素を順に連結する。
- 戻り値　配列 連結結果
- 注意　両方が空でなく型が異なるとエラー。

<a id="operations-divide"></a>

## divide（内部演算）

- `a`（real）被除数
- `b`（real）除数（0以外）
- 処理　a を b で割る。
- 戻り値　real 商
- 注意　ゼロ除算の事前検査はない。

<a id="operations-erase"></a>

## erase

- 書式　`erase(items, index)`
- `items`（配列）対象
- `index`（real）0始まりの整数添字
- 処理　指定位置の1要素を除いて順に並べる。
- 戻り値　配列 除去後の並び
- 注意　非配列、小数、負数、長さ以上の添字はエラー。
- 使用例　`erase("abc", 1) → "ac"`

<a id="operations-floor"></a>

## floor

- 書式　`floor(x)`
- `x`（real）丸める値
- 処理　負の無限大方向に丸める。
- 戻り値　real x 以下の最大の整数
- 注意　負数でも小さい側。
- 使用例　`floor(-1.2) → −2`

<a id="operations-index-bang"></a>

## index!（内部演算）

- `items`（配列）対象
- `index`（real）0始まりの整数添字
- 処理　書き込み用の添字演算で指定位置を参照する。
- 戻り値　要素と同型 指定位置の値
- 注意　非配列、小数、負数、長さ以上の添字はエラー。

<a id="operations-index_"></a>

## index_（内部演算）

- `items`（配列）対象
- `index`（real）0始まりの整数添字
- 処理　指定した位置の要素を読み出す。
- 戻り値　要素と同型 指定位置の値
- 注意　非配列、小数、負数、長さ以上の添字はエラー。

<a id="operations-length"></a>

## length

- 書式　`length(items)`
- `items`（配列）要素数を調べる配列
- 処理　配列の長さを取得する。
- 戻り値　real 要素数
- 注意　多次元配列では外側の長さ。
- 使用例　`length("abc") → 3`

<a id="operations-modc"></a>

## modc

- 書式　`modc(x, y)`
- `x`（real）被除数
- `y`（real）除数（0以外）
- 処理　商をゼロ方向に丸めて剰余を求める。
- 戻り値　real 剰余
- 注意　ゼロ以外の結果は被除数と同符号。
- 使用例　`modc(-5, 3) → −2`

<a id="operations-multiply"></a>

## multiply（内部演算）

- `a`（real）左辺
- `b`（real）右辺
- 処理　2数を掛ける。
- 戻り値　real 積
- 注意　配列の要素別処理は行わない。

<a id="operations-negative"></a>

## negative（内部演算）

- `x`（real）対象値
- 処理　数の符号を反転する。
- 戻り値　real 加法逆元
- 注意　単項の負号に対応する。

<a id="operations-not"></a>

## not（内部演算）

- `x`（boolean）真偽値
- 処理　論理値を反転する。
- 戻り値　boolean 入力の否定
- 注意　true と false が入れ替わる。

<a id="operations-power"></a>

## power（内部演算）

- `base`（real）底
- `exponent`（real）指数
- 処理　底を指定の指数で累乗する。
- 戻り値　real 累乗値
- 注意　負の底と非整数指数の組合せを避ける。

<a id="operations-predecessor"></a>

## predecessor（内部演算）

- `x`（real・char・boolean）元の値
- 処理　数値なら1を引き、文字なら符号単位を1減らし、真偽値ならfalseにする。
- 戻り値　入力と同型 直前の値
- 注意　配列などはエラー。

<a id="operations-remainder"></a>

## remainder（内部演算）

- `x`（real）被除数
- `y`（real）除数（0以外）
- 処理　絶対値の剰余に x の符号を付け、符号区分が違えば y を加える。
- 戻り値　real 補正後の剰余
- 注意　0は非負として扱う。負数と正数の割り切れる組でも補正する。

<a id="operations-round"></a>

## round

- 書式　`round(x)`
- `x`（real）丸める値
- 処理　0.5 を加えて床関数を適用する。
- 戻り値　real 最寄りの整数
- 注意　中間値は正の方向に丸める。
- 使用例　`round(-1.5) → −1`

<a id="operations-slice"></a>

## slice

- 書式　`slice(items, start, end)`
- `items`（配列）対象
- `start`（real）開始位置（0始まりの整数）
- `end`（real）終了位置（含まない整数）
- 処理　開始位置から終了位置の直前までを順に取り出す。
- 戻り値　配列 抜き出した部分
- 注意　0 ≤ start ≤ end ≤ 長さ。違反はエラー。
- 使用例　`slice("abc", 0, 2) → "ab"`

<a id="operations-subtract"></a>

## subtract（内部演算）

- `a`（realまたは配列）左辺
- `b`（realまたは配列）右辺
- 処理　左辺から右辺を引く。配列なら要素ごとに再帰的に引く。
- 戻り値　realまたは配列 差
- 注意　配列同士の型や長さが違うとエラー。

<a id="operations-successor"></a>

## successor（内部演算）

- `x`（real・char・boolean）元の値
- 処理　数値なら1を足し、文字なら符号単位を1増やし、真偽値ならtrueにする。
- 戻り値　入力と同型 直後の値
- 注意　配列などはエラー。

<a id="operations-trunc"></a>

## trunc

- 書式　`trunc(x)`
- `x`（real）丸める値
- 処理　小数部をゼロ方向に切り捨てる。
- 戻り値　real 整数部
- 注意　truncate と同じ処理。
- 使用例　`trunc(-1.9) → −1`

<a id="operations-truncate"></a>

## truncate

- 書式　`truncate(x)`
- `x`（real）丸める値
- 処理　小数部をゼロ方向に切り捨てる。
- 戻り値　real 整数部
- 注意　負数では floor と異なる場合がある。
- 使用例　`truncate(-1.9) → −1`
