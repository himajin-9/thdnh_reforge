# 文字列・配列操作

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`append`](#operations-append)
- [`erase`](#operations-erase)
- [`length`](#operations-length)
- [`slice`](#operations-slice)
- [`IntToString`](#commonFunction-IntToString)
- [`SplitString`](#commonFunction-SplitString)
- [`ToString`](#commonFunction-ToString)
- [`TrimString`](#commonFunction-TrimString)
- [`atoi`](#commonFunction-atoi)
- [`ator`](#commonFunction-ator)
- [`itoa`](#commonFunction-itoa)
- [`rtoa`](#commonFunction-rtoa)
- [`rtos`](#commonFunction-rtos)
- [`vtos`](#commonFunction-vtos)
- [`InstallFont`](#dxFunction-InstallFont)

<a id="operations-append"></a>

## append（引数：2）

- 書式　`append(items, item)`

**引数**

1. `items`（配列）対象
2. `item`（要素と同型）追加する値

- 処理　末尾に1要素を加える。
- 戻り値　配列 追加後の並び
- 注意　空でない配列で要素の型が異なるとエラー。
- 使用例　`append([1], 2) → [1, 2]`
- 対応元　[operations](../operations.md#operations-append)

---

<a id="commonFunction-atoi"></a>

## atoi（引数：1）

- 書式　`atoi(text)`

**引数**

1. `text`（string）十進整数の文字列

- 処理　先頭から符号付き64ビット整数として読み取る。
- 戻り値　real 読み取った整数
- 注意　変換できないと0。数値の後ろの文字を無視する。
- 使用例　`atoi("42px") → 42`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-atoi)

---

<a id="commonFunction-ator"></a>

## ator（引数：1）

- 書式　`ator(text)`

**引数**

1. `text`（string）数値の文字列

- 処理　先頭から倍精度の数として読み取る。
- 戻り値　real 読み取った値
- 注意　変換できないと0。末尾の非数値部分を無視する。
- 使用例　`ator("1.5x") → 1.5`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-ator)

---

<a id="operations-erase"></a>

## erase（引数：2）

- 書式　`erase(items, index)`

**引数**

1. `items`（配列）対象
2. `index`（real）0始まりの整数添字

- 処理　指定位置の1要素を除いて順に並べる。
- 戻り値　配列 除去後の並び
- 注意　非配列、小数、負数、長さ以上の添字はエラー。
- 使用例　`erase("abc", 1) → "ac"`
- 対応元　[operations](../operations.md#operations-erase)

---

<a id="dxFunction-InstallFont"></a>

## InstallFont（引数：1）

- 書式　`InstallFont(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　フォントファイルをテキスト描画部に追加する。
- 戻り値　boolean 成功ならtrue。描画部なし、読込失敗時はfalse。
- 注意　捕捉した読込例外やメモリ不足はログに記録される。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-InstallFont)

---

<a id="commonFunction-IntToString"></a>

## IntToString（引数：1）

- 書式　`IntToString(x)`

**引数**

1. `x`（real）符号付き64ビット整数に変換できる数

- 処理　小数部をゼロ方向に切り捨てて十進表記にする。
- 戻り値　string 整数文字列
- 注意　変換不可なら "error format"。
- 使用例　`IntToString(-2.8) → "-2"`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-IntToString)

---

<a id="commonFunction-itoa"></a>

## itoa（引数：1）

- 書式　`itoa(x)`

**引数**

1. `x`（real）符号付き64ビット整数に変換できる数

- 処理　IntToString に委譲する。
- 戻り値　string 整数文字列
- 注意　変換不可なら "error format"。
- 使用例　`itoa(12) → "12"`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-itoa)

---

<a id="operations-length"></a>

## length（引数：1）

- 書式　`length(items)`

**引数**

1. `items`（配列）要素数を調べる配列

- 処理　配列の長さを取得する。
- 戻り値　real 要素数
- 注意　多次元配列では外側の長さ。
- 使用例　`length("abc") → 3`
- 対応元　[operations](../operations.md#operations-length)

---

<a id="commonFunction-rtoa"></a>

## rtoa（引数：1）

- 書式　`rtoa(x)`

**引数**

1. `x`（real）変換する数値

- 処理　倍精度に変換して標準の十進文字列にする。
- 戻り値　string 数値の表記
- 注意　小数桁数の指定はできない。
- 対応元　[commonFunction](../commonFunction.md#commonFunction-rtoa)

---

<a id="commonFunction-rtos"></a>

## rtos（引数：2）

- 書式　`rtos(format, x)`

**引数**

1. `format`（string）0・#・小数点で指定する書式
2. `x`（real）対象値

- 処理　小数点前の0の個数をゼロ埋め最小幅に、ない場合は#の個数を空白埋め最小幅にする。小数点後の0の個数で精度を決める。
- 戻り値　string 固定小数点表記
- 注意　幅指定がなければ空文字列。小数点の重複やマルチバイトの先頭バイトで "error format"。
- 使用例　`rtos("0.00", 1.5) → "1.50"`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-rtos)

---

<a id="operations-slice"></a>

## slice（引数：3）

- 書式　`slice(items, start, end)`

**引数**

1. `items`（配列）対象
2. `start`（real）開始位置（0始まりの整数）
3. `end`（real）終了位置（含まない整数）

- 処理　開始位置から終了位置の直前までを順に取り出す。
- 戻り値　配列 抜き出した部分
- 注意　0 ≤ start ≤ end ≤ 長さ。違反はエラー。
- 使用例　`slice("abc", 0, 2) → "ab"`
- 対応元　[operations](../operations.md#operations-slice)

---

<a id="commonFunction-SplitString"></a>

## SplitString（引数：2）

- 書式　`SplitString(text, delimiters)`

**引数**

1. `text`（string）分割元
2. `delimiters`（string）区切り文字の集合

- 処理　第2引数の各文字を区切りにして分割する。
- 戻り値　string配列 空でない各部分
- 注意　連続区切りと先頭・末尾の空要素は省く。
- 使用例　`SplitString("a,,b", ",") → ["a", "b"]`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-SplitString)

---

<a id="commonFunction-ToString"></a>

## ToString（引数：1）

- 書式　`ToString(x)`

**引数**

1. `x`（任意）文字列に変換する値

- 処理　スクリプトの文字列変換を適用する。
- 戻り値　string 変換結果
- 注意　整数表記に限定するには IntToString を使う。
- 使用例　`ToString("abc") → "abc"`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-ToString)

---

<a id="commonFunction-TrimString"></a>

## TrimString（引数：1）

- 書式　`TrimString(text)`

**引数**

1. `text`（string）整形する文字列

- 処理　左端の半角空白とタブ、右端の半角空白・タブ・改行・復帰・NULを除く。
- 戻り値　string 整形結果
- 注意　除去後に文字が残らない場合は元の文字列を返す。
- 使用例　`TrimString("  a ") → "a"`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-TrimString)

---

<a id="commonFunction-vtos"></a>

## vtos（引数：2）

- 書式　`vtos(format, item)`

**引数**

1. `format`（string）任意の負号、必須の幅、任意の小数精度、末尾のd・f・s
2. `item`（realまたはstring）dは整数、fは実数、sは文字列

- 処理　書式の先頭に%を補い1個の値を整形する。
- 戻り値　string 整形結果
- 注意　書式不正または符号付き64ビット整数への変換失敗は "error format"。
- 使用例　`vtos("03d", 7) → "007"`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-vtos)

---

