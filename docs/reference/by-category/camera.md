# 2D・3Dカメラ

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`Get2DCameraAngleZ`](#dxFunction-Get2DCameraAngleZ)
- [`Get2DCameraRatio`](#dxFunction-Get2DCameraRatio)
- [`Get2DCameraRatioX`](#dxFunction-Get2DCameraRatioX)
- [`Get2DCameraRatioY`](#dxFunction-Get2DCameraRatioY)
- [`Get2DCameraX`](#dxFunction-Get2DCameraX)
- [`Get2DCameraY`](#dxFunction-Get2DCameraY)
- [`GetCameraAzimuthAngle`](#dxFunction-GetCameraAzimuthAngle)
- [`GetCameraElevationAngle`](#dxFunction-GetCameraElevationAngle)
- [`GetCameraFocusX`](#dxFunction-GetCameraFocusX)
- [`GetCameraFocusY`](#dxFunction-GetCameraFocusY)
- [`GetCameraFocusZ`](#dxFunction-GetCameraFocusZ)
- [`GetCameraPitch`](#dxFunction-GetCameraPitch)
- [`GetCameraRadius`](#dxFunction-GetCameraRadius)
- [`GetCameraRoll`](#dxFunction-GetCameraRoll)
- [`GetCameraX`](#dxFunction-GetCameraX)
- [`GetCameraY`](#dxFunction-GetCameraY)
- [`GetCameraYaw`](#dxFunction-GetCameraYaw)
- [`GetCameraZ`](#dxFunction-GetCameraZ)
- [`Reset2DCamera`](#dxFunction-Reset2DCamera)
- [`Set2DCameraAngleZ`](#dxFunction-Set2DCameraAngleZ)
- [`Set2DCameraFocusX`](#dxFunction-Set2DCameraFocusX)
- [`Set2DCameraFocusY`](#dxFunction-Set2DCameraFocusY)
- [`Set2DCameraRatio`](#dxFunction-Set2DCameraRatio)
- [`Set2DCameraRatioX`](#dxFunction-Set2DCameraRatioX)
- [`Set2DCameraRatioY`](#dxFunction-Set2DCameraRatioY)
- [`SetCameraAzimuthAngle`](#dxFunction-SetCameraAzimuthAngle)
- [`SetCameraElevationAngle`](#dxFunction-SetCameraElevationAngle)
- [`SetCameraFocusX`](#dxFunction-SetCameraFocusX)
- [`SetCameraFocusXYZ`](#dxFunction-SetCameraFocusXYZ)
- [`SetCameraFocusY`](#dxFunction-SetCameraFocusY)
- [`SetCameraFocusZ`](#dxFunction-SetCameraFocusZ)
- [`SetCameraPerspectiveClip`](#dxFunction-SetCameraPerspectiveClip)
- [`SetCameraPitch`](#dxFunction-SetCameraPitch)
- [`SetCameraRadius`](#dxFunction-SetCameraRadius)
- [`SetCameraRoll`](#dxFunction-SetCameraRoll)
- [`SetCameraYaw`](#dxFunction-SetCameraYaw)

<a id="dxFunction-Get2DCameraAngleZ"></a>

## Get2DCameraAngleZ（引数：0）

- 書式　`Get2DCameraAngleZ()`

**引数：** なし


- 処理　2DカメラのZ軸回転角を参照する。
- 戻り値　real Z軸回転角（度）。
- 注意　3Dカメラの設定とは独立している。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Get2DCameraAngleZ)

---

<a id="dxFunction-Get2DCameraRatio"></a>

## Get2DCameraRatio（引数：0）

- 書式　`Get2DCameraRatio()`

**引数：** なし


- 処理　2Dカメラの両軸の拡大率を参照する。
- 戻り値　real 縦横の大きい方の拡大率（1が等倍）。
- 注意　各軸の倍率には Get2DCameraRatioX と Get2DCameraRatioY を使う。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Get2DCameraRatio)

---

<a id="dxFunction-Get2DCameraRatioX"></a>

## Get2DCameraRatioX（引数：0）

- 書式　`Get2DCameraRatioX()`

**引数：** なし


- 処理　2Dカメラの横方向の拡大率を参照する。
- 戻り値　real 横方向の拡大率（1が等倍）。
- 注意　3Dカメラの設定とは独立している。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Get2DCameraRatioX)

---

<a id="dxFunction-Get2DCameraRatioY"></a>

## Get2DCameraRatioY（引数：0）

- 書式　`Get2DCameraRatioY()`

**引数：** なし


- 処理　2Dカメラの縦方向の拡大率を参照する。
- 戻り値　real 縦方向の拡大率（1が等倍）。
- 注意　3Dカメラの設定とは独立している。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Get2DCameraRatioY)

---

<a id="dxFunction-Get2DCameraX"></a>

## Get2DCameraX（引数：0）

- 書式　`Get2DCameraX()`

**引数：** なし


- 処理　2Dカメラの注視点のX座標を参照する。
- 戻り値　real 注視点のX座標（px）。
- 注意　3Dカメラの設定とは独立している。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Get2DCameraX)

---

<a id="dxFunction-Get2DCameraY"></a>

## Get2DCameraY（引数：0）

- 書式　`Get2DCameraY()`

**引数：** なし


- 処理　2Dカメラの注視点のY座標を参照する。
- 戻り値　real 注視点のY座標（px）。
- 注意　3Dカメラの設定とは独立している。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Get2DCameraY)

---

<a id="dxFunction-GetCameraAzimuthAngle"></a>

## GetCameraAzimuthAngle（引数：0）

- 書式　`GetCameraAzimuthAngle()`

**引数：** なし


- 処理　3Dカメラの方位角を読み取る。
- 戻り値　real 方位角（度、XZ平面で+Xを0として+Z方向が正）。
- 注意　設定値は単精度の丸めを含む。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetCameraAzimuthAngle)

---

<a id="dxFunction-GetCameraElevationAngle"></a>

## GetCameraElevationAngle（引数：0）

- 書式　`GetCameraElevationAngle()`

**引数：** なし


- 処理　3Dカメラの仰角を読み取る。
- 戻り値　real 仰角（度、+Y方向が正）。
- 注意　設定値は単精度の丸めを含む。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetCameraElevationAngle)

---

<a id="dxFunction-GetCameraFocusX"></a>

## GetCameraFocusX（引数：0）

- 書式　`GetCameraFocusX()`

**引数：** なし


- 処理　3Dカメラの注視点のX座標を読み取る。
- 戻り値　real 注視点のX座標（空間座標単位）。
- 注意　設定値は単精度の丸めを含む。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetCameraFocusX)

---

<a id="dxFunction-GetCameraFocusY"></a>

## GetCameraFocusY（引数：0）

- 書式　`GetCameraFocusY()`

**引数：** なし


- 処理　3Dカメラの注視点のY座標を読み取る。
- 戻り値　real 注視点のY座標（空間座標単位）。
- 注意　設定値は単精度の丸めを含む。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetCameraFocusY)

---

<a id="dxFunction-GetCameraFocusZ"></a>

## GetCameraFocusZ（引数：0）

- 書式　`GetCameraFocusZ()`

**引数：** なし


- 処理　3Dカメラの注視点のZ座標を読み取る。
- 戻り値　real 注視点のZ座標（空間座標単位）。
- 注意　設定値は単精度の丸めを含む。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetCameraFocusZ)

---

<a id="dxFunction-GetCameraPitch"></a>

## GetCameraPitch（引数：0）

- 書式　`GetCameraPitch()`

**引数：** なし


- 処理　3Dカメラのピッチ角を読み取る。
- 戻り値　real ピッチ角（度）。
- 注意　設定値は単精度の丸めを含む。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetCameraPitch)

---

<a id="dxFunction-GetCameraRadius"></a>

## GetCameraRadius（引数：0）

- 書式　`GetCameraRadius()`

**引数：** なし


- 処理　3Dカメラの注視点を中心とする半径を読み取る。
- 戻り値　real 注視点を中心とする半径（空間座標単位）。
- 注意　設定値は単精度の丸めを含む。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetCameraRadius)

---

<a id="dxFunction-GetCameraRoll"></a>

## GetCameraRoll（引数：0）

- 書式　`GetCameraRoll()`

**引数：** なし


- 処理　3Dカメラのロール角を読み取る。
- 戻り値　real ロール角（度）。
- 注意　設定値は単精度の丸めを含む。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetCameraRoll)

---

<a id="dxFunction-GetCameraX"></a>

## GetCameraX（引数：0）

- 書式　`GetCameraX()`

**引数：** なし


- 処理　3Dカメラの注視点、半径、方位角、仰角から位置を求める。
- 戻り値　real 視点のX座標。
- 注意　注視点の位置は GetCameraFocusX で取得する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetCameraX)

---

<a id="dxFunction-GetCameraY"></a>

## GetCameraY（引数：0）

- 書式　`GetCameraY()`

**引数：** なし


- 処理　3Dカメラの注視点、半径、方位角、仰角から位置を求める。
- 戻り値　real 視点のY座標。
- 注意　注視点の位置は GetCameraFocusY で取得する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetCameraY)

---

<a id="dxFunction-GetCameraYaw"></a>

## GetCameraYaw（引数：0）

- 書式　`GetCameraYaw()`

**引数：** なし


- 処理　3Dカメラのヨー角を読み取る。
- 戻り値　real ヨー角（度）。
- 注意　設定値は単精度の丸めを含む。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetCameraYaw)

---

<a id="dxFunction-GetCameraZ"></a>

## GetCameraZ（引数：0）

- 書式　`GetCameraZ()`

**引数：** なし


- 処理　3Dカメラの注視点、半径、方位角、仰角から位置を求める。
- 戻り値　real 視点のZ座標。
- 注意　注視点の位置は GetCameraFocusZ で取得する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetCameraZ)

---

<a id="dxFunction-Reset2DCamera"></a>

## Reset2DCamera（引数：0）

- 書式　`Reset2DCamera()`

**引数：** なし


- 処理　2Dカメラを初期位置、両軸等倍、回転0度、画面全体のクリップ範囲に戻す。
- 戻り値　返却なし
- 注意　リセット位置が未指定なら画面中央を使う。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Reset2DCamera)

---

<a id="dxFunction-Set2DCameraAngleZ"></a>

## Set2DCameraAngleZ（引数：1）

- 書式　`Set2DCameraAngleZ(amount)`

**引数**

1. `amount`（real）Z軸回転角（度）

- 処理　2DカメラのZ軸回転角を設定する。
- 戻り値　返却なし
- 注意　入力は単精度に変換される。
- 使用例　`Set2DCameraAngleZ(30)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Set2DCameraAngleZ)

---

<a id="dxFunction-Set2DCameraFocusX"></a>

## Set2DCameraFocusX（引数：1）

- 書式　`Set2DCameraFocusX(amount)`

**引数**

1. `amount`（real）注視点のX座標（px）

- 処理　2Dカメラの注視点のX座標を設定する。
- 戻り値　返却なし
- 注意　入力は単精度に変換される。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Set2DCameraFocusX)

---

<a id="dxFunction-Set2DCameraFocusY"></a>

## Set2DCameraFocusY（引数：1）

- 書式　`Set2DCameraFocusY(amount)`

**引数**

1. `amount`（real）注視点のY座標（px）

- 処理　2Dカメラの注視点のY座標を設定する。
- 戻り値　返却なし
- 注意　入力は単精度に変換される。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Set2DCameraFocusY)

---

<a id="dxFunction-Set2DCameraRatio"></a>

## Set2DCameraRatio（引数：1）

- 書式　`Set2DCameraRatio(amount)`

**引数**

1. `amount`（real）両軸の拡大率（1が等倍）

- 処理　2Dカメラの両軸の拡大率を設定する。
- 戻り値　返却なし
- 注意　入力は単精度に変換される。
- 使用例　`Set2DCameraRatio(1.5)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Set2DCameraRatio)

---

<a id="dxFunction-Set2DCameraRatioX"></a>

## Set2DCameraRatioX（引数：1）

- 書式　`Set2DCameraRatioX(amount)`

**引数**

1. `amount`（real）横方向の拡大率（1が等倍）

- 処理　2Dカメラの横方向の拡大率を設定する。
- 戻り値　返却なし
- 注意　入力は単精度に変換される。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Set2DCameraRatioX)

---

<a id="dxFunction-Set2DCameraRatioY"></a>

## Set2DCameraRatioY（引数：1）

- 書式　`Set2DCameraRatioY(amount)`

**引数**

1. `amount`（real）縦方向の拡大率（1が等倍）

- 処理　2Dカメラの縦方向の拡大率を設定する。
- 戻り値　返却なし
- 注意　入力は単精度に変換される。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-Set2DCameraRatioY)

---

<a id="dxFunction-SetCameraAzimuthAngle"></a>

## SetCameraAzimuthAngle（引数：1）

- 書式　`SetCameraAzimuthAngle(amount)`

**引数**

1. `amount`（real）方位角（度、XZ平面で+Xを0として+Z方向が正）

- 処理　3Dカメラの方位角を設定する。
- 戻り値　返却なし
- 注意　単精度に変換して保持する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-SetCameraAzimuthAngle)

---

<a id="dxFunction-SetCameraElevationAngle"></a>

## SetCameraElevationAngle（引数：1）

- 書式　`SetCameraElevationAngle(amount)`

**引数**

1. `amount`（real）仰角（度、+Y方向が正）

- 処理　3Dカメラの仰角を設定する。
- 戻り値　返却なし
- 注意　単精度に変換して保持する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-SetCameraElevationAngle)

---

<a id="dxFunction-SetCameraFocusX"></a>

## SetCameraFocusX（引数：1）

- 書式　`SetCameraFocusX(amount)`

**引数**

1. `amount`（real）注視点のX座標（空間座標単位）

- 処理　3Dカメラの注視点のX座標を設定する。
- 戻り値　返却なし
- 注意　単精度に変換して保持する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-SetCameraFocusX)

---

<a id="dxFunction-SetCameraFocusXYZ"></a>

## SetCameraFocusXYZ（引数：3）

- 書式　`SetCameraFocusXYZ(x, y, z)`

**引数**

1. `x`（real）X座標
2. `y`（real）Y座標
3. `z`（real）Z座標

- 処理　3Dカメラの注視点を3軸まとめて設定する。
- 戻り値　返却なし
- 注意　各値を単精度に変換する。
- 使用例　`SetCameraFocusXYZ(0, 0, 0)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-SetCameraFocusXYZ)

---

<a id="dxFunction-SetCameraFocusY"></a>

## SetCameraFocusY（引数：1）

- 書式　`SetCameraFocusY(amount)`

**引数**

1. `amount`（real）注視点のY座標（空間座標単位）

- 処理　3Dカメラの注視点のY座標を設定する。
- 戻り値　返却なし
- 注意　単精度に変換して保持する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-SetCameraFocusY)

---

<a id="dxFunction-SetCameraFocusZ"></a>

## SetCameraFocusZ（引数：1）

- 書式　`SetCameraFocusZ(amount)`

**引数**

1. `amount`（real）注視点のZ座標（空間座標単位）

- 処理　3Dカメラの注視点のZ座標を設定する。
- 戻り値　返却なし
- 注意　単精度に変換して保持する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-SetCameraFocusZ)

---

<a id="dxFunction-SetCameraPerspectiveClip"></a>

## SetCameraPerspectiveClip（引数：2）

- 書式　`SetCameraPerspectiveClip(near, far)`

**引数**

1. `near`（real）手前のクリップ距離
2. `far`（real）奥のクリップ距離

- 処理　描画画面の幅・高さと指定した距離で3Dカメラの投影行列を再設定する。
- 戻り値　返却なし
- 注意　正の距離で手前より奥を大きく指定する。
- 使用例　`SetCameraPerspectiveClip(1, 2000)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-SetCameraPerspectiveClip)

---

<a id="dxFunction-SetCameraPitch"></a>

## SetCameraPitch（引数：1）

- 書式　`SetCameraPitch(amount)`

**引数**

1. `amount`（real）ピッチ角（度）

- 処理　3Dカメラのピッチ角を設定する。
- 戻り値　返却なし
- 注意　単精度に変換して保持する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-SetCameraPitch)

---

<a id="dxFunction-SetCameraRadius"></a>

## SetCameraRadius（引数：1）

- 書式　`SetCameraRadius(amount)`

**引数**

1. `amount`（real）注視点を中心とする半径（空間座標単位）

- 処理　3Dカメラの注視点を中心とする半径を設定する。
- 戻り値　返却なし
- 注意　単精度に変換して保持する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-SetCameraRadius)

---

<a id="dxFunction-SetCameraRoll"></a>

## SetCameraRoll（引数：1）

- 書式　`SetCameraRoll(amount)`

**引数**

1. `amount`（real）ロール角（度）

- 処理　3Dカメラのロール角を設定する。
- 戻り値　返却なし
- 注意　単精度に変換して保持する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-SetCameraRoll)

---

<a id="dxFunction-SetCameraYaw"></a>

## SetCameraYaw（引数：1）

- 書式　`SetCameraYaw(amount)`

**引数**

1. `amount`（real）ヨー角（度）

- 処理　3Dカメラのヨー角を設定する。
- 戻り値　返却なし
- 注意　単精度に変換して保持する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-SetCameraYaw)

---

