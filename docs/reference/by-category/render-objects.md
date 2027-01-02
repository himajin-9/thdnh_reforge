# 描画オブジェクト操作

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`ObjMesh_Create`](#dxFunction-ObjMesh_Create)
- [`ObjMesh_GetPath`](#dxFunction-ObjMesh_GetPath)
- [`ObjMesh_Load`](#dxFunction-ObjMesh_Load)
- [`ObjMesh_SetAlpha`](#dxFunction-ObjMesh_SetAlpha)
- [`ObjMesh_SetAnimation`](#dxFunction-ObjMesh_SetAnimation)
- [`ObjMesh_SetColor`](#dxFunction-ObjMesh_SetColor)
- [`ObjMesh_SetCoordinate2D`](#dxFunction-ObjMesh_SetCoordinate2D)
- [`ObjPrim_Create`](#dxFunction-ObjPrim_Create)
- [`ObjPrim_GetVertexCount`](#dxFunction-ObjPrim_GetVertexCount)
- [`ObjPrim_GetVertexPosition`](#dxFunction-ObjPrim_GetVertexPosition)
- [`ObjPrim_SetPrimitiveType`](#dxFunction-ObjPrim_SetPrimitiveType)
- [`ObjPrim_SetTexture`](#dxFunction-ObjPrim_SetTexture)
- [`ObjPrim_SetVertexAlpha`](#dxFunction-ObjPrim_SetVertexAlpha)
- [`ObjPrim_SetVertexColor`](#dxFunction-ObjPrim_SetVertexColor)
- [`ObjPrim_SetVertexCount`](#dxFunction-ObjPrim_SetVertexCount)
- [`ObjPrim_SetVertexPosition`](#dxFunction-ObjPrim_SetVertexPosition)
- [`ObjPrim_SetVertexUV`](#dxFunction-ObjPrim_SetVertexUV)
- [`ObjPrim_SetVertexUVT`](#dxFunction-ObjPrim_SetVertexUVT)
- [`ObjRender_GetAngleX`](#dxFunction-ObjRender_GetAngleX)
- [`ObjRender_GetAngleY`](#dxFunction-ObjRender_GetAngleY)
- [`ObjRender_GetAngleZ`](#dxFunction-ObjRender_GetAngleZ)
- [`ObjRender_GetBlendType`](#dxFunction-ObjRender_GetBlendType)
- [`ObjRender_GetScaleX`](#dxFunction-ObjRender_GetScaleX)
- [`ObjRender_GetScaleY`](#dxFunction-ObjRender_GetScaleY)
- [`ObjRender_GetScaleZ`](#dxFunction-ObjRender_GetScaleZ)
- [`ObjRender_GetX`](#dxFunction-ObjRender_GetX)
- [`ObjRender_GetY`](#dxFunction-ObjRender_GetY)
- [`ObjRender_GetZ`](#dxFunction-ObjRender_GetZ)
- [`ObjRender_SetAlpha`](#dxFunction-ObjRender_SetAlpha)
- [`ObjRender_SetAngleX`](#dxFunction-ObjRender_SetAngleX)
- [`ObjRender_SetAngleXYZ`](#dxFunction-ObjRender_SetAngleXYZ)
- [`ObjRender_SetAngleY`](#dxFunction-ObjRender_SetAngleY)
- [`ObjRender_SetAngleZ`](#dxFunction-ObjRender_SetAngleZ)
- [`ObjRender_SetBlendType`](#dxFunction-ObjRender_SetBlendType)
- [`ObjRender_SetColor`](#dxFunction-ObjRender_SetColor)
- [`ObjRender_SetColorHSV`](#dxFunction-ObjRender_SetColorHSV)
- [`ObjRender_SetCullingMode`](#dxFunction-ObjRender_SetCullingMode)
- [`ObjRender_SetFogEnable`](#dxFunction-ObjRender_SetFogEnable)
- [`ObjRender_SetPermitCamera`](#dxFunction-ObjRender_SetPermitCamera)
- [`ObjRender_SetPosition`](#dxFunction-ObjRender_SetPosition)
- [`ObjRender_SetRalativeObject`](#dxFunction-ObjRender_SetRalativeObject)
- [`ObjRender_SetScaleX`](#dxFunction-ObjRender_SetScaleX)
- [`ObjRender_SetScaleXYZ`](#dxFunction-ObjRender_SetScaleXYZ)
- [`ObjRender_SetScaleY`](#dxFunction-ObjRender_SetScaleY)
- [`ObjRender_SetScaleZ`](#dxFunction-ObjRender_SetScaleZ)
- [`ObjRender_SetX`](#dxFunction-ObjRender_SetX)
- [`ObjRender_SetY`](#dxFunction-ObjRender_SetY)
- [`ObjRender_SetZ`](#dxFunction-ObjRender_SetZ)
- [`ObjRender_SetZTest`](#dxFunction-ObjRender_SetZTest)
- [`ObjRender_SetZWrite`](#dxFunction-ObjRender_SetZWrite)
- [`ObjShader_Create`](#dxFunction-ObjShader_Create)
- [`ObjShader_ResetShader`](#dxFunction-ObjShader_ResetShader)
- [`ObjShader_SetFloat`](#dxFunction-ObjShader_SetFloat)
- [`ObjShader_SetFloatArray`](#dxFunction-ObjShader_SetFloatArray)
- [`ObjShader_SetMatrix`](#dxFunction-ObjShader_SetMatrix)
- [`ObjShader_SetMatrixArray`](#dxFunction-ObjShader_SetMatrixArray)
- [`ObjShader_SetShaderF`](#dxFunction-ObjShader_SetShaderF)
- [`ObjShader_SetShaderO`](#dxFunction-ObjShader_SetShaderO)
- [`ObjShader_SetTechnique`](#dxFunction-ObjShader_SetTechnique)
- [`ObjShader_SetTexture`](#dxFunction-ObjShader_SetTexture)
- [`ObjShader_SetVector`](#dxFunction-ObjShader_SetVector)
- [`ObjSprite2D_SetDestCenter`](#dxFunction-ObjSprite2D_SetDestCenter)
- [`ObjSprite2D_SetDestRect`](#dxFunction-ObjSprite2D_SetDestRect)
- [`ObjSprite2D_SetSourceRect`](#dxFunction-ObjSprite2D_SetSourceRect)
- [`ObjSprite3D_SetBillboard`](#dxFunction-ObjSprite3D_SetBillboard)
- [`ObjSprite3D_SetDestRect`](#dxFunction-ObjSprite3D_SetDestRect)
- [`ObjSprite3D_SetSourceDestRect`](#dxFunction-ObjSprite3D_SetSourceDestRect)
- [`ObjSprite3D_SetSourceRect`](#dxFunction-ObjSprite3D_SetSourceRect)
- [`ObjSpriteList2D_AddVertex`](#dxFunction-ObjSpriteList2D_AddVertex)
- [`ObjSpriteList2D_ClearVertexCount`](#dxFunction-ObjSpriteList2D_ClearVertexCount)
- [`ObjSpriteList2D_CloseVertex`](#dxFunction-ObjSpriteList2D_CloseVertex)
- [`ObjSpriteList2D_SetDestCenter`](#dxFunction-ObjSpriteList2D_SetDestCenter)
- [`ObjSpriteList2D_SetDestRect`](#dxFunction-ObjSpriteList2D_SetDestRect)
- [`ObjSpriteList2D_SetSourceRect`](#dxFunction-ObjSpriteList2D_SetSourceRect)
- [`ObjText_Create`](#dxFunction-ObjText_Create)
- [`ObjText_GetTextLength`](#dxFunction-ObjText_GetTextLength)
- [`ObjText_GetTextLengthCU`](#dxFunction-ObjText_GetTextLengthCU)
- [`ObjText_GetTextLengthCUL`](#dxFunction-ObjText_GetTextLengthCUL)
- [`ObjText_GetTotalHeight`](#dxFunction-ObjText_GetTotalHeight)
- [`ObjText_GetTotalWidth`](#dxFunction-ObjText_GetTotalWidth)
- [`ObjText_SetAutoTransCenter`](#dxFunction-ObjText_SetAutoTransCenter)
- [`ObjText_SetFontBold`](#dxFunction-ObjText_SetFontBold)
- [`ObjText_SetFontBorderColor`](#dxFunction-ObjText_SetFontBorderColor)
- [`ObjText_SetFontBorderType`](#dxFunction-ObjText_SetFontBorderType)
- [`ObjText_SetFontBorderWidth`](#dxFunction-ObjText_SetFontBorderWidth)
- [`ObjText_SetFontColorBottom`](#dxFunction-ObjText_SetFontColorBottom)
- [`ObjText_SetFontColorTop`](#dxFunction-ObjText_SetFontColorTop)
- [`ObjText_SetFontSize`](#dxFunction-ObjText_SetFontSize)
- [`ObjText_SetFontType`](#dxFunction-ObjText_SetFontType)
- [`ObjText_SetHorizontalAlignment`](#dxFunction-ObjText_SetHorizontalAlignment)
- [`ObjText_SetLinePitch`](#dxFunction-ObjText_SetLinePitch)
- [`ObjText_SetMaxHeight`](#dxFunction-ObjText_SetMaxHeight)
- [`ObjText_SetMaxWidth`](#dxFunction-ObjText_SetMaxWidth)
- [`ObjText_SetSidePitch`](#dxFunction-ObjText_SetSidePitch)
- [`ObjText_SetSyntacticAnalysis`](#dxFunction-ObjText_SetSyntacticAnalysis)
- [`ObjText_SetText`](#dxFunction-ObjText_SetText)
- [`ObjText_SetTransCenter`](#dxFunction-ObjText_SetTransCenter)
- [`ObjText_SetVertexColor`](#dxFunction-ObjText_SetVertexColor)
- [`ObjTrajectory3D_SetAlphaVariation`](#dxFunction-ObjTrajectory3D_SetAlphaVariation)
- [`ObjTrajectory3D_SetComplementCount`](#dxFunction-ObjTrajectory3D_SetComplementCount)
- [`ObjTrajectory3D_SetInitialPoint`](#dxFunction-ObjTrajectory3D_SetInitialPoint)

<a id="dxFunction-ObjMesh_Create"></a>

## ObjMesh_Create（引数：0）

- 書式　`ObjMesh_Create()`

**引数：** なし


- 処理　メッシュオブジェクトを作成して管理側に登録する。
- 戻り値　real オブジェクトID。登録失敗時は−1。
- 注意　不要になったら Obj_Delete で削除する。
- 使用例　`ObjMesh_Create()`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjMesh_Create)

---

<a id="dxFunction-ObjMesh_GetPath"></a>

## ObjMesh_GetPath（引数：1）

- 書式　`ObjMesh_GetPath(id)`

**引数**

1. `id`（real）メッシュID

- 処理　読み込んだメッシュのパスを参照する。
- 戻り値　string ファイルパス。無効または未読込なら空文字列。
- 注意　ObjMesh_Load 成功後に使う。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjMesh_GetPath)

---

<a id="dxFunction-ObjMesh_Load"></a>

## ObjMesh_Load（引数：2）

- 書式　`ObjMesh_Load(id, path)`

**引数**

1. `id`（real）メッシュID
2. `path`（string）読み込むファイルのパス

- 処理　パスを正規化し .mqo または .elem のメッシュを読み込む。
- 戻り値　boolean 成功ならtrue、未対応の拡張子や失敗ならfalse。対象無効なら値なし。
- 注意　成功した場合だけメッシュを差し替える。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjMesh_Load)

---

<a id="dxFunction-ObjMesh_SetAlpha"></a>

## ObjMesh_SetAlpha（引数：2）

- 書式　`ObjMesh_SetAlpha(id, alpha)`

**引数**

1. `id`（real）メッシュID
2. `alpha`（real）不透明度（0が透明、255が不透明）

- 処理　不透明度を整数化して設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。
- 使用例　`ObjMesh_SetAlpha(id, 128)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjMesh_SetAlpha)

---

<a id="dxFunction-ObjMesh_SetAnimation"></a>

## ObjMesh_SetAnimation（引数：3）

- 書式　`ObjMesh_SetAnimation(id, animation, time)`

**引数**

1. `id`（real）メッシュID
2. `animation`（string）アニメーション名
3. `time`（real）アニメーションデータ上の時刻（整数）

- 処理　描画するアニメーションと再生位置を指定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。この呼び出しで時間を自動加算しない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjMesh_SetAnimation)

---

<a id="dxFunction-ObjMesh_SetColor"></a>

## ObjMesh_SetColor（引数：4）

- 書式　`ObjMesh_SetColor(id, red, green, blue)`

**引数**

1. `id`（real）メッシュID
2. `red`（real）赤（0～255）
3. `green`（real）緑（0～255）
4. `blue`（real）青（0～255）

- 処理　各成分を整数化してRGB色を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。
- 使用例　`ObjMesh_SetColor(id, 255, 128, 0)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjMesh_SetColor)

---

<a id="dxFunction-ObjMesh_SetCoordinate2D"></a>

## ObjMesh_SetCoordinate2D（引数：2）

- 書式　`ObjMesh_SetCoordinate2D(id, enabled)`

**引数**

1. `id`（real）メッシュID
2. `enabled`（boolean）有効ならtrue

- 処理　メッシュの2D座標指定を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjMesh_SetCoordinate2D)

---

<a id="dxFunction-ObjPrim_Create"></a>

## ObjPrim_Create（引数：1）

- 書式　`ObjPrim_Create(kind)`

**引数**

1. `kind`（real）プリミティブ種別の整数定数

- 処理　メインスレッドでプリミティブを初期化して登録する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　OBJ_PRIMITIVE_2D、OBJ_SPRITE_2D、OBJ_SPRITE_LIST_2D、OBJ_PRIMITIVE_3D、OBJ_SPRITE_3D、OBJ_TRAJECTORY_3D 以外は−1。
- 使用例　`ObjPrim_Create(OBJ_SPRITE_2D)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjPrim_Create)

---

<a id="dxFunction-ObjPrim_GetVertexCount"></a>

## ObjPrim_GetVertexCount（引数：1）

- 書式　`ObjPrim_GetVertexCount(id)`

**引数**

1. `id`（real）プリミティブID

- 処理　頂点数を取得する。
- 戻り値　real 頂点の個数。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjPrim_GetVertexCount)

---

<a id="dxFunction-ObjPrim_GetVertexPosition"></a>

## ObjPrim_GetVertexPosition（引数：2）

- 書式　`ObjPrim_GetVertexPosition(id, index)`

**引数**

1. `id`（real）プリミティブID
2. `index`（real）0始まりの頂点番号

- 処理　指定頂点の座標を取得する。
- 戻り値　real配列 [X, Y, Z]。2DではZは0。
- 注意　無効な対象または頂点番号では [0, 0, 0]。
- 使用例　`ObjPrim_GetVertexPosition(id, 0)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjPrim_GetVertexPosition)

---

<a id="dxFunction-ObjPrim_SetPrimitiveType"></a>

## ObjPrim_SetPrimitiveType（引数：2）

- 書式　`ObjPrim_SetPrimitiveType(id, kind)`

**引数**

1. `id`（real）プリミティブID
2. `kind`（real）頂点の結合方式（整数）

- 処理　点・線・三角形などの描画方式を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。PRIMITIVE_POINT_LIST～PRIMITIVE_TRIANGLEFAN の範囲外は無視する。
- 使用例　`ObjPrim_SetPrimitiveType(id, PRIMITIVE_TRIANGLELIST)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjPrim_SetPrimitiveType)

---

<a id="dxFunction-ObjPrim_SetTexture"></a>

## ObjPrim_SetTexture（引数：2）

- 書式　`ObjPrim_SetTexture(id, path)`

**引数**

1. `id`（real）プリミティブID
2. `path`（string）読み込むファイルのパス

- 処理　正規化したパスのテクスチャを探し、なければファイルから読み込んで割り当てる。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。読込失敗時は割り当てない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjPrim_SetTexture)

---

<a id="dxFunction-ObjPrim_SetVertexAlpha"></a>

## ObjPrim_SetVertexAlpha（引数：3）

- 書式　`ObjPrim_SetVertexAlpha(id, index, alpha)`

**引数**

1. `id`（real）プリミティブID
2. `index`（real）0始まりの頂点番号
3. `alpha`（real）不透明度（0が透明、255が不透明）

- 処理　指定した頂点の不透明度を変更する。
- 戻り値　返却なし
- 注意　対象や頂点番号が無効なら何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjPrim_SetVertexAlpha)

---

<a id="dxFunction-ObjPrim_SetVertexColor"></a>

## ObjPrim_SetVertexColor（引数：5）

- 書式　`ObjPrim_SetVertexColor(id, index, red, green, blue)`

**引数**

1. `id`（real）プリミティブID
2. `index`（real）0始まりの頂点番号
3. `red`（real）赤（0～255）
4. `green`（real）緑（0～255）
5. `blue`（real）青（0～255）

- 処理　指定した頂点のRGB色を変更する。
- 戻り値　返却なし
- 注意　対象や頂点番号が無効なら何もしない。
- 使用例　`ObjPrim_SetVertexColor(id, 0, 255, 128, 0)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjPrim_SetVertexColor)

---

<a id="dxFunction-ObjPrim_SetVertexCount"></a>

## ObjPrim_SetVertexCount（引数：2）

- 書式　`ObjPrim_SetVertexCount(id, count)`

**引数**

1. `id`（real）プリミティブID
2. `count`（real）頂点数（0～1048576）

- 処理　頂点数を変更する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。範囲外の整数は無視する。
- 使用例　`ObjPrim_SetVertexCount(id, 3)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjPrim_SetVertexCount)

---

<a id="dxFunction-ObjPrim_SetVertexPosition"></a>

## ObjPrim_SetVertexPosition（引数：5）

- 書式　`ObjPrim_SetVertexPosition(id, index, x, y, z)`

**引数**

1. `id`（real）プリミティブID
2. `index`（real）0始まりの頂点番号
3. `x`（real）X座標
4. `y`（real）Y座標
5. `z`（real）Z座標

- 処理　指定した頂点の座標を変更する。
- 戻り値　返却なし
- 注意　対象や頂点番号が無効なら何もしない。
- 使用例　`ObjPrim_SetVertexPosition(id, 0, 16, 32, 0)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjPrim_SetVertexPosition)

---

<a id="dxFunction-ObjPrim_SetVertexUV"></a>

## ObjPrim_SetVertexUV（引数：4）

- 書式　`ObjPrim_SetVertexUV(id, index, u, v)`

**引数**

1. `id`（real）プリミティブID
2. `index`（real）0始まりの頂点番号
3. `u`（real）横のテクスチャ座標（比率）
4. `v`（real）縦のテクスチャ座標（比率）

- 処理　指定した頂点のUV座標を変更する。
- 戻り値　返却なし
- 注意　対象や頂点番号が無効なら何もしない。
- 使用例　`ObjPrim_SetVertexUV(id, 0, 0.5, 0.25)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjPrim_SetVertexUV)

---

<a id="dxFunction-ObjPrim_SetVertexUVT"></a>

## ObjPrim_SetVertexUVT（引数：4）

- 書式　`ObjPrim_SetVertexUVT(id, index, x, y)`

**引数**

1. `id`（real）プリミティブID
2. `index`（real）0始まりの頂点番号
3. `x`（real）テクスチャ内のX座標（px）
4. `y`（real）テクスチャ内のY座標（px）

- 処理　画像の幅と高さで割ってから指定した頂点のUV座標を変更する。
- 戻り値　返却なし
- 注意　対象や頂点番号が無効なら何もしない。画像サイズが必要。
- 使用例　`ObjPrim_SetVertexUVT(id, 0, 32, 16)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjPrim_SetVertexUVT)

---

<a id="dxFunction-ObjRender_GetAngleX"></a>

## ObjRender_GetAngleX（引数：1）

- 書式　`ObjRender_GetAngleX(id)`

**引数**

1. `id`（real）描画オブジェクトID

- 処理　X軸の回転角（度）を読み出す。
- 戻り値　real X軸の回転角（度）。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_GetAngleX)

---

<a id="dxFunction-ObjRender_GetAngleY"></a>

## ObjRender_GetAngleY（引数：1）

- 書式　`ObjRender_GetAngleY(id)`

**引数**

1. `id`（real）描画オブジェクトID

- 処理　Y軸の回転角（度）を読み出す。
- 戻り値　real Y軸の回転角（度）。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_GetAngleY)

---

<a id="dxFunction-ObjRender_GetAngleZ"></a>

## ObjRender_GetAngleZ（引数：1）

- 書式　`ObjRender_GetAngleZ(id)`

**引数**

1. `id`（real）描画オブジェクトID

- 処理　Z軸の回転角（度）を読み出す。
- 戻り値　real Z軸の回転角（度）。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_GetAngleZ)

---

<a id="dxFunction-ObjRender_GetBlendType"></a>

## ObjRender_GetBlendType（引数：1）

- 書式　`ObjRender_GetBlendType(id)`

**引数**

1. `id`（real）描画オブジェクトID

- 処理　描画時の色合成方式を取得する。
- 戻り値　real ブレンド方式の番号。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_GetBlendType)

---

<a id="dxFunction-ObjRender_GetScaleX"></a>

## ObjRender_GetScaleX（引数：1）

- 書式　`ObjRender_GetScaleX(id)`

**引数**

1. `id`（real）描画オブジェクトID

- 処理　X軸の拡大率（1が等倍）を読み出す。
- 戻り値　real X軸の拡大率（1が等倍）。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_GetScaleX)

---

<a id="dxFunction-ObjRender_GetScaleY"></a>

## ObjRender_GetScaleY（引数：1）

- 書式　`ObjRender_GetScaleY(id)`

**引数**

1. `id`（real）描画オブジェクトID

- 処理　Y軸の拡大率（1が等倍）を読み出す。
- 戻り値　real Y軸の拡大率（1が等倍）。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_GetScaleY)

---

<a id="dxFunction-ObjRender_GetScaleZ"></a>

## ObjRender_GetScaleZ（引数：1）

- 書式　`ObjRender_GetScaleZ(id)`

**引数**

1. `id`（real）描画オブジェクトID

- 処理　Z軸の拡大率（1が等倍）を読み出す。
- 戻り値　real Z軸の拡大率（1が等倍）。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_GetScaleZ)

---

<a id="dxFunction-ObjRender_GetX"></a>

## ObjRender_GetX（引数：1）

- 書式　`ObjRender_GetX(id)`

**引数**

1. `id`（real）描画オブジェクトID

- 処理　X軸の座標（2Dはpx、3Dは空間座標）を読み出す。
- 戻り値　real X軸の座標（2Dはpx、3Dは空間座標）。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_GetX)

---

<a id="dxFunction-ObjRender_GetY"></a>

## ObjRender_GetY（引数：1）

- 書式　`ObjRender_GetY(id)`

**引数**

1. `id`（real）描画オブジェクトID

- 処理　Y軸の座標（2Dはpx、3Dは空間座標）を読み出す。
- 戻り値　real Y軸の座標（2Dはpx、3Dは空間座標）。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_GetY)

---

<a id="dxFunction-ObjRender_GetZ"></a>

## ObjRender_GetZ（引数：1）

- 書式　`ObjRender_GetZ(id)`

**引数**

1. `id`（real）描画オブジェクトID

- 処理　Z軸の座標（2Dはpx、3Dは空間座標）を読み出す。
- 戻り値　real Z軸の座標（2Dはpx、3Dは空間座標）。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_GetZ)

---

<a id="dxFunction-ObjRender_SetAlpha"></a>

## ObjRender_SetAlpha（引数：2）

- 書式　`ObjRender_SetAlpha(id, alpha)`

**引数**

1. `id`（real）描画オブジェクトID
2. `alpha`（real）不透明度（0が透明、255が不透明）

- 処理　不透明度を整数化して設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。
- 使用例　`ObjRender_SetAlpha(id, 128)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetAlpha)

---

<a id="dxFunction-ObjRender_SetAngleX"></a>

## ObjRender_SetAngleX（引数：2）

- 書式　`ObjRender_SetAngleX(id, x)`

**引数**

1. `id`（real）描画オブジェクトID
2. `x`（real）X軸の回転角（度）

- 処理　X軸の回転角（度）を変更する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetAngleX)

---

<a id="dxFunction-ObjRender_SetAngleXYZ"></a>

## ObjRender_SetAngleXYZ（引数：4）

- 書式　`ObjRender_SetAngleXYZ(id, x, y, z)`

**引数**

1. `id`（real）描画オブジェクトID
2. `x`（real）X軸の回転角（度）
3. `y`（real）Y軸の回転角（度）
4. `z`（real）Z軸の回転角（度）

- 処理　X・Y・Z軸の回転角をまとめて変更する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。
- 使用例　`ObjRender_SetAngleXYZ(id, 0, 0, 45)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetAngleXYZ)

---

<a id="dxFunction-ObjRender_SetAngleY"></a>

## ObjRender_SetAngleY（引数：2）

- 書式　`ObjRender_SetAngleY(id, y)`

**引数**

1. `id`（real）描画オブジェクトID
2. `y`（real）Y軸の回転角（度）

- 処理　Y軸の回転角（度）を変更する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetAngleY)

---

<a id="dxFunction-ObjRender_SetAngleZ"></a>

## ObjRender_SetAngleZ（引数：2）

- 書式　`ObjRender_SetAngleZ(id, z)`

**引数**

1. `id`（real）描画オブジェクトID
2. `z`（real）Z軸の回転角（度）

- 処理　Z軸の回転角（度）を変更する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetAngleZ)

---

<a id="dxFunction-ObjRender_SetBlendType"></a>

## ObjRender_SetBlendType（引数：2）

- 書式　`ObjRender_SetBlendType(id, blend)`

**引数**

1. `id`（real）描画オブジェクトID
2. `blend`（real）ブレンド方式の整数定数

- 処理　描画時の色合成方式を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetBlendType)

---

<a id="dxFunction-ObjRender_SetColor"></a>

## ObjRender_SetColor（引数：4）

- 書式　`ObjRender_SetColor(id, red, green, blue)`

**引数**

1. `id`（real）描画オブジェクトID
2. `red`（real）赤（0～255）
3. `green`（real）緑（0～255）
4. `blue`（real）青（0～255）

- 処理　各成分を整数化してRGB色を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。
- 使用例　`ObjRender_SetColor(id, 255, 128, 0)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetColor)

---

<a id="dxFunction-ObjRender_SetColorHSV"></a>

## ObjRender_SetColorHSV（引数：4）

- 書式　`ObjRender_SetColorHSV(id, hue, saturation, value)`

**引数**

1. `id`（real）描画オブジェクトID
2. `hue`（real）色相（度、0～359）
3. `saturation`（real）彩度（0～255）
4. `value`（real）明度（0～255）

- 処理　各成分を整数化しHSVからRGBに変換して色を変更する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。
- 使用例　`ObjRender_SetColorHSV(id, 120, 255, 255)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetColorHSV)

---

<a id="dxFunction-ObjRender_SetCullingMode"></a>

## ObjRender_SetCullingMode（引数：2）

- 書式　`ObjRender_SetCullingMode(id, mode)`

**引数**

1. `id`（real）描画オブジェクトID
2. `mode`（boolean）falseなら0、trueなら1

- 処理　真偽値を整数に変換して面のカリング設定に格納する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。複数の整数モードを直接指定する処理はない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetCullingMode)

---

<a id="dxFunction-ObjRender_SetFogEnable"></a>

## ObjRender_SetFogEnable（引数：2）

- 書式　`ObjRender_SetFogEnable(id, enabled)`

**引数**

1. `id`（real）描画オブジェクトID
2. `enabled`（boolean）有効ならtrue

- 処理　フォグを切り替える。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetFogEnable)

---

<a id="dxFunction-ObjRender_SetPermitCamera"></a>

## ObjRender_SetPermitCamera（引数：2）

- 書式　`ObjRender_SetPermitCamera(id, enabled)`

**引数**

1. `id`（real）描画オブジェクトID
2. `enabled`（boolean）有効ならtrue

- 処理　カメラ変換の適用を切り替える。
- 戻り値　返却なし
- 注意　2Dプリミティブとテキストだけに適用する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetPermitCamera)

---

<a id="dxFunction-ObjRender_SetPosition"></a>

## ObjRender_SetPosition（引数：4）

- 書式　`ObjRender_SetPosition(id, x, y, z)`

**引数**

1. `id`（real）描画オブジェクトID
2. `x`（real）X軸の座標（2Dはpx、3Dは空間座標）
3. `y`（real）Y軸の座標（2Dはpx、3Dは空間座標）
4. `z`（real）Z軸の座標（2Dはpx、3Dは空間座標）

- 処理　X・Y・Z軸の座標をまとめて変更する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。
- 使用例　`ObjRender_SetPosition(id, 192, 224, 0)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetPosition)

---

<a id="dxFunction-ObjRender_SetRalativeObject"></a>

## ObjRender_SetRalativeObject（引数：3）

- 書式　`ObjRender_SetRalativeObject(id, parent, bone)`

**引数**

1. `id`（real）描画オブジェクトID
2. `parent`（real）基準オブジェクトID
3. `bone`（string）ボーン名

- 処理　相対描画の基準IDとボーン名を記録する。
- 戻り値　返却なし
- 注意　登録名の綴りは Ralative。基準オブジェクトの存在確認より先に設定する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetRalativeObject)

---

<a id="dxFunction-ObjRender_SetScaleX"></a>

## ObjRender_SetScaleX（引数：2）

- 書式　`ObjRender_SetScaleX(id, x)`

**引数**

1. `id`（real）描画オブジェクトID
2. `x`（real）X軸の拡大率（1が等倍）

- 処理　X軸の拡大率（1が等倍）を変更する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetScaleX)

---

<a id="dxFunction-ObjRender_SetScaleXYZ"></a>

## ObjRender_SetScaleXYZ（引数：4）

- 書式　`ObjRender_SetScaleXYZ(id, x, y, z)`

**引数**

1. `id`（real）描画オブジェクトID
2. `x`（real）X軸の拡大率（1が等倍）
3. `y`（real）Y軸の拡大率（1が等倍）
4. `z`（real）Z軸の拡大率（1が等倍）

- 処理　X・Y・Z軸の拡大率をまとめて変更する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。
- 使用例　`ObjRender_SetScaleXYZ(id, 2, 2, 1)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetScaleXYZ)

---

<a id="dxFunction-ObjRender_SetScaleY"></a>

## ObjRender_SetScaleY（引数：2）

- 書式　`ObjRender_SetScaleY(id, y)`

**引数**

1. `id`（real）描画オブジェクトID
2. `y`（real）Y軸の拡大率（1が等倍）

- 処理　Y軸の拡大率（1が等倍）を変更する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetScaleY)

---

<a id="dxFunction-ObjRender_SetScaleZ"></a>

## ObjRender_SetScaleZ（引数：2）

- 書式　`ObjRender_SetScaleZ(id, z)`

**引数**

1. `id`（real）描画オブジェクトID
2. `z`（real）Z軸の拡大率（1が等倍）

- 処理　Z軸の拡大率（1が等倍）を変更する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetScaleZ)

---

<a id="dxFunction-ObjRender_SetX"></a>

## ObjRender_SetX（引数：2）

- 書式　`ObjRender_SetX(id, x)`

**引数**

1. `id`（real）描画オブジェクトID
2. `x`（real）X軸の座標（2Dはpx、3Dは空間座標）

- 処理　X軸の座標（2Dはpx、3Dは空間座標）を変更する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetX)

---

<a id="dxFunction-ObjRender_SetY"></a>

## ObjRender_SetY（引数：2）

- 書式　`ObjRender_SetY(id, y)`

**引数**

1. `id`（real）描画オブジェクトID
2. `y`（real）Y軸の座標（2Dはpx、3Dは空間座標）

- 処理　Y軸の座標（2Dはpx、3Dは空間座標）を変更する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetY)

---

<a id="dxFunction-ObjRender_SetZ"></a>

## ObjRender_SetZ（引数：2）

- 書式　`ObjRender_SetZ(id, z)`

**引数**

1. `id`（real）描画オブジェクトID
2. `z`（real）Z軸の座標（2Dはpx、3Dは空間座標）

- 処理　Z軸の座標（2Dはpx、3Dは空間座標）を変更する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetZ)

---

<a id="dxFunction-ObjRender_SetZTest"></a>

## ObjRender_SetZTest（引数：2）

- 書式　`ObjRender_SetZTest(id, enabled)`

**引数**

1. `id`（real）描画オブジェクトID
2. `enabled`（boolean）有効ならtrue

- 処理　深度テストを切り替える。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetZTest)

---

<a id="dxFunction-ObjRender_SetZWrite"></a>

## ObjRender_SetZWrite（引数：2）

- 書式　`ObjRender_SetZWrite(id, enabled)`

**引数**

1. `id`（real）描画オブジェクトID
2. `enabled`（boolean）有効ならtrue

- 処理　深度バッファへの書き込みを切り替える。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjRender_SetZWrite)

---

<a id="dxFunction-ObjShader_Create"></a>

## ObjShader_Create（引数：0）

- 書式　`ObjShader_Create()`

**引数：** なし


- 処理　メインスレッドでシェーダー用オブジェクトを初期化して登録する。
- 戻り値　real オブジェクトID。失敗時は−1。
- 注意　ファイルの読込には ObjShader_SetShaderF を使う。
- 使用例　`ObjShader_Create()`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjShader_Create)

---

<a id="dxFunction-ObjShader_ResetShader"></a>

## ObjShader_ResetShader（引数：1）

- 書式　`ObjShader_ResetShader(id)`

**引数**

1. `id`（real）描画オブジェクトID

- 処理　対象からシェーダーの割り当てを外す。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjShader_ResetShader)

---

<a id="dxFunction-ObjShader_SetFloat"></a>

## ObjShader_SetFloat（引数：3）

- 書式　`ObjShader_SetFloat(id, name, number)`

**引数**

1. `id`（real）シェーダーを持つ描画オブジェクトID
2. `name`（string）パラメーター名
3. `number`（real）実数値

- 処理　指定したシェーダーパラメーターに単精度の数値を設定する。
- 戻り値　返却なし
- 注意　対象が無効またはシェーダー未設定なら何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjShader_SetFloat)

---

<a id="dxFunction-ObjShader_SetFloatArray"></a>

## ObjShader_SetFloatArray（引数：3）

- 書式　`ObjShader_SetFloatArray(id, name, numbers)`

**引数**

1. `id`（real）シェーダーを持つ描画オブジェクトID
2. `name`（string）パラメーター名
3. `numbers`（real配列）実数の並び

- 処理　指定したシェーダーパラメーターに単精度の数値配列を設定する。
- 戻り値　返却なし
- 注意　対象が無効またはシェーダー未設定なら何もしない。要素数上限は536870911。
- 使用例　`ObjShader_SetFloatArray(id, "weights", [0.25, 0.5, 0.25])`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjShader_SetFloatArray)

---

<a id="dxFunction-ObjShader_SetMatrix"></a>

## ObjShader_SetMatrix（引数：3）

- 書式　`ObjShader_SetMatrix(id, name, matrix)`

**引数**

1. `id`（real）シェーダーを持つ描画オブジェクトID
2. `name`（string）パラメーター名
3. `matrix`（real配列）行順で並べた16要素

- 処理　指定したシェーダーパラメーターに4×4行列を設定する。
- 戻り値　返却なし
- 注意　対象が無効またはシェーダー未設定なら何もしない。16要素以外は無視する。
- 使用例　`ObjShader_SetMatrix(id, "world", [1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1])`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjShader_SetMatrix)

---

<a id="dxFunction-ObjShader_SetMatrixArray"></a>

## ObjShader_SetMatrixArray（引数：3）

- 書式　`ObjShader_SetMatrixArray(id, name, matrices)`

**引数**

1. `id`（real）シェーダーを持つ描画オブジェクトID
2. `name`（string）パラメーター名
3. `matrices`（real二次元配列）各行に行列1個分の16要素を行順で格納

- 処理　指定したシェーダーパラメーターに4×4行列の配列を設定する。
- 戻り値　返却なし
- 注意　対象が無効またはシェーダー未設定なら何もしない。行列数は33554431以下。1個でも16要素でなければ更新しない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjShader_SetMatrixArray)

---

<a id="dxFunction-ObjShader_SetShaderF"></a>

## ObjShader_SetShaderF（引数：2）

- 書式　`ObjShader_SetShaderF(id, path)`

**引数**

1. `id`（real）描画オブジェクトID
2. `path`（string）読み込むファイルのパス

- 処理　パスを正規化しファイルからシェーダーを作成して対象に設定する。
- 戻り値　boolean 成功ならtrue。対象無効ならfalse。
- 注意　作成失敗は設定処理後にエラーを通知する。
- 使用例　`ObjShader_SetShaderF(id, "effect.fx")`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjShader_SetShaderF)

---

<a id="dxFunction-ObjShader_SetShaderO"></a>

## ObjShader_SetShaderO（引数：2）

- 書式　`ObjShader_SetShaderO(dest, src)`

**引数**

1. `dest`（real）設定先の描画オブジェクトID
2. `src`（real）参照元の描画オブジェクトID

- 処理　参照元と同じシェーダーを設定先に割り当てる。
- 戻り値　boolean 成功ならtrue。
- 注意　どちらかのIDが無効または参照元にシェーダーがない場合はfalse。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjShader_SetShaderO)

---

<a id="dxFunction-ObjShader_SetTechnique"></a>

## ObjShader_SetTechnique（引数：2）

- 書式　`ObjShader_SetTechnique(id, technique)`

**引数**

1. `id`（real）シェーダーを持つ描画オブジェクトID
2. `technique`（string）テクニック名

- 処理　シェーダーで使用するテクニックを指定する。
- 戻り値　返却なし
- 注意　対象が無効またはシェーダー未設定なら何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjShader_SetTechnique)

---

<a id="dxFunction-ObjShader_SetTexture"></a>

## ObjShader_SetTexture（引数：3）

- 書式　`ObjShader_SetTexture(id, name, path)`

**引数**

1. `id`（real）シェーダーを持つ描画オブジェクトID
2. `name`（string）パラメーター名
3. `path`（string）読み込むファイルのパス

- 処理　指定したシェーダーパラメーターにテクスチャを設定する。
- 戻り値　返却なし
- 注意　対象が無効またはシェーダー未設定なら何もしない。キャッシュになければファイルから読み込む。失敗時は更新しない。
- 使用例　`ObjShader_SetTexture(id, "image", "image.png")`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjShader_SetTexture)

---

<a id="dxFunction-ObjShader_SetVector"></a>

## ObjShader_SetVector（引数：6）

- 書式　`ObjShader_SetVector(id, name, x, y, z, w)`

**引数**

1. `id`（real）シェーダーを持つ描画オブジェクトID
2. `name`（string）パラメーター名
3. `x`（real）第1成分
4. `y`（real）第2成分
5. `z`（real）第3成分
6. `w`（real）第4成分

- 処理　指定したシェーダーパラメーターに4成分のベクトルを設定する。
- 戻り値　返却なし
- 注意　対象が無効またはシェーダー未設定なら何もしない。成分は単精度に変換する。
- 使用例　`ObjShader_SetVector(id, "tint", 1, 0.5, 0, 1)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjShader_SetVector)

---

<a id="dxFunction-ObjSprite2D_SetDestCenter"></a>

## ObjSprite2D_SetDestCenter（引数：1）

- 書式　`ObjSprite2D_SetDestCenter(id)`

**引数**

1. `id`（real）2DスプライトID

- 処理　切り出し範囲の大きさを使い描画先矩形の中心を原点に合わせる。
- 戻り値　返却なし
- 注意　テクスチャと切り出し範囲を先に指定する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSprite2D_SetDestCenter)

---

<a id="dxFunction-ObjSprite2D_SetDestRect"></a>

## ObjSprite2D_SetDestRect（引数：5）

- 書式　`ObjSprite2D_SetDestRect(id, left, top, right, bottom)`

**引数**

1. `id`（real）2DスプライトID
2. `left`（real）左端（px）
3. `top`（real）上端（px）
4. `right`（real）右端（px）
5. `bottom`（real）下端（px）

- 処理　描画先の矩形を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。右端と下端は座標で指定する。
- 使用例　`ObjSprite2D_SetDestRect(id, -16, -16, 16, 16)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSprite2D_SetDestRect)

---

<a id="dxFunction-ObjSprite2D_SetSourceRect"></a>

## ObjSprite2D_SetSourceRect（引数：5）

- 書式　`ObjSprite2D_SetSourceRect(id, left, top, right, bottom)`

**引数**

1. `id`（real）2DスプライトID
2. `left`（real）左端（px）
3. `top`（real）上端（px）
4. `right`（real）右端（px）
5. `bottom`（real）下端（px）

- 処理　テクスチャの切り出し範囲を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。右端と下端は座標で指定する。
- 使用例　`ObjSprite2D_SetSourceRect(id, 0, 0, 32, 32)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSprite2D_SetSourceRect)

---

<a id="dxFunction-ObjSprite3D_SetBillboard"></a>

## ObjSprite3D_SetBillboard（引数：2）

- 書式　`ObjSprite3D_SetBillboard(id, enabled)`

**引数**

1. `id`（real）3DスプライトID
2. `enabled`（boolean）有効ならtrue

- 処理　スプライトをカメラに向けるビルボード描画を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSprite3D_SetBillboard)

---

<a id="dxFunction-ObjSprite3D_SetDestRect"></a>

## ObjSprite3D_SetDestRect（引数：5）

- 書式　`ObjSprite3D_SetDestRect(id, left, top, right, bottom)`

**引数**

1. `id`（real）3DスプライトID
2. `left`（real）左端（ローカル座標）
3. `top`（real）上端（ローカル座標）
4. `right`（real）右端（ローカル座標）
5. `bottom`（real）下端（ローカル座標）

- 処理　描画先の矩形を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。右端と下端は座標で指定する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSprite3D_SetDestRect)

---

<a id="dxFunction-ObjSprite3D_SetSourceDestRect"></a>

## ObjSprite3D_SetSourceDestRect（引数：5）

- 書式　`ObjSprite3D_SetSourceDestRect(id, left, top, right, bottom)`

**引数**

1. `id`（real）3DスプライトID
2. `left`（real）左端（px）
3. `top`（real）上端（px）
4. `right`（real）右端（px）
5. `bottom`（real）下端（px）

- 処理　切り出し範囲を設定し、その幅・高さを整数化して原点中心の描画先矩形を作る。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。
- 使用例　`ObjSprite3D_SetSourceDestRect(id, 0, 0, 64, 64)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSprite3D_SetSourceDestRect)

---

<a id="dxFunction-ObjSprite3D_SetSourceRect"></a>

## ObjSprite3D_SetSourceRect（引数：5）

- 書式　`ObjSprite3D_SetSourceRect(id, left, top, right, bottom)`

**引数**

1. `id`（real）3DスプライトID
2. `left`（real）左端（px）
3. `top`（real）上端（px）
4. `right`（real）右端（px）
5. `bottom`（real）下端（px）

- 処理　テクスチャの切り出し範囲を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。右端と下端は座標で指定する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSprite3D_SetSourceRect)

---

<a id="dxFunction-ObjSpriteList2D_AddVertex"></a>

## ObjSpriteList2D_AddVertex（引数：1）

- 書式　`ObjSpriteList2D_AddVertex(id)`

**引数**

1. `id`（real）2DスプライトリストID

- 処理　現在の位置、回転、拡大率を使ってスプライトの頂点を追加する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSpriteList2D_AddVertex)

---

<a id="dxFunction-ObjSpriteList2D_ClearVertexCount"></a>

## ObjSpriteList2D_ClearVertexCount（引数：1）

- 書式　`ObjSpriteList2D_ClearVertexCount(id)`

**引数**

1. `id`（real）2DスプライトリストID

- 処理　使用中の頂点数をクリアする。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSpriteList2D_ClearVertexCount)

---

<a id="dxFunction-ObjSpriteList2D_CloseVertex"></a>

## ObjSpriteList2D_CloseVertex（引数：1）

- 書式　`ObjSpriteList2D_CloseVertex(id)`

**引数**

1. `id`（real）2DスプライトリストID

- 処理　頂点追加を締め切り、位置と回転を0、拡大率を1に戻す。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSpriteList2D_CloseVertex)

---

<a id="dxFunction-ObjSpriteList2D_SetDestCenter"></a>

## ObjSpriteList2D_SetDestCenter（引数：1）

- 書式　`ObjSpriteList2D_SetDestCenter(id)`

**引数**

1. `id`（real）2DスプライトリストID

- 処理　切り出し範囲の大きさを使い描画先矩形の中心を原点に合わせる。
- 戻り値　返却なし
- 注意　テクスチャと切り出し範囲を先に指定する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSpriteList2D_SetDestCenter)

---

<a id="dxFunction-ObjSpriteList2D_SetDestRect"></a>

## ObjSpriteList2D_SetDestRect（引数：5）

- 書式　`ObjSpriteList2D_SetDestRect(id, left, top, right, bottom)`

**引数**

1. `id`（real）2DスプライトリストID
2. `left`（real）左端（px）
3. `top`（real）上端（px）
4. `right`（real）右端（px）
5. `bottom`（real）下端（px）

- 処理　描画先の矩形を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。右端と下端は座標で指定する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSpriteList2D_SetDestRect)

---

<a id="dxFunction-ObjSpriteList2D_SetSourceRect"></a>

## ObjSpriteList2D_SetSourceRect（引数：5）

- 書式　`ObjSpriteList2D_SetSourceRect(id, left, top, right, bottom)`

**引数**

1. `id`（real）2DスプライトリストID
2. `left`（real）左端（px）
3. `top`（real）上端（px）
4. `right`（real）右端（px）
5. `bottom`（real）下端（px）

- 処理　テクスチャの切り出し範囲を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。右端と下端は座標で指定する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSpriteList2D_SetSourceRect)

---

<a id="dxFunction-ObjText_Create"></a>

## ObjText_Create（引数：0）

- 書式　`ObjText_Create()`

**引数：** なし


- 処理　テキストオブジェクトを作成して管理側に登録する。
- 戻り値　real オブジェクトID。登録失敗時は−1。
- 注意　不要になったら Obj_Delete で削除する。
- 使用例　`ObjText_Create()`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_Create)

---

<a id="dxFunction-ObjText_GetTextLength"></a>

## ObjText_GetTextLength（引数：1）

- 書式　`ObjText_GetTextLength(id)`

**引数**

1. `id`（real）テキストオブジェクトID

- 処理　元の文字列の長さを取得する。
- 戻り値　real 半角換算の長さ。対象が無効なら値なし。
- 注意　Windowsの半角判定で1、それ以外は2として数える。
- 使用例　`ObjText_GetTextLength(id)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_GetTextLength)

---

<a id="dxFunction-ObjText_GetTextLengthCU"></a>

## ObjText_GetTextLengthCU（引数：1）

- 書式　`ObjText_GetTextLengthCU(id)`

**引数**

1. `id`（real）テキストオブジェクトID

- 処理　レイアウト後の各行の文字コード数の合計を取得する。
- 戻り値　real 全行の合計。対象が無効なら値なし。
- 注意　半角幅への換算は行わない。
- 使用例　`ObjText_GetTextLengthCU(id)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_GetTextLengthCU)

---

<a id="dxFunction-ObjText_GetTextLengthCUL"></a>

## ObjText_GetTextLengthCUL（引数：1）

- 書式　`ObjText_GetTextLengthCUL(id)`

**引数**

1. `id`（real）テキストオブジェクトID

- 処理　レイアウト後の各行の文字コード数を取得する。
- 戻り値　real配列 行ごとの個数。対象が無効なら値なし。
- 注意　行順に並ぶ。
- 使用例　`ObjText_GetTextLengthCUL(id)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_GetTextLengthCUL)

---

<a id="dxFunction-ObjText_GetTotalHeight"></a>

## ObjText_GetTotalHeight（引数：1）

- 書式　`ObjText_GetTotalHeight(id)`

**引数**

1. `id`（real）テキストオブジェクトID

- 処理　レイアウト全体の高さを取得する。
- 戻り値　real 高さ（px）。対象が無効なら値なし。
- 注意　文字数とは異なる。
- 使用例　`ObjText_GetTotalHeight(id)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_GetTotalHeight)

---

<a id="dxFunction-ObjText_GetTotalWidth"></a>

## ObjText_GetTotalWidth（引数：1）

- 書式　`ObjText_GetTotalWidth(id)`

**引数**

1. `id`（real）テキストオブジェクトID

- 処理　レイアウト全体の幅を取得する。
- 戻り値　real 幅（px）。対象が無効なら値なし。
- 注意　文字数とは異なる。
- 使用例　`ObjText_GetTotalWidth(id)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_GetTotalWidth)

---

<a id="dxFunction-ObjText_SetAutoTransCenter"></a>

## ObjText_SetAutoTransCenter（引数：2）

- 書式　`ObjText_SetAutoTransCenter(id, enabled)`

**引数**

1. `id`（real）テキストオブジェクトID
2. `enabled`（boolean）有効ならtrue

- 処理　変形中心の自動設定を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_SetAutoTransCenter)

---

<a id="dxFunction-ObjText_SetFontBold"></a>

## ObjText_SetFontBold（引数：2）

- 書式　`ObjText_SetFontBold(id, enabled)`

**引数**

1. `id`（real）テキストオブジェクトID
2. `enabled`（boolean）有効ならtrue

- 処理　太字を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_SetFontBold)

---

<a id="dxFunction-ObjText_SetFontBorderColor"></a>

## ObjText_SetFontBorderColor（引数：4）

- 書式　`ObjText_SetFontBorderColor(id, red, green, blue)`

**引数**

1. `id`（real）テキストオブジェクトID
2. `red`（real）赤（0～255）
3. `green`（real）緑（0～255）
4. `blue`（real）青（0～255）

- 処理　縁取りの色を設定する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_SetFontBorderColor)

---

<a id="dxFunction-ObjText_SetFontBorderType"></a>

## ObjText_SetFontBorderType（引数：2）

- 書式　`ObjText_SetFontBorderType(id, amount)`

**引数**

1. `id`（real）テキストオブジェクトID
2. `amount`（real）文字の縁取り方式（整数、BORDER_NONE、BORDER_FULL、BORDER_SHADOW）

- 処理　文字の縁取り方式を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 使用例　`ObjText_SetFontBorderType(id, BORDER_FULL)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_SetFontBorderType)

---

<a id="dxFunction-ObjText_SetFontBorderWidth"></a>

## ObjText_SetFontBorderWidth（引数：2）

- 書式　`ObjText_SetFontBorderWidth(id, amount)`

**引数**

1. `id`（real）テキストオブジェクトID
2. `amount`（real）縁取り幅（整数、0～8192px）

- 処理　縁取り幅を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。指定範囲外の値も無視する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_SetFontBorderWidth)

---

<a id="dxFunction-ObjText_SetFontColorBottom"></a>

## ObjText_SetFontColorBottom（引数：4）

- 書式　`ObjText_SetFontColorBottom(id, red, green, blue)`

**引数**

1. `id`（real）テキストオブジェクトID
2. `red`（real）赤（0～255）
3. `green`（real）緑（0～255）
4. `blue`（real）青（0～255）

- 処理　文字下端の色を設定する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_SetFontColorBottom)

---

<a id="dxFunction-ObjText_SetFontColorTop"></a>

## ObjText_SetFontColorTop（引数：4）

- 書式　`ObjText_SetFontColorTop(id, red, green, blue)`

**引数**

1. `id`（real）テキストオブジェクトID
2. `red`（real）赤（0～255）
3. `green`（real）緑（0～255）
4. `blue`（real）青（0～255）

- 処理　文字上端の色を設定する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_SetFontColorTop)

---

<a id="dxFunction-ObjText_SetFontSize"></a>

## ObjText_SetFontSize（引数：2）

- 書式　`ObjText_SetFontSize(id, amount)`

**引数**

1. `id`（real）テキストオブジェクトID
2. `amount`（real）文字サイズ（整数、−16384～16384）

- 処理　文字サイズを設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。指定範囲外の値も無視する。
- 使用例　`ObjText_SetFontSize(id, 24)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_SetFontSize)

---

<a id="dxFunction-ObjText_SetFontType"></a>

## ObjText_SetFontType（引数：2）

- 書式　`ObjText_SetFontType(id, name)`

**引数**

1. `id`（real）テキストオブジェクトID
2. `name`（string）フォント名

- 処理　描画用フォントを変更する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_SetFontType)

---

<a id="dxFunction-ObjText_SetHorizontalAlignment"></a>

## ObjText_SetHorizontalAlignment（引数：2）

- 書式　`ObjText_SetHorizontalAlignment(id, amount)`

**引数**

1. `id`（real）テキストオブジェクトID
2. `amount`（real）水平方向の配置（整数、ALIGNMENT_LEFT、ALIGNMENT_RIGHT、ALIGNMENT_CENTER）

- 処理　水平方向の配置を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 使用例　`ObjText_SetHorizontalAlignment(id, ALIGNMENT_CENTER)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_SetHorizontalAlignment)

---

<a id="dxFunction-ObjText_SetLinePitch"></a>

## ObjText_SetLinePitch（引数：2）

- 書式　`ObjText_SetLinePitch(id, amount)`

**引数**

1. `id`（real）テキストオブジェクトID
2. `amount`（real）行間隔（整数、px）

- 処理　行間隔を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_SetLinePitch)

---

<a id="dxFunction-ObjText_SetMaxHeight"></a>

## ObjText_SetMaxHeight（引数：2）

- 書式　`ObjText_SetMaxHeight(id, amount)`

**引数**

1. `id`（real）テキストオブジェクトID
2. `amount`（real）描画領域の最大高さ（整数、px）

- 処理　描画領域の最大高さを設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_SetMaxHeight)

---

<a id="dxFunction-ObjText_SetMaxWidth"></a>

## ObjText_SetMaxWidth（引数：2）

- 書式　`ObjText_SetMaxWidth(id, amount)`

**引数**

1. `id`（real）テキストオブジェクトID
2. `amount`（real）描画領域の最大幅（整数、px）

- 処理　描画領域の最大幅を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_SetMaxWidth)

---

<a id="dxFunction-ObjText_SetSidePitch"></a>

## ObjText_SetSidePitch（引数：2）

- 書式　`ObjText_SetSidePitch(id, amount)`

**引数**

1. `id`（real）テキストオブジェクトID
2. `amount`（real）文字間隔（整数、px）

- 処理　文字間隔を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_SetSidePitch)

---

<a id="dxFunction-ObjText_SetSyntacticAnalysis"></a>

## ObjText_SetSyntacticAnalysis（引数：2）

- 書式　`ObjText_SetSyntacticAnalysis(id, enabled)`

**引数**

1. `id`（real）テキストオブジェクトID
2. `enabled`（boolean）有効ならtrue

- 処理　テキストの構文解析を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_SetSyntacticAnalysis)

---

<a id="dxFunction-ObjText_SetText"></a>

## ObjText_SetText（引数：2）

- 書式　`ObjText_SetText(id, text)`

**引数**

1. `id`（real）テキストオブジェクトID
2. `text`（string）表示文字列

- 処理　表示する文字列を変更する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。
- 使用例　`ObjText_SetText(id, "Score")`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_SetText)

---

<a id="dxFunction-ObjText_SetTransCenter"></a>

## ObjText_SetTransCenter（引数：3）

- 書式　`ObjText_SetTransCenter(id, x, y)`

**引数**

1. `id`（real）テキストオブジェクトID
2. `x`（real）中心X（px）
3. `y`（real）中心Y（px）

- 処理　変形の中心座標を指定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。自動設定は ObjText_SetAutoTransCenter で切り替える。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_SetTransCenter)

---

<a id="dxFunction-ObjText_SetVertexColor"></a>

## ObjText_SetVertexColor（引数：5）

- 書式　`ObjText_SetVertexColor(id, alpha, red, green, blue)`

**引数**

1. `id`（real）テキストオブジェクトID
2. `alpha`（real）不透明度（0が透明、255が不透明）
3. `red`（real）赤（0～255）
4. `green`（real）緑（0～255）
5. `blue`（real）青（0～255）

- 処理　描画頂点の色と不透明度を設定する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 使用例　`ObjText_SetVertexColor(id, 200, 255, 128, 0)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjText_SetVertexColor)

---

<a id="dxFunction-ObjTrajectory3D_SetAlphaVariation"></a>

## ObjTrajectory3D_SetAlphaVariation（引数：2）

- 書式　`ObjTrajectory3D_SetAlphaVariation(id, diff)`

**引数**

1. `id`（real）3D軌跡ID
2. `diff`（real）更新ごとのアルファ減少量（非負整数）

- 処理　軌跡の透明化の速さを設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。負の整数は無視する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjTrajectory3D_SetAlphaVariation)

---

<a id="dxFunction-ObjTrajectory3D_SetComplementCount"></a>

## ObjTrajectory3D_SetComplementCount（引数：2）

- 書式　`ObjTrajectory3D_SetComplementCount(id, count)`

**引数**

1. `id`（real）3D軌跡ID
2. `count`（real）補間数（1～65536）

- 処理　軌跡の補間数を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。範囲外の整数は無視する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjTrajectory3D_SetComplementCount)

---

<a id="dxFunction-ObjTrajectory3D_SetInitialPoint"></a>

## ObjTrajectory3D_SetInitialPoint（引数：7）

- 書式　`ObjTrajectory3D_SetInitialPoint(id, x1, y1, z1, x2, y2, z2)`

**引数**

1. `id`（real）3D軌跡ID
2. `x1`（real）第1端点のX座標
3. `y1`（real）第1端点のY座標
4. `z1`（real）第1端点のZ座標
5. `x2`（real）第2端点のX座標
6. `y2`（real）第2端点のY座標
7. `z2`（real）第2端点のZ座標

- 処理　軌跡の初期線分を2点で指定する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 使用例　`ObjTrajectory3D_SetInitialPoint(id, -1, 0, 0, 1, 0, 0)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjTrajectory3D_SetInitialPoint)

---

