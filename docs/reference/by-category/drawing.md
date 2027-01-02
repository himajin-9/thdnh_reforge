# 描画系

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`CreateRenderTarget`](#dxFunction-CreateRenderTarget)
- [`Get2dPosition`](#dxFunction-Get2dPosition)
- [`GetObject2dPosition`](#dxFunction-GetObject2dPosition)
- [`GetObjectDistance`](#dxFunction-GetObjectDistance)
- [`GetScreenHeight`](#dxFunction-GetScreenHeight)
- [`GetScreenWidth`](#dxFunction-GetScreenWidth)
- [`GetTextureHeight`](#dxFunction-GetTextureHeight)
- [`GetTextureWidth`](#dxFunction-GetTextureWidth)
- [`GetTransitionRenderTargetName`](#dxFunction-GetTransitionRenderTargetName)
- [`IsPixelShaderSupported`](#dxFunction-IsPixelShaderSupported)
- [`LoadTexture`](#dxFunction-LoadTexture)
- [`LoadTextureInLoadThread`](#dxFunction-LoadTextureInLoadThread)
- [`RemoveTexture`](#dxFunction-RemoveTexture)
- [`ResetShader`](#dxFunction-ResetShader)
- [`ResetShaderI`](#dxFunction-ResetShaderI)
- [`SaveRenderedTextureA1`](#dxFunction-SaveRenderedTextureA1)
- [`SaveRenderedTextureA2`](#dxFunction-SaveRenderedTextureA2)
- [`SetFogEnable`](#dxFunction-SetFogEnable)
- [`SetFogParam`](#dxFunction-SetFogParam)
- [`SetRenderTarget`](#dxFunction-SetRenderTarget)
- [`SetShader`](#dxFunction-SetShader)
- [`SetShaderI`](#dxFunction-SetShaderI)
- [`ClearInvalidRenderPriority`](#stgControlFunction-ClearInvalidRenderPriority)
- [`GetReservedRenderTargetName`](#stgControlFunction-GetReservedRenderTargetName)
- [`RenderToTextureA1`](#stgControlFunction-RenderToTextureA1)
- [`RenderToTextureB1`](#stgControlFunction-RenderToTextureB1)
- [`SaveSnapShotA1`](#stgControlFunction-SaveSnapShotA1)
- [`SaveSnapShotA2`](#stgControlFunction-SaveSnapShotA2)
- [`SetInvalidRenderPriorityA1`](#stgControlFunction-SetInvalidRenderPriorityA1)

<a id="stgControlFunction-ClearInvalidRenderPriority"></a>

## ClearInvalidRenderPriority（引数：0）

- 書式　`ClearInvalidRenderPriority()`

**引数：** なし


- 処理　描画の除外範囲を解除する。
- 戻り値　返却なし
- 注意　開始と終了の両方を−1に戻す。
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-ClearInvalidRenderPriority)

---

<a id="dxFunction-CreateRenderTarget"></a>

## CreateRenderTarget（引数：1）

- 書式　`CreateRenderTarget(name)`

**引数**

1. `name`（string）描画先テクスチャ名

- 処理　名前を指定して描画先テクスチャを作成し登録する。
- 戻り値　boolean 作成成功または同名の登録があればtrue。
- 注意　既存の登録があれば作り直さない。
- 使用例　`CreateRenderTarget("buffer")`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-CreateRenderTarget)

---

<a id="dxFunction-Get2dPosition"></a>

## Get2dPosition（引数：3）

- 書式　`Get2dPosition(x, y, z)`

**引数**

1. `x`（real）X座標
2. `y`（real）Y座標
3. `z`（real）Z座標

- 処理　指定した3D座標をカメラで画面に投影する。
- 戻り値　real配列 画面座標 [X, Y]（px）。
- 注意　深度は含まない。
- 使用例　`Get2dPosition(0, 0, 0)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Get2dPosition)

---

<a id="dxFunction-GetObject2dPosition"></a>

## GetObject2dPosition（引数：1）

- 書式　`GetObject2dPosition(id)`

**引数**

1. `id`（real）描画オブジェクトID

- 処理　描画オブジェクトの位置をカメラで画面に投影する。
- 戻り値　real配列 画面座標 [X, Y]（px）。
- 注意　対象が無効ならエラー。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetObject2dPosition)

---

<a id="dxFunction-GetObjectDistance"></a>

## GetObjectDistance（引数：2）

- 書式　`GetObjectDistance(first, second)`

**引数**

1. `first`（real）描画オブジェクトID
2. `second`（real）もう一方の描画オブジェクトID

- 処理　位置の差を軸ごとに整数化してから3次元の直線距離を求める。
- 戻り値　real 距離。どちらかが無効、または差の整数変換失敗なら−1。
- 注意　小数部を落とすため、異なる位置でも0になる場合がある。
- 使用例　`GetObjectDistance(id1, id2)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetObjectDistance)

---

<a id="stgControlFunction-GetReservedRenderTargetName"></a>

## GetReservedRenderTargetName（引数：1）

- 書式　`GetReservedRenderTargetName(index)`

**引数**

1. `index`（real）予約先の番号（整数）

- 処理　予約描画先に使う名前を番号から組み立てる。
- 戻り値　string `__RESERVED_RENDER_TARGET__` に十進の番号を付けた名前。
- 注意　整数変換失敗はエラー。生成した名前の描画先が存在するかは検査しない。
- 使用例　`GetReservedRenderTargetName(0)`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetReservedRenderTargetName)

---

<a id="dxFunction-GetScreenHeight"></a>

## GetScreenHeight（引数：0）

- 書式　`GetScreenHeight()`

**引数：** なし


- 処理　描画画面の高さを調べる。
- 戻り値　real 画面の高さ（px）。
- 注意　ステージ枠の寸法とは異なる場合がある。
- 使用例　`GetScreenHeight()`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetScreenHeight)

---

<a id="dxFunction-GetScreenWidth"></a>

## GetScreenWidth（引数：0）

- 書式　`GetScreenWidth()`

**引数：** なし


- 処理　描画画面の幅を調べる。
- 戻り値　real 画面の幅（px）。
- 注意　ステージ枠の寸法とは異なる場合がある。
- 使用例　`GetScreenWidth()`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetScreenWidth)

---

<a id="dxFunction-GetTextureHeight"></a>

## GetTextureHeight（引数：1）

- 書式　`GetTextureHeight(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　正規化したパスで登録された画像情報を検索する。
- 戻り値　real 画像の高さ（px）。未登録なら0。
- 注意　この照会で新規読込は行わない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetTextureHeight)

---

<a id="dxFunction-GetTextureWidth"></a>

## GetTextureWidth（引数：1）

- 書式　`GetTextureWidth(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　正規化したパスで登録された画像情報を検索する。
- 戻り値　real 画像の幅（px）。未登録なら0。
- 注意　この照会で新規読込は行わない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetTextureWidth)

---

<a id="dxFunction-GetTransitionRenderTargetName"></a>

## GetTransitionRenderTargetName（引数：0）

- 書式　`GetTransitionRenderTargetName()`

**引数：** なし


- 処理　画面遷移に使う描画先の予約名を取得する。
- 戻り値　string 描画先名。
- 注意　この照会では画像を保存しない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetTransitionRenderTargetName)

---

<a id="dxFunction-IsPixelShaderSupported"></a>

## IsPixelShaderSupported（引数：2）

- 書式　`IsPixelShaderSupported(major, minor)`

**引数**

1. `major`（real）メジャーバージョン（0～255）
2. `minor`（real）マイナーバージョン（0～255）

- 処理　両値に0.5を足して整数化し、指定したピクセルシェーダーへの対応を調べる。
- 戻り値　boolean 対応していればtrue。
- 注意　変換失敗や整数化後の範囲外はfalse。
- 使用例　`IsPixelShaderSupported(3, 0)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-IsPixelShaderSupported)

---

<a id="dxFunction-LoadTexture"></a>

## LoadTexture（引数：1）

- 書式　`LoadTexture(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　正規化したパスで画像を検索し、未登録なら読み込んで保持する。
- 戻り値　boolean 描画用テクスチャを取得できればtrue。
- 注意　既存のテクスチャは再利用する。
- 使用例　`LoadTexture("image.png")`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-LoadTexture)

---

<a id="dxFunction-LoadTextureInLoadThread"></a>

## LoadTextureInLoadThread（引数：1）

- 書式　`LoadTextureInLoadThread(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　未登録の画像を読込スレッドに依頼して保持する。
- 戻り値　boolean 登録済みまたは依頼成功ならtrue。
- 注意　trueでも読み込みの完了は保証されない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-LoadTextureInLoadThread)

---

<a id="dxFunction-RemoveTexture"></a>

## RemoveTexture（引数：1）

- 書式　`RemoveTexture(path)`

**引数**

1. `path`（string）登録された画像のパス

- 処理　正規化したパスのテクスチャをスクリプトの管理表から外す。
- 戻り値　返却なし
- 注意　登録がなければ何もしない。ファイル自体は削除しない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-RemoveTexture)

---

<a id="stgControlFunction-RenderToTextureA1"></a>

## RenderToTextureA1（引数：4）

- 書式　`RenderToTextureA1(name, low, high, clear)`

**引数**

1. `name`（string）描画先テクスチャ名
2. `low`（real）開始描画優先度（整数）
3. `high`（real）終了描画優先度（整数）
4. `clear`（boolean）先に消去するならtrue

- 処理　指定優先度範囲のスクリプトオブジェクトをテクスチャへ描画する。
- 戻り値　返却なし
- 注意　描画先を取得できなければ描画しない。区分数をNとして開始は0～N+1、終了は−1～Nに制限する。
- 使用例　`RenderToTextureA1("buffer", 20, 40, true)`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-RenderToTextureA1)

---

<a id="stgControlFunction-RenderToTextureB1"></a>

## RenderToTextureB1（引数：3）

- 書式　`RenderToTextureB1(name, id, clear)`

**引数**

1. `name`（string）描画先テクスチャ名
2. `id`（real）描画オブジェクトID
3. `clear`（boolean）先に消去するならtrue

- 処理　指定した描画オブジェクトをテクスチャへ描画する。
- 戻り値　返却なし
- 注意　描画先を取得できなければ描画しない。対象が無効な場合も描画しない。
- 使用例　`RenderToTextureB1("buffer", id, false)`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-RenderToTextureB1)

---

<a id="dxFunction-ResetShader"></a>

## ResetShader（引数：2）

- 書式　`ResetShader(low, high)`

**引数**

1. `low`（real）開始優先度（0～1）
2. `high`（real）終了優先度（0～1）

- 処理　指定優先度範囲のシェーダーを解除する。
- 戻り値　返却なし
- 注意　描画区分の番号に四捨五入し両端を含める。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ResetShader)

---

<a id="dxFunction-ResetShaderI"></a>

## ResetShaderI（引数：2）

- 書式　`ResetShaderI(low, high)`

**引数**

1. `low`（real）開始描画優先度（整数）
2. `high`（real）終了描画優先度（整数）

- 処理　指定優先度範囲のシェーダーを解除する。
- 戻り値　返却なし
- 注意　両端に0.5を加えて整数化し、正規化した後に描画区分の番号に再変換する。区分数が1以下なら無視する。
- 使用例　`ResetShaderI(20, 40)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ResetShaderI)

---

<a id="dxFunction-SaveRenderedTextureA1"></a>

## SaveRenderedTextureA1（引数：2）

- 書式　`SaveRenderedTextureA1(name, path)`

**引数**

1. `name`（string）描画先テクスチャ名
2. `path`（string）書き出し先のパス

- 処理　描画先テクスチャから画面サイズの領域をBMP形式で保存する。
- 戻り値　返却なし
- 注意　対象未取得なら保存しない。成功の戻り値はない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-SaveRenderedTextureA1)

---

<a id="dxFunction-SaveRenderedTextureA2"></a>

## SaveRenderedTextureA2（引数：6）

- 書式　`SaveRenderedTextureA2(name, path, left, top, right, bottom)`

**引数**

1. `name`（string）描画先テクスチャ名
2. `path`（string）書き出し先のパス
3. `left`（real）左端（px、整数）
4. `top`（real）上端（px、整数）
5. `right`（real）右端（px、整数）
6. `bottom`（real）下端（px、整数）

- 処理　描画先テクスチャから指定した矩形領域をBMP形式で保存する。
- 戻り値　返却なし
- 注意　対象未取得なら保存しない。成功の戻り値はない。整数変換できなければ何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-SaveRenderedTextureA2)

---

<a id="stgControlFunction-SaveSnapShotA1"></a>

## SaveSnapShotA1（引数：1）

- 書式　`SaveSnapShotA1(path)`

**引数**

1. `path`（string）書き出し先のパス

- 処理　優先度0～100のオブジェクトを描画し、画面全体をBMP形式で保存する。
- 戻り値　返却なし
- 注意　拡張子で画像形式は変わらない。成功の戻り値はない。
- 使用例　`SaveSnapShotA1("screen.bmp")`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-SaveSnapShotA1)

---

<a id="stgControlFunction-SaveSnapShotA2"></a>

## SaveSnapShotA2（引数：5）

- 書式　`SaveSnapShotA2(path, left, top, right, bottom)`

**引数**

1. `path`（string）書き出し先のパス
2. `left`（real）左端（px、整数）
3. `top`（real）上端（px、整数）
4. `right`（real）右端（px、整数）
5. `bottom`（real）下端（px、整数）

- 処理　優先度0～100のオブジェクトを描画し、指定矩形をBMP形式で保存する。
- 戻り値　返却なし
- 注意　拡張子で画像形式は変わらない。成功の戻り値はない。
- 使用例　`SaveSnapShotA2("frame.bmp", 0, 0, 192, 224)`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-SaveSnapShotA2)

---

<a id="dxFunction-SetFogEnable"></a>

## SetFogEnable（引数：1）

- 書式　`SetFogEnable(enabled)`

**引数**

1. `enabled`（boolean）有効ならtrue

- 処理　フォグの有効状態を切り替え、色・開始距離・終了距離を0に設定する。
- 戻り値　返却なし
- 注意　以前の設定は保持しない。色や距離も指定するには SetFogParam を使う。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-SetFogEnable)

---

<a id="dxFunction-SetFogParam"></a>

## SetFogParam（引数：5）

- 書式　`SetFogParam(start, end, red, green, blue)`

**引数**

1. `start`（real）開始距離
2. `end`（real）終了距離
3. `red`（real）赤（0～255）
4. `green`（real）緑（0～255）
5. `blue`（real）青（0～255）

- 処理　フォグを有効にし、開始距離・終了距離とRGB色を設定する。
- 戻り値　返却なし
- 注意　アルファは255固定。オブジェクト側には ObjRender_SetFogEnable がある。
- 使用例　`SetFogParam(100, 500, 128, 128, 128)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-SetFogParam)

---

<a id="stgControlFunction-SetInvalidRenderPriorityA1"></a>

## SetInvalidRenderPriorityA1（引数：2）

- 書式　`SetInvalidRenderPriorityA1(low, high)`

**引数**

1. `low`（real）開始描画優先度（整数）
2. `high`（real）終了描画優先度（整数）

- 処理　通常描画から除外する優先度の範囲を設定する。
- 戻り値　返却なし
- 注意　整数変換できなければ何もしない。描画区分数をNとして開始は−1～N+1、終了は−1～Nに制限する。
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-SetInvalidRenderPriorityA1)

---

<a id="dxFunction-SetRenderTarget"></a>

## SetRenderTarget（引数：1）

- 書式　`SetRenderTarget(name)`

**引数**

1. `name`（string）描画先テクスチャ名

- 処理　指定した描画先に一時的に切り替えてクリアし、元の描画先へ戻す。
- 戻り値　返却なし
- 注意　未取得・切替失敗時は何もしない。切り替えた状態は維持しない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-SetRenderTarget)

---

<a id="dxFunction-SetShader"></a>

## SetShader（引数：3）

- 書式　`SetShader(id, low, high)`

**引数**

1. `id`（real）描画オブジェクトID
2. `low`（real）開始優先度（0～1）
3. `high`（real）終了優先度（0～1）

- 処理　対象のシェーダーを指定優先度範囲に適用する。
- 戻り値　返却なし
- 注意　描画区分の番号に四捨五入し両端を含める。対象無効なら変更せず、対象にシェーダーがなければ解除する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-SetShader)

---

<a id="dxFunction-SetShaderI"></a>

## SetShaderI（引数：3）

- 書式　`SetShaderI(id, low, high)`

**引数**

1. `id`（real）描画オブジェクトID
2. `low`（real）開始描画優先度（整数）
3. `high`（real）終了描画優先度（整数）

- 処理　対象のシェーダーを指定優先度範囲に適用する。
- 戻り値　返却なし
- 注意　両端に0.5を加えて整数化し、正規化した後に描画区分の番号に再変換する。区分数が1以下なら無視する。対象無効なら変更せず、対象にシェーダーがなければ解除する。
- 使用例　`SetShaderI(id, 20, 40)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-SetShaderI)

---

