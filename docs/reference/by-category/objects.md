# オブジェクト共通

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`Obj_Delete`](#dxFunction-Obj_Delete)
- [`Obj_DeleteValue`](#dxFunction-Obj_DeleteValue)
- [`Obj_GetRenderPriority`](#dxFunction-Obj_GetRenderPriority)
- [`Obj_GetRenderPriorityI`](#dxFunction-Obj_GetRenderPriorityI)
- [`Obj_GetType`](#dxFunction-Obj_GetType)
- [`Obj_GetValue`](#dxFunction-Obj_GetValue)
- [`Obj_GetValueD`](#dxFunction-Obj_GetValueD)
- [`Obj_IsDeleted`](#dxFunction-Obj_IsDeleted)
- [`Obj_IsValueExists`](#dxFunction-Obj_IsValueExists)
- [`Obj_IsVisible`](#dxFunction-Obj_IsVisible)
- [`Obj_SetRenderPriority`](#dxFunction-Obj_SetRenderPriority)
- [`Obj_SetRenderPriorityI`](#dxFunction-Obj_SetRenderPriorityI)
- [`Obj_SetValue`](#dxFunction-Obj_SetValue)
- [`Obj_SetVisible`](#dxFunction-Obj_SetVisible)

<a id="dxFunction-Obj_Delete"></a>

## Obj_Delete（引数：1）

- 書式　`Obj_Delete(id)`

**引数**

1. `id`（real）オブジェクトID

- 処理　メインスレッドで削除フラグを立て、管理表から対象を外す。
- 戻り値　返却なし
- 注意　無効IDなら何もしない。最後の参照がなくなるとIDは再利用され得る。
- 使用例　`Obj_Delete(id)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Obj_Delete)

---

<a id="dxFunction-Obj_DeleteValue"></a>

## Obj_DeleteValue（引数：2）

- 書式　`Obj_DeleteValue(id, key)`

**引数**

1. `id`（real）オブジェクトID
2. `key`（string）オブジェクト内のキー

- 処理　指定したキーとその値を削除する。
- 戻り値　返却なし
- 注意　対象やキーが存在しなければ何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Obj_DeleteValue)

---

<a id="dxFunction-Obj_GetRenderPriority"></a>

## Obj_GetRenderPriority（引数：1）

- 書式　`Obj_GetRenderPriority(id)`

**引数**

1. `id`（real）オブジェクトID

- 処理　正規化した描画優先度を取得する。
- 戻り値　real 0～1の優先度。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Obj_GetRenderPriority)

---

<a id="dxFunction-Obj_GetRenderPriorityI"></a>

## Obj_GetRenderPriorityI（引数：1）

- 書式　`Obj_GetRenderPriorityI(id)`

**引数**

1. `id`（real）オブジェクトID

- 処理　優先度に描画区分数から1を引いた値を掛け、最も近い番号に丸める。
- 戻り値　real 0始まりの描画区分番号。区分がなければ−1。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Obj_GetRenderPriorityI)

---

<a id="dxFunction-Obj_GetType"></a>

## Obj_GetType（引数：1）

- 書式　`Obj_GetType(id)`

**引数**

1. `id`（real）オブジェクトID

- 処理　登録されているオブジェクトの種類を調べる。
- 戻り値　real オブジェクト種別。無効なら−1。
- 注意　オブジェクト固有のIDとは異なる。
- 使用例　`Obj_GetType(id)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Obj_GetType)

---

<a id="dxFunction-Obj_GetValue"></a>

## Obj_GetValue（引数：2）

- 書式　`Obj_GetValue(id, key)`

**引数**

1. `id`（real）オブジェクトID
2. `key`（string）オブジェクト内のキー

- 処理　キーに対応する値を取得する。存在しないキーは空の値で登録する。
- 戻り値　任意 保存値。対象や値がなければ値なし。
- 注意　キーを追加したくないときは Obj_GetValueD を使う。
- 使用例　`Obj_GetValue(id, "hp")`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Obj_GetValue)

---

<a id="dxFunction-Obj_GetValueD"></a>

## Obj_GetValueD（引数：3）

- 書式　`Obj_GetValueD(id, key, fallback)`

**引数**

1. `id`（real）オブジェクトID
2. `key`（string）オブジェクト内のキー
3. `fallback`（任意）既定値

- 処理　キーを追加せずに値を参照する。
- 戻り値　任意 保存値。キーまたは対象がなければ既定値。
- 注意　空の値が登録済みならその値を返す。
- 使用例　`Obj_GetValueD(id, "hp", 0)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Obj_GetValueD)

---

<a id="dxFunction-Obj_IsDeleted"></a>

## Obj_IsDeleted（引数：1）

- 書式　`Obj_IsDeleted(id)`

**引数**

1. `id`（real）オブジェクトID

- 処理　IDからオブジェクトを参照できるか調べる。
- 戻り値　boolean 参照できなければtrue。
- 注意　無効なIDでもtrueになる。
- 使用例　`Obj_IsDeleted(id)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Obj_IsDeleted)

---

<a id="dxFunction-Obj_IsValueExists"></a>

## Obj_IsValueExists（引数：2）

- 書式　`Obj_IsValueExists(id, key)`

**引数**

1. `id`（real）オブジェクトID
2. `key`（string）オブジェクト内のキー

- 処理　キーの登録有無を調べる。
- 戻り値　boolean 登録済みならtrue。対象無効なら値なし。
- 注意　登録された値の真偽は問わない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Obj_IsValueExists)

---

<a id="dxFunction-Obj_IsVisible"></a>

## Obj_IsVisible（引数：1）

- 書式　`Obj_IsVisible(id)`

**引数**

1. `id`（real）オブジェクトID

- 処理　表示フラグを確認する。
- 戻り値　boolean 表示が有効ならtrue、無効な対象ならfalse。
- 注意　実際に画面内にあるかは判定しない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Obj_IsVisible)

---

<a id="dxFunction-Obj_SetRenderPriority"></a>

## Obj_SetRenderPriority（引数：2）

- 書式　`Obj_SetRenderPriority(id, priority)`

**引数**

1. `id`（real）オブジェクトID
2. `priority`（real）描画優先度（0～1）

- 処理　描画優先度を正規化された値で設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。範囲外は0～1に制限し、NaNは0にする。
- 使用例　`Obj_SetRenderPriority(id, 0.5)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Obj_SetRenderPriority)

---

<a id="dxFunction-Obj_SetRenderPriorityI"></a>

## Obj_SetRenderPriorityI（引数：2）

- 書式　`Obj_SetRenderPriorityI(id, index)`

**引数**

1. `id`（real）オブジェクトID
2. `index`（real）描画区分の番号（0始まり）

- 処理　0.5を加えて整数化し、区分数から1を引いた値で割って描画優先度を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。区分数が1以下なら変更せず、計算結果は0～1に制限する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Obj_SetRenderPriorityI)

---

<a id="dxFunction-Obj_SetValue"></a>

## Obj_SetValue（引数：3）

- 書式　`Obj_SetValue(id, key, item)`

**引数**

1. `id`（real）オブジェクトID
2. `key`（string）オブジェクト内のキー
3. `item`（任意）保存する値

- 処理　キーに値を登録し、既存なら上書きする。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。
- 使用例　`Obj_SetValue(id, "hp", 10)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Obj_SetValue)

---

<a id="dxFunction-Obj_SetVisible"></a>

## Obj_SetVisible（引数：2）

- 書式　`Obj_SetVisible(id, visible)`

**引数**

1. `id`（real）オブジェクトID
2. `visible`（boolean）表示するならtrue

- 処理　表示フラグを変更する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。非表示にしても削除しない。
- 使用例　`Obj_SetVisible(id, false)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Obj_SetVisible)

---

