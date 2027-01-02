# 内部演算（直接呼出し用ではない）

[機能別索引](README.md) · [名前順索引](../functions.md)

この章はコンパイラの演算説明用です。通常の公開関数ではありません。

## 関数一覧

- [`add`](#operations-add)
- [`compare`](#operations-compare)
- [`concatenate`](#operations-concatenate)
- [`divide`](#operations-divide)
- [`index!`](#operations-index-bang)
- [`index_`](#operations-index_)
- [`multiply`](#operations-multiply)
- [`negative`](#operations-negative)
- [`not`](#operations-not)
- [`power`](#operations-power)
- [`predecessor`](#operations-predecessor)
- [`remainder`](#operations-remainder)
- [`subtract`](#operations-subtract)
- [`successor`](#operations-successor)

<a id="operations-add"></a>

## add（内部演算）（引数：2）


**引数**

1. `a`（realまたは配列）左辺
2. `b`（realまたは配列）右辺

- 処理　数値を加算し、配列なら要素ごとに再帰的に加算する。
- 戻り値　realまたは配列 和
- 注意　配列同士の型や長さが違うとエラー。
- 対応元　[operations](../operations.md#operations-add)

---

<a id="operations-compare"></a>

## compare（内部演算）（引数：2）


**引数**

1. `a`（比較可能な値）左辺
2. `b`（同じ型の値）右辺

- 処理　数・文字・真偽値を比較する。配列は先頭から再帰的に比較し、共通部分が一致すれば長さを比べる。
- 戻り値　real 左辺が小さければ−1、等しければ0、大きければ1
- 注意　型不一致はエラー。
- 対応元　[operations](../operations.md#operations-compare)

---

<a id="operations-concatenate"></a>

## concatenate（内部演算）（引数：2）


**引数**

1. `a`（配列）先頭側
2. `b`（配列）末尾側

- 処理　第1配列の後ろに第2配列の要素を順に連結する。
- 戻り値　配列 連結結果
- 注意　両方が空でなく型が異なるとエラー。
- 対応元　[operations](../operations.md#operations-concatenate)

---

<a id="operations-divide"></a>

## divide（内部演算）（引数：2）


**引数**

1. `a`（real）被除数
2. `b`（real）除数（0以外）

- 処理　a を b で割る。
- 戻り値　real 商
- 注意　ゼロ除算の事前検査はない。
- 対応元　[operations](../operations.md#operations-divide)

---

<a id="operations-index_"></a>

## index_（内部演算）（引数：2）


**引数**

1. `items`（配列）対象
2. `index`（real）0始まりの整数添字

- 処理　指定した位置の要素を読み出す。
- 戻り値　要素と同型 指定位置の値
- 注意　非配列、小数、負数、長さ以上の添字はエラー。
- 対応元　[operations](../operations.md#operations-index_)

---

<a id="operations-index-bang"></a>

## index!（内部演算）（引数：2）


**引数**

1. `items`（配列）対象
2. `index`（real）0始まりの整数添字

- 処理　書き込み用の添字演算で指定位置を参照する。
- 戻り値　要素と同型 指定位置の値
- 注意　非配列、小数、負数、長さ以上の添字はエラー。
- 対応元　[operations](../operations.md#operations-index-bang)

---

<a id="operations-multiply"></a>

## multiply（内部演算）（引数：2）


**引数**

1. `a`（real）左辺
2. `b`（real）右辺

- 処理　2数を掛ける。
- 戻り値　real 積
- 注意　配列の要素別処理は行わない。
- 対応元　[operations](../operations.md#operations-multiply)

---

<a id="operations-negative"></a>

## negative（内部演算）（引数：1）


**引数**

1. `x`（real）対象値

- 処理　数の符号を反転する。
- 戻り値　real 加法逆元
- 注意　単項の負号に対応する。
- 対応元　[operations](../operations.md#operations-negative)

---

<a id="operations-not"></a>

## not（内部演算）（引数：1）


**引数**

1. `x`（boolean）真偽値

- 処理　論理値を反転する。
- 戻り値　boolean 入力の否定
- 注意　true と false が入れ替わる。
- 対応元　[operations](../operations.md#operations-not)

---

<a id="operations-power"></a>

## power（内部演算）（引数：2）


**引数**

1. `base`（real）底
2. `exponent`（real）指数

- 処理　底を指定の指数で累乗する。
- 戻り値　real 累乗値
- 注意　負の底と非整数指数の組合せを避ける。
- 対応元　[operations](../operations.md#operations-power)

---

<a id="operations-predecessor"></a>

## predecessor（内部演算）（引数：1）


**引数**

1. `x`（real・char・boolean）元の値

- 処理　数値なら1を引き、文字なら符号単位を1減らし、真偽値ならfalseにする。
- 戻り値　入力と同型 直前の値
- 注意　配列などはエラー。
- 対応元　[operations](../operations.md#operations-predecessor)

---

<a id="operations-remainder"></a>

## remainder（内部演算）（引数：2）


**引数**

1. `x`（real）被除数
2. `y`（real）除数（0以外）

- 処理　絶対値の剰余に x の符号を付け、符号区分が違えば y を加える。
- 戻り値　real 補正後の剰余
- 注意　0は非負として扱う。負数と正数の割り切れる組でも補正する。
- 対応元　[operations](../operations.md#operations-remainder)

---

<a id="operations-subtract"></a>

## subtract（内部演算）（引数：2）


**引数**

1. `a`（realまたは配列）左辺
2. `b`（realまたは配列）右辺

- 処理　左辺から右辺を引く。配列なら要素ごとに再帰的に引く。
- 戻り値　realまたは配列 差
- 注意　配列同士の型や長さが違うとエラー。
- 対応元　[operations](../operations.md#operations-subtract)

---

<a id="operations-successor"></a>

## successor（内部演算）（引数：1）


**引数**

1. `x`（real・char・boolean）元の値

- 処理　数値なら1を足し、文字なら符号単位を1増やし、真偽値ならtrueにする。
- 戻り値　入力と同型 直後の値
- 注意　配列などはエラー。
- 対応元　[operations](../operations.md#operations-successor)

---

