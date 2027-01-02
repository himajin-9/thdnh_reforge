# アイテム関連

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`CancelCollectItems`](#stgFunction-CancelCollectItems)
- [`CollectAllItems`](#stgFunction-CollectAllItems)
- [`CollectItemsByType`](#stgFunction-CollectItemsByType)
- [`CollectItemsInCircle`](#stgFunction-CollectItemsInCircle)
- [`CreateItemA1`](#stgFunction-CreateItemA1)
- [`CreateItemA2`](#stgFunction-CreateItemA2)
- [`CreateItemScore`](#stgFunction-CreateItemScore)
- [`CreateItemU1`](#stgFunction-CreateItemU1)
- [`CreateItemU2`](#stgFunction-CreateItemU2)
- [`GetItemRenderPriorityI`](#stgFunction-GetItemRenderPriorityI)
- [`LoadItemData`](#stgFunction-LoadItemData)
- [`ReloadItemData`](#stgFunction-ReloadItemData)
- [`SetDefaultBonusItemEnable`](#stgFunction-SetDefaultBonusItemEnable)
- [`SetItemRenderPriorityI`](#stgFunction-SetItemRenderPriorityI)
- [`StartItemScript`](#stgFunction-StartItemScript)

<a id="stgFunction-CancelCollectItems"></a>

## CancelCollectItems（引数：0）

- 書式　`CancelCollectItems()`

**引数：** なし


- 処理　アイテム管理の更新で自機への移動を解除するよう要求する。
- 戻り値　返却なし
- 注意　回収要求より優先し、更新終了時に解除要求も消える。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-CancelCollectItems)

---

<a id="stgFunction-CollectAllItems"></a>

## CollectAllItems（引数：0）

- 書式　`CollectAllItems()`

**引数：** なし


- 処理　すべてのアイテムを自機へ引き寄せるよう要求する。
- 戻り値　返却なし
- 注意　自機が通常状態で自動移動を許可したアイテムが対象。要求はアイテム管理の更新終了時に消える。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-CollectAllItems)

---

<a id="stgFunction-CollectItemsByType"></a>

## CollectItemsByType（引数：1）

- 書式　`CollectItemsByType(kind)`

**引数**

1. `kind`（real）アイテム種別（整数）

- 処理　指定種別のアイテムを自機へ引き寄せるよう要求する。
- 戻り値　返却なし
- 注意　自機が通常状態で自動移動を許可したアイテムが対象。要求はアイテム管理の更新終了時に消える。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-CollectItemsByType)

---

<a id="stgFunction-CollectItemsInCircle"></a>

## CollectItemsInCircle（引数：3）

- 書式　`CollectItemsInCircle(x, y, radius)`

**引数**

1. `x`（real）中心X（px、整数）
2. `y`（real）中心Y（px、整数）
3. `radius`（real）半径（px、整数）

- 処理　円内と円周上のアイテムを自機へ引き寄せるよう要求する。
- 戻り値　返却なし
- 注意　自機が通常状態で自動移動を許可したアイテムが対象。要求はアイテム管理の更新終了時に消える。
- 使用例　`CollectItemsInCircle(192, 224, 48)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-CollectItemsInCircle)

---

<a id="stgFunction-CreateItemA1"></a>

## CreateItemA1（引数：4）

- 書式　`CreateItemA1(kind, x, y, score)`

**引数**

1. `kind`（real）アイテム種別（整数）
2. `x`（real）中心X（px、整数）
3. `y`（real）中心Y（px、整数）
4. `score`（real）得点（符号付き64ビット整数に制限）

- 処理　指定種別のアイテムを生成して得点を設定し、生成位置の128px上を移動目標にする。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　未対応の種別なら−1。Y座標が−2147483520未満なら−1。
- 使用例　`CreateItemA1(ITEM_POINT, 192, 120, 100)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-CreateItemA1)

---

<a id="stgFunction-CreateItemA2"></a>

## CreateItemA2（引数：6）

- 書式　`CreateItemA2(kind, x, y, toX, toY, score)`

**引数**

1. `kind`（real）アイテム種別（整数）
2. `x`（real）中心X（px、整数）
3. `y`（real）中心Y（px、整数）
4. `toX`（real）目標X座標（px、整数）
5. `toY`（real）目標Y座標（px、整数）
6. `score`（real）得点（符号付き64ビット整数に制限）

- 処理　指定種別のアイテムを生成して得点を設定し、指定座標を移動目標にする。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　未対応の種別なら−1。目標は絶対座標。
- 使用例　`CreateItemA2(ITEM_POWER, 192, 120, 192, 40, 100)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-CreateItemA2)

---

<a id="stgFunction-CreateItemScore"></a>

## CreateItemScore（引数：3）

- 書式　`CreateItemScore(score, x, y)`

**引数**

1. `score`（real）得点（符号付き64ビット整数に制限）
2. `x`（real）中心X（px、整数）
3. `y`（real）中心Y（px、整数）

- 処理　指定した位置に得点表示用のアイテムを生成する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　表示は徐々に薄くなり自動削除される。
- 使用例　`CreateItemScore(1000, 192, 120)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-CreateItemScore)

---

<a id="stgFunction-CreateItemU1"></a>

## CreateItemU1（引数：4）

- 書式　`CreateItemU1(image, x, y, score)`

**引数**

1. `image`（real）ユーザーアイテムの画像ID（整数）
2. `x`（real）中心X（px、整数）
3. `y`（real）中心Y（px、整数）
4. `score`（real）得点（符号付き64ビット整数に制限）

- 処理　ユーザーアイテムを生成して得点を設定し、生成位置の128px上を移動目標にする。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　種別は ITEM_USER。Y座標が−2147483520未満なら−1。
- 使用例　`CreateItemU1(image, 192, 120, 100)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-CreateItemU1)

---

<a id="stgFunction-CreateItemU2"></a>

## CreateItemU2（引数：6）

- 書式　`CreateItemU2(image, x, y, toX, toY, score)`

**引数**

1. `image`（real）ユーザーアイテムの画像ID（整数）
2. `x`（real）中心X（px、整数）
3. `y`（real）中心Y（px、整数）
4. `toX`（real）目標X座標（px、整数）
5. `toY`（real）目標Y座標（px、整数）
6. `score`（real）得点（符号付き64ビット整数に制限）

- 処理　ユーザーアイテムを生成して得点を設定し、指定座標を移動目標にする。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　種別は ITEM_USER。目標は絶対座標。
- 使用例　`CreateItemU2(image, 192, 120, 220, 48, 100)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-CreateItemU2)

---

<a id="stgFunction-GetItemRenderPriorityI"></a>

## GetItemRenderPriorityI（引数：0）

- 書式　`GetItemRenderPriorityI()`

**引数：** なし


- 処理　アイテムの描画優先度を取得する。
- 戻り値　real 優先度の番号。
- 注意　ステージ情報の設定値を返す。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetItemRenderPriorityI)

---

<a id="stgFunction-LoadItemData"></a>

## LoadItemData（引数：1）

- 書式　`LoadItemData(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　パスを正規化してアイテムの定義を読み込む。
- 戻り値　boolean 読み込み処理の成否。
- 注意　同じファイルを強制的に読み直すには ReloadItemData を使う。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-LoadItemData)

---

<a id="stgFunction-ReloadItemData"></a>

## ReloadItemData（引数：1）

- 書式　`ReloadItemData(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　パスを正規化してアイテムの定義を再読み込みする。
- 戻り値　boolean 読み込み処理の成否。
- 注意　同じファイルを強制的に読み直すには ReloadItemData を使う。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ReloadItemData)

---

<a id="stgFunction-SetDefaultBonusItemEnable"></a>

## SetDefaultBonusItemEnable（引数：1）

- 書式　`SetDefaultBonusItemEnable(enabled)`

**引数**

1. `enabled`（boolean）有効ならtrue

- 処理　標準ボーナスアイテムの使用を切り替える。
- 戻り値　返却なし
- 注意　アイテム管理全体の設定。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-SetDefaultBonusItemEnable)

---

<a id="stgFunction-SetItemRenderPriorityI"></a>

## SetItemRenderPriorityI（引数：1）

- 書式　`SetItemRenderPriorityI(priority)`

**引数**

1. `priority`（real）描画優先度（0始まりの整数）

- 処理　アイテムの描画優先度を指定する。
- 戻り値　返却なし
- 注意　負数または描画区分数以上は無視する。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-SetItemRenderPriorityI)

---

<a id="stgFunction-StartItemScript"></a>

## StartItemScript（引数：1）

- 書式　`StartItemScript(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　アイテムスクリプトを読み込んで開始し、IDを管理側に記録する。
- 戻り値　返却なし
- 注意　既に開始済みならエラー。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-StartItemScript)

---

