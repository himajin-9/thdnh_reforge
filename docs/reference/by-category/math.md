# 数学系

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`absolute`](#operations-absolute)
- [`ceil`](#operations-ceil)
- [`floor`](#operations-floor)
- [`modc`](#operations-modc)
- [`round`](#operations-round)
- [`trunc`](#operations-trunc)
- [`truncate`](#operations-truncate)
- [`acos`](#commonFunction-acos)
- [`asin`](#commonFunction-asin)
- [`atan`](#commonFunction-atan)
- [`atan2`](#commonFunction-atan2)
- [`cos`](#commonFunction-cos)
- [`log`](#commonFunction-log)
- [`log10`](#commonFunction-log10)
- [`max`](#commonFunction-max)
- [`min`](#commonFunction-min)
- [`rand`](#commonFunction-rand)
- [`sin`](#commonFunction-sin)
- [`tan`](#commonFunction-tan)

<a id="operations-absolute"></a>

## absolute（引数：1）

- 書式　`absolute(x)`

**引数**

1. `x`（real）対象値

- 処理　絶対値を求める。
- 戻り値　real 符号を除いた大きさ
- 注意　有限の入力では0以上。
- 使用例　`absolute(-2) → 2`
- 対応元　[operations](../operations.md#operations-absolute)

---

<a id="commonFunction-acos"></a>

## acos（引数：1）

- 書式　`acos(x)`

**引数**

1. `x`（real）余弦値（−1～1）

- 処理　逆余弦を度に変換する。
- 戻り値　real 0～180度
- 注意　範囲外の値を補正しない。
- 使用例　`acos(0) → 約90`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-acos)

---

<a id="commonFunction-asin"></a>

## asin（引数：1）

- 書式　`asin(x)`

**引数**

1. `x`（real）正弦値（−1～1）

- 処理　逆正弦を度に変換する。
- 戻り値　real −90～90度
- 注意　範囲外の値を補正しない。
- 使用例　`asin(1) → 約90`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-asin)

---

<a id="commonFunction-atan"></a>

## atan（引数：1）

- 書式　`atan(x)`

**引数**

1. `x`（real）傾き

- 処理　逆正接を度に変換する。
- 戻り値　real 有限の入力で−90度より大きく90度未満
- 注意　象限も必要なら atan2 を使う。
- 使用例　`atan(1) → 約45`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-atan)

---

<a id="commonFunction-atan2"></a>

## atan2（引数：2）

- 書式　`atan2(y, x)`

**引数**

1. `y`（real）縦成分
2. `x`（real）横成分

- 処理　両成分の符号から象限を決めて偏角を求める。
- 戻り値　real −180～180度
- 注意　縦成分が先。原点の方向は定まらない。
- 使用例　`atan2(1, 0) → 約90`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-atan2)

---

<a id="operations-ceil"></a>

## ceil（引数：1）

- 書式　`ceil(x)`

**引数**

1. `x`（real）丸める値

- 処理　正の無限大方向に丸める。
- 戻り値　real x 以上の最小の整数
- 注意　負数でも大きい側。
- 使用例　`ceil(-1.2) → −1`
- 対応元　[operations](../operations.md#operations-ceil)

---

<a id="commonFunction-cos"></a>

## cos（引数：1）

- 書式　`cos(angle)`

**引数**

1. `angle`（real）角度（度）

- 処理　ラジアンに変換して余弦を求める。
- 戻り値　real −1～1
- 注意　浮動小数点の誤差を含む。
- 使用例　`cos(180) → 約−1`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-cos)

---

<a id="operations-floor"></a>

## floor（引数：1）

- 書式　`floor(x)`

**引数**

1. `x`（real）丸める値

- 処理　負の無限大方向に丸める。
- 戻り値　real x 以下の最大の整数
- 注意　負数でも小さい側。
- 使用例　`floor(-1.2) → −2`
- 対応元　[operations](../operations.md#operations-floor)

---

<a id="commonFunction-log"></a>

## log（引数：1）

- 書式　`log(x)`

**引数**

1. `x`（real）正の数

- 処理　自然対数を求める。
- 戻り値　real 底が e の対数
- 注意　0以下を補正しない。
- 使用例　`log(1) → 0`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-log)

---

<a id="commonFunction-log10"></a>

## log10（引数：1）

- 書式　`log10(x)`

**引数**

1. `x`（real）正の数

- 処理　常用対数を求める。
- 戻り値　real 底が10の対数
- 注意　0以下を補正しない。
- 使用例　`log10(100) → 約2`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-log10)

---

<a id="commonFunction-max"></a>

## max（引数：2）

- 書式　`max(a, b)`

**引数**

1. `a`（real）比較する値
2. `b`（real）比較する値

- 処理　a が b 以上なら a を、それ以外では b を選ぶ。
- 戻り値　real 大きい方の値
- 注意　同値なら第1引数。
- 使用例　`max(3, 2) → 3`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-max)

---

<a id="commonFunction-min"></a>

## min（引数：2）

- 書式　`min(a, b)`

**引数**

1. `a`（real）比較する値
2. `b`（real）比較する値

- 処理　a が b 以下なら a を、それ以外では b を選ぶ。
- 戻り値　real 小さい方の値
- 注意　同値なら第1引数。
- 使用例　`min(3, 2) → 2`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-min)

---

<a id="operations-modc"></a>

## modc（引数：2）

- 書式　`modc(x, y)`

**引数**

1. `x`（real）被除数
2. `y`（real）除数（0以外）

- 処理　商をゼロ方向に丸めて剰余を求める。
- 戻り値　real 剰余
- 注意　ゼロ以外の結果は被除数と同符号。
- 使用例　`modc(-5, 3) → −2`
- 対応元　[operations](../operations.md#operations-modc)

---

<a id="commonFunction-rand"></a>

## rand（引数：2）

- 書式　`rand(min, max)`

**引数**

1. `min`（real）下限
2. `max`（real）上限

- 処理　メインスレッドで乱数を生成し、指定区間に変換する。
- 戻り値　real 両端を含み得る乱数
- 注意　上下逆なら交換。同値なら乱数を消費せずその値を返す。
- 使用例　`rand(5, 5) → 5`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-rand)

---

<a id="operations-round"></a>

## round（引数：1）

- 書式　`round(x)`

**引数**

1. `x`（real）丸める値

- 処理　0.5 を加えて床関数を適用する。
- 戻り値　real 最寄りの整数
- 注意　中間値は正の方向に丸める。
- 使用例　`round(-1.5) → −1`
- 対応元　[operations](../operations.md#operations-round)

---

<a id="commonFunction-sin"></a>

## sin（引数：1）

- 書式　`sin(angle)`

**引数**

1. `angle`（real）角度（度）

- 処理　ラジアンに変換して正弦を求める。
- 戻り値　real −1～1
- 注意　浮動小数点の誤差を含む。
- 使用例　`sin(90) → 約1`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-sin)

---

<a id="commonFunction-tan"></a>

## tan（引数：1）

- 書式　`tan(angle)`

**引数**

1. `angle`（real）角度（度）

- 処理　ラジアンに変換して正接を求める。
- 戻り値　real 正接
- 注意　90度の奇数倍では数学的に未定義。
- 使用例　`tan(45) → 約1`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-tan)

---

<a id="operations-trunc"></a>

## trunc（引数：1）

- 書式　`trunc(x)`

**引数**

1. `x`（real）丸める値

- 処理　小数部をゼロ方向に切り捨てる。
- 戻り値　real 整数部
- 注意　truncate と同じ処理。
- 使用例　`trunc(-1.9) → −1`
- 対応元　[operations](../operations.md#operations-trunc)

---

<a id="operations-truncate"></a>

## truncate（引数：1）

- 書式　`truncate(x)`

**引数**

1. `x`（real）丸める値

- 処理　小数部をゼロ方向に切り捨てる。
- 戻り値　real 整数部
- 注意　負数では floor と異なる場合がある。
- 使用例　`truncate(-1.9) → −1`
- 対応元　[operations](../operations.md#operations-truncate)

---

