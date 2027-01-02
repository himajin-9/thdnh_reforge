# 敵関連

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`GetAllEnemyID`](#stgFunction-GetAllEnemyID)
- [`GetAllEnemyIntersectionPosition`](#stgFunction-GetAllEnemyIntersectionPosition)
- [`GetEnemyBossObjectID`](#stgFunction-GetEnemyBossObjectID)
- [`GetEnemyBossSceneObjectID`](#stgFunction-GetEnemyBossSceneObjectID)
- [`GetEnemyIntersectionPosition`](#stgFunction-GetEnemyIntersectionPosition)
- [`GetEnemyIntersectionPositionByIdA1`](#stgFunction-GetEnemyIntersectionPositionByIdA1)
- [`GetEnemyIntersectionPositionByIdA2`](#stgFunction-GetEnemyIntersectionPositionByIdA2)
- [`GetIntersectionRegistedEnemyID`](#stgFunction-GetIntersectionRegistedEnemyID)
- [`LoadEnemyShotData`](#stgFunction-LoadEnemyShotData)
- [`ReloadEnemyShotData`](#stgFunction-ReloadEnemyShotData)

<a id="stgFunction-GetAllEnemyID"></a>

## GetAllEnemyID（引数：0）

- 書式　`GetAllEnemyID()`

**引数：** なし


- 処理　敵管理リストから削除済みの敵を除いて列挙する。
- 戻り値　real配列 敵ID一覧。該当なしなら空配列。
- 注意　当たり判定の有無は問わない。
- 使用例　`GetAllEnemyID()`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetAllEnemyID)

---

<a id="stgFunction-GetAllEnemyIntersectionPosition"></a>

## GetAllEnemyIntersectionPosition（引数：0）

- 書式　`GetAllEnemyIntersectionPosition()`

**引数：** なし


- 処理　敵の登録済み判定点を登録リスト順に列挙する。
- 戻り値　real二次元配列 各点は [X, Y]（px）。該当なしなら空配列。
- 注意　敵の原点とは異なる場合がある。
- 使用例　`GetAllEnemyIntersectionPosition()`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetAllEnemyIntersectionPosition)

---

<a id="stgFunction-GetEnemyBossObjectID"></a>

## GetEnemyBossObjectID（引数：0）

- 書式　`GetEnemyBossObjectID()`

**引数：** なし


- 処理　ボスシーンの進行中データから削除済みを除いて敵を列挙する。
- 戻り値　real配列 ボスの敵ID一覧。シーンや進行中データがなければ空配列。
- 注意　ボスが1体でも配列になる。
- 使用例　`GetEnemyBossObjectID()`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetEnemyBossObjectID)

---

<a id="stgFunction-GetEnemyBossSceneObjectID"></a>

## GetEnemyBossSceneObjectID（引数：0）

- 書式　`GetEnemyBossSceneObjectID()`

**引数：** なし


- 処理　敵管理側のボスシーンを参照する。
- 戻り値　real ボスシーンID。未登録または削除済みなら−1。
- 注意　個々のボスIDは GetEnemyBossObjectID で得る。
- 使用例　`GetEnemyBossSceneObjectID()`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetEnemyBossSceneObjectID)

---

<a id="stgFunction-GetEnemyIntersectionPosition"></a>

## GetEnemyIntersectionPosition（引数：3）

- 書式　`GetEnemyIntersectionPosition(x, y, count)`

**引数**

1. `x`（real）中心X（px、整数）
2. `y`（real）中心Y（px、整数）
3. `count`（real）最大取得件数（整数）

- 処理　指定点に近い順に登録済みの敵判定点を最大件数まで抽出する。
- 戻り値　real二次元配列 各点は [X, Y]（px）。該当なしなら空配列。
- 注意　引数は32ビット整数に制限する。件数が0以下なら空配列。等距離では登録順を優先する。
- 使用例　`GetEnemyIntersectionPosition(192, 224, 3)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetEnemyIntersectionPosition)

---

<a id="stgFunction-GetEnemyIntersectionPositionByIdA1"></a>

## GetEnemyIntersectionPositionByIdA1（引数：1）

- 書式　`GetEnemyIntersectionPositionByIdA1(id)`

**引数**

1. `id`（real）敵オブジェクトID

- 処理　指定した敵の判定点を敵の位置に近い順に取得する。
- 戻り値　real二次元配列 各点は [X, Y]（px）。該当なしなら空配列。
- 注意　敵が無効なら空配列。比較の基準座標は整数化し、等距離では最後に登録された点だけを残す。
- 使用例　`GetEnemyIntersectionPositionByIdA1(id)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetEnemyIntersectionPositionByIdA1)

---

<a id="stgFunction-GetEnemyIntersectionPositionByIdA2"></a>

## GetEnemyIntersectionPositionByIdA2（引数：3）

- 書式　`GetEnemyIntersectionPositionByIdA2(id, x, y)`

**引数**

1. `id`（real）敵オブジェクトID
2. `x`（real）中心X（px、整数）
3. `y`（real）中心Y（px、整数）

- 処理　指定した敵の判定点を指定座標に近い順に取得する。
- 戻り値　real二次元配列 各点は [X, Y]（px）。該当なしなら空配列。
- 注意　敵が無効なら空配列。比較の基準座標は整数化し、等距離では最後に登録された点だけを残す。
- 使用例　`GetEnemyIntersectionPositionByIdA2(id, 192, 224)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetEnemyIntersectionPositionByIdA2)

---

<a id="stgFunction-GetIntersectionRegistedEnemyID"></a>

## GetIntersectionRegistedEnemyID（引数：0）

- 書式　`GetIntersectionRegistedEnemyID()`

**引数：** なし


- 処理　敵の登録済み判定点ごとに所有する敵のIDを列挙する。
- 戻り値　real配列 敵ID一覧。点がなければ空配列。
- 注意　同じ敵のIDが複数回現れ得る。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetIntersectionRegistedEnemyID)

---

<a id="stgFunction-LoadEnemyShotData"></a>

## LoadEnemyShotData（引数：1）

- 書式　`LoadEnemyShotData(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　パスを正規化して敵弾の定義を読み込む。
- 戻り値　boolean 読み込み処理の成否。
- 注意　同じファイルを強制的に読み直すには ReloadEnemyShotData を使う。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-LoadEnemyShotData)

---

<a id="stgFunction-ReloadEnemyShotData"></a>

## ReloadEnemyShotData（引数：1）

- 書式　`ReloadEnemyShotData(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　パスを正規化して敵弾の定義を再読み込みする。
- 戻り値　boolean 読み込み処理の成否。
- 注意　同じファイルを強制的に読み直すには ReloadEnemyShotData を使う。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ReloadEnemyShotData)

---

