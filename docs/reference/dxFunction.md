# 描画・音声・オブジェクト（222 件）

Reforge 1.0.1 · 配布用ソース `66d4b383903ef7f3587757765e9a820696f4aad7` · 静的調査（実機未検証）

[関数索引に戻る](functions.md)

<a id="dxFunction-CreateRenderTarget"></a>

## CreateRenderTarget

- 書式　`CreateRenderTarget(name)`
- 引数
  - `name`（string） 描画先テクスチャ名
- 処理　名前を指定して描画先テクスチャを作成し登録する。
- 戻り値　boolean 作成成功または同名の登録があればtrue。
- 使用例　`CreateRenderTarget("buffer")`
- 注意　既存の登録があれば作り直さない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1222) / [実装 `DxScript::Func_CreateRenderTarget`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L38)

<a id="dxFunction-Get2DCameraAngleZ"></a>

## Get2DCameraAngleZ

- 書式　`Get2DCameraAngleZ()`
- 引数なし
- 処理　2DカメラのZ軸回転角を参照する。
- 戻り値　real Z軸回転角（度）。
- 注意　3Dカメラの設定とは独立している。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1268) / [実装 `DxScript::Func_Get2DCameraAngleZ`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L423)

<a id="dxFunction-Get2DCameraRatio"></a>

## Get2DCameraRatio

- 書式　`Get2DCameraRatio()`
- 引数なし
- 処理　2Dカメラの両軸の拡大率を参照する。
- 戻り値　real 縦横の大きい方の拡大率（1が等倍）。
- 注意　各軸の倍率には Get2DCameraRatioX と Get2DCameraRatioY を使う。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1269) / [実装 `DxScript::Func_Get2DCameraRatio`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L429)

<a id="dxFunction-Get2DCameraRatioX"></a>

## Get2DCameraRatioX

- 書式　`Get2DCameraRatioX()`
- 引数なし
- 処理　2Dカメラの横方向の拡大率を参照する。
- 戻り値　real 横方向の拡大率（1が等倍）。
- 注意　3Dカメラの設定とは独立している。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1270) / [実装 `DxScript::Func_Get2DCameraRatioX`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L435)

<a id="dxFunction-Get2DCameraRatioY"></a>

## Get2DCameraRatioY

- 書式　`Get2DCameraRatioY()`
- 引数なし
- 処理　2Dカメラの縦方向の拡大率を参照する。
- 戻り値　real 縦方向の拡大率（1が等倍）。
- 注意　3Dカメラの設定とは独立している。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1271) / [実装 `DxScript::Func_Get2DCameraRatioY`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L441)

<a id="dxFunction-Get2DCameraX"></a>

## Get2DCameraX

- 書式　`Get2DCameraX()`
- 引数なし
- 処理　2Dカメラの注視点のX座標を参照する。
- 戻り値　real 注視点のX座標（px）。
- 注意　3Dカメラの設定とは独立している。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1266) / [実装 `DxScript::Func_Get2DCameraX`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L411)

<a id="dxFunction-Get2DCameraY"></a>

## Get2DCameraY

- 書式　`Get2DCameraY()`
- 引数なし
- 処理　2Dカメラの注視点のY座標を参照する。
- 戻り値　real 注視点のY座標（px）。
- 注意　3Dカメラの設定とは独立している。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1267) / [実装 `DxScript::Func_Get2DCameraY`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L417)

<a id="dxFunction-Get2dPosition"></a>

## Get2dPosition

- 書式　`Get2dPosition(x, y, z)`
- 引数
  - `x`（real） X座標
  - `y`（real） Y座標
  - `z`（real） Z座標
- 処理　指定した3D座標をカメラで画面に投影する。
- 戻り値　real配列 画面座標 [X, Y]（px）。
- 使用例　`Get2dPosition(0, 0, 0)`
- 注意　深度は含まない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1276) / [実装 `DxScript::Func_Get2dPosition`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1974)

<a id="dxFunction-GetCameraAzimuthAngle"></a>

## GetCameraAzimuthAngle

- 書式　`GetCameraAzimuthAngle()`
- 引数なし
- 処理　3Dカメラの方位角を読み取る。
- 戻り値　real 方位角（度、XZ平面で+Xを0として+Z方向が正）。
- 注意　設定値は単精度の丸めを含む。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1251) / [実装 `DxScript::Func_GetCameraAzimuthAngle`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L320)

<a id="dxFunction-GetCameraElevationAngle"></a>

## GetCameraElevationAngle

- 書式　`GetCameraElevationAngle()`
- 引数なし
- 処理　3Dカメラの仰角を読み取る。
- 戻り値　real 仰角（度、+Y方向が正）。
- 注意　設定値は単精度の丸めを含む。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1252) / [実装 `DxScript::Func_GetCameraElevationAngle`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L326)

<a id="dxFunction-GetCameraFocusX"></a>

## GetCameraFocusX

- 書式　`GetCameraFocusX()`
- 引数なし
- 処理　3Dカメラの注視点のX座標を読み取る。
- 戻り値　real 注視点のX座標（空間座標単位）。
- 注意　設定値は単精度の丸めを含む。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1247) / [実装 `DxScript::Func_GetCameraFocusX`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L296)

<a id="dxFunction-GetCameraFocusY"></a>

## GetCameraFocusY

- 書式　`GetCameraFocusY()`
- 引数なし
- 処理　3Dカメラの注視点のY座標を読み取る。
- 戻り値　real 注視点のY座標（空間座標単位）。
- 注意　設定値は単精度の丸めを含む。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1248) / [実装 `DxScript::Func_GetCameraFocusY`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L302)

<a id="dxFunction-GetCameraFocusZ"></a>

## GetCameraFocusZ

- 書式　`GetCameraFocusZ()`
- 引数なし
- 処理　3Dカメラの注視点のZ座標を読み取る。
- 戻り値　real 注視点のZ座標（空間座標単位）。
- 注意　設定値は単精度の丸めを含む。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1249) / [実装 `DxScript::Func_GetCameraFocusZ`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L308)

<a id="dxFunction-GetCameraPitch"></a>

## GetCameraPitch

- 書式　`GetCameraPitch()`
- 引数なし
- 処理　3Dカメラのピッチ角を読み取る。
- 戻り値　real ピッチ角（度）。
- 注意　設定値は単精度の丸めを含む。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1254) / [実装 `DxScript::Func_GetCameraPitch`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L338)

<a id="dxFunction-GetCameraRadius"></a>

## GetCameraRadius

- 書式　`GetCameraRadius()`
- 引数なし
- 処理　3Dカメラの注視点を中心とする半径を読み取る。
- 戻り値　real 注視点を中心とする半径（空間座標単位）。
- 注意　設定値は単精度の丸めを含む。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1250) / [実装 `DxScript::Func_GetCameraRadius`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L314)

<a id="dxFunction-GetCameraRoll"></a>

## GetCameraRoll

- 書式　`GetCameraRoll()`
- 引数なし
- 処理　3Dカメラのロール角を読み取る。
- 戻り値　real ロール角（度）。
- 注意　設定値は単精度の丸めを含む。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1255) / [実装 `DxScript::Func_GetCameraRoll`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L344)

<a id="dxFunction-GetCameraX"></a>

## GetCameraX

- 書式　`GetCameraX()`
- 引数なし
- 処理　3Dカメラの注視点、半径、方位角、仰角から位置を求める。
- 戻り値　real 視点のX座標。
- 注意　注視点の位置は GetCameraFocusX で取得する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1244) / [実装 `DxScript::Func_GetCameraX`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L278)

<a id="dxFunction-GetCameraY"></a>

## GetCameraY

- 書式　`GetCameraY()`
- 引数なし
- 処理　3Dカメラの注視点、半径、方位角、仰角から位置を求める。
- 戻り値　real 視点のY座標。
- 注意　注視点の位置は GetCameraFocusY で取得する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1245) / [実装 `DxScript::Func_GetCameraY`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L284)

<a id="dxFunction-GetCameraYaw"></a>

## GetCameraYaw

- 書式　`GetCameraYaw()`
- 引数なし
- 処理　3Dカメラのヨー角を読み取る。
- 戻り値　real ヨー角（度）。
- 注意　設定値は単精度の丸めを含む。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1253) / [実装 `DxScript::Func_GetCameraYaw`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L332)

<a id="dxFunction-GetCameraZ"></a>

## GetCameraZ

- 書式　`GetCameraZ()`
- 引数なし
- 処理　3Dカメラの注視点、半径、方位角、仰角から位置を求める。
- 戻り値　real 視点のZ座標。
- 注意　注視点の位置は GetCameraFocusZ で取得する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1246) / [実装 `DxScript::Func_GetCameraZ`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L290)

<a id="dxFunction-GetKeyState"></a>

## GetKeyState

- 書式　`GetKeyState(key)`
- 引数
  - `key`（real） キーボードのキーコード
- 処理　キーボードの入力状態を取得する。
- 戻り値　real KEY_FREE（未押下）、KEY_PUSH（押下直後）、KEY_HOLD（押下中）、KEY_PULL（解放直後）。
- 使用例　`GetKeyState(KEY_ESCAPE)`
- 注意　範囲外または未登録なら KEY_FREE。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1204) / [実装 `DxScript::Func_GetKeyState`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1806)

<a id="dxFunction-GetMouseMoveZ"></a>

## GetMouseMoveZ

- 書式　`GetMouseMoveZ()`
- 引数なし
- 処理　マウスホイールの入力を読み取る。
- 戻り値　real DirectInputのZ方向移動量。
- 使用例　`GetMouseMoveZ()`
- 注意　累積位置ではなく移動量。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1207) / [実装 `DxScript::Func_GetMouseMoveZ`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1825)

<a id="dxFunction-GetMouseState"></a>

## GetMouseState

- 書式　`GetMouseState(button)`
- 引数
  - `button`（real） MOUSE_LEFT、MOUSE_RIGHT、MOUSE_MIDDLE など
- 処理　マウスボタンの入力状態を取得する。
- 戻り値　real KEY_FREE（未押下）、KEY_PUSH（押下直後）、KEY_HOLD（押下中）、KEY_PULL（解放直後）。
- 使用例　`GetMouseState(MOUSE_LEFT)`
- 注意　範囲外または未登録なら KEY_FREE。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1208) / [実装 `DxScript::Func_GetMouseState`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1831)

<a id="dxFunction-GetMouseX"></a>

## GetMouseX

- 書式　`GetMouseX()`
- 引数なし
- 処理　カーソルのクライアント座標を描画画面の寸法に換算する。
- 戻り値　real マウスのX座標（px）。
- 使用例　`GetMouseX()`
- 注意　ウィンドウの表示倍率を反映した座標。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1205) / [実装 `DxScript::Func_GetMouseX`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1813)

<a id="dxFunction-GetMouseY"></a>

## GetMouseY

- 書式　`GetMouseY()`
- 引数なし
- 処理　カーソルのクライアント座標を描画画面の寸法に換算する。
- 戻り値　real マウスのY座標（px）。
- 使用例　`GetMouseY()`
- 注意　ウィンドウの表示倍率を反映した座標。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1206) / [実装 `DxScript::Func_GetMouseY`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1819)

<a id="dxFunction-GetObject2dPosition"></a>

## GetObject2dPosition

- 書式　`GetObject2dPosition(id)`
- 引数
  - `id`（real） 描画オブジェクトID
- 処理　描画オブジェクトの位置をカメラで画面に投影する。
- 戻り値　real配列 画面座標 [X, Y]（px）。
- 注意　対象が無効ならエラー。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1275) / [実装 `DxScript::Func_GetObject2dPosition`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1966)

<a id="dxFunction-GetObjectDistance"></a>

## GetObjectDistance

- 書式　`GetObjectDistance(first, second)`
- 引数
  - `first`（real） 描画オブジェクトID
  - `second`（real） もう一方の描画オブジェクトID
- 処理　位置の差を軸ごとに整数化してから3次元の直線距離を求める。
- 戻り値　real 距離。どちらかが無効、または差の整数変換失敗なら−1。
- 使用例　`GetObjectDistance(id1, id2)`
- 注意　小数部を落とすため、異なる位置でも0になる場合がある。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1274) / [実装 `DxScript::Func_GetObjectDistance`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1944)

<a id="dxFunction-GetScreenHeight"></a>

## GetScreenHeight

- 書式　`GetScreenHeight()`
- 引数なし
- 処理　描画画面の高さを調べる。
- 戻り値　real 画面の高さ（px）。
- 使用例　`GetScreenHeight()`
- 注意　ステージ枠の寸法とは異なる場合がある。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1214) / [実装 `DxScript::Func_GetScreenHeight`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L14)

<a id="dxFunction-GetScreenWidth"></a>

## GetScreenWidth

- 書式　`GetScreenWidth()`
- 引数なし
- 処理　描画画面の幅を調べる。
- 戻り値　real 画面の幅（px）。
- 使用例　`GetScreenWidth()`
- 注意　ステージ枠の寸法とは異なる場合がある。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1213) / [実装 `DxScript::Func_GetScreenWidth`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L8)

<a id="dxFunction-GetTextureHeight"></a>

## GetTextureHeight

- 書式　`GetTextureHeight(path)`
- 引数
  - `path`（string） 読み込むファイルのパス
- 処理　正規化したパスで登録された画像情報を検索する。
- 戻り値　real 画像の高さ（px）。未登録なら0。
- 注意　この照会で新規読込は行わない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1219) / [実装 `DxScript::Func_GetTextureHeight`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1925)

<a id="dxFunction-GetTextureWidth"></a>

## GetTextureWidth

- 書式　`GetTextureWidth(path)`
- 引数
  - `path`（string） 読み込むファイルのパス
- 処理　正規化したパスで登録された画像情報を検索する。
- 戻り値　real 画像の幅（px）。未登録なら0。
- 注意　この照会で新規読込は行わない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1218) / [実装 `DxScript::Func_GetTextureWidth`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1907)

<a id="dxFunction-GetTransitionRenderTargetName"></a>

## GetTransitionRenderTargetName

- 書式　`GetTransitionRenderTargetName()`
- 引数なし
- 処理　画面遷移に使う描画先の予約名を取得する。
- 戻り値　string 描画先名。
- 注意　この照会では画像を保存しない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1224) / [実装 `DxScript::Func_GetTransitionRenderTargetName`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L77)

<a id="dxFunction-GetVirtualKeyState"></a>

## GetVirtualKeyState

- 書式　`GetVirtualKeyState(id)`
- 引数
  - `id`（real） 仮想キーID（整数）
- 処理　仮想キーの入力状態を取得する。
- 戻り値　real KEY_FREE（未押下）、KEY_PUSH（押下直後）、KEY_HOLD（押下中）、KEY_PULL（解放直後）。
- 使用例　`GetVirtualKeyState(id)`
- 注意　範囲外または未登録なら KEY_FREE。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1209) / [実装 `DxScript::Func_GetVirtualKeyState`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1837)

<a id="dxFunction-InstallFont"></a>

## InstallFont

- 書式　`InstallFont(path)`
- 引数
  - `path`（string） 読み込むファイルのパス
- 処理　フォントファイルをテキスト描画部に追加する。
- 戻り値　boolean 成功ならtrue。描画部なし、読込失敗時はfalse。
- 注意　捕捉した読込例外やメモリ不足はログに記録される。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1194) / [実装 `DxScript::Func_InstallFont`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1695)

<a id="dxFunction-IsPixelShaderSupported"></a>

## IsPixelShaderSupported

- 書式　`IsPixelShaderSupported(major, minor)`
- 引数
  - `major`（real） メジャーバージョン（0～255）
  - `minor`（real） マイナーバージョン（0～255）
- 処理　両値に0.5を足して整数化し、指定したピクセルシェーダーへの対応を調べる。
- 戻り値　boolean 対応していればtrue。
- 使用例　`IsPixelShaderSupported(3, 0)`
- 注意　変換失敗や整数化後の範囲外はfalse。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1227) / [実装 `DxScript::Func_IsPixelShaderSupported`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L128)

<a id="dxFunction-LoadSound"></a>

## LoadSound

- 書式　`LoadSound(path)`
- 引数
  - `path`（string） 読み込むファイルのパス
- 処理　音声のパスを正規化して再生用のデータを登録する。
- 戻り値　boolean 登録済みまたは読込成功ならtrue、取得失敗ならfalse。
- 使用例　`LoadSound("effect.wav")`
- 注意　パスを指定する再生関数より先に呼ぶ。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1197) / [実装 `DxScript::Func_LoadSound`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1716)

<a id="dxFunction-LoadTexture"></a>

## LoadTexture

- 書式　`LoadTexture(path)`
- 引数
  - `path`（string） 読み込むファイルのパス
- 処理　正規化したパスで画像を検索し、未登録なら読み込んで保持する。
- 戻り値　boolean 描画用テクスチャを取得できればtrue。
- 使用例　`LoadTexture("image.png")`
- 注意　既存のテクスチャは再利用する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1215) / [実装 `DxScript::Func_LoadTexture`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1866)

<a id="dxFunction-LoadTextureInLoadThread"></a>

## LoadTextureInLoadThread

- 書式　`LoadTextureInLoadThread(path)`
- 引数
  - `path`（string） 読み込むファイルのパス
- 処理　未登録の画像を読込スレッドに依頼して保持する。
- 戻り値　boolean 登録済みまたは依頼成功ならtrue。
- 注意　trueでも読み込みの完了は保証されない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1216) / [実装 `DxScript::Func_LoadTextureInLoadThread`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1881)

<a id="dxFunction-ObjFileB_GetPointer"></a>

## ObjFileB_GetPointer

- 書式　`ObjFileB_GetPointer(id)`
- 引数
  - `id`（real） バイナリファイルID
- 処理　読み取り位置を取得する。
- 戻り値　real 先頭からのバイト数。対象無効なら−1。
- 注意　先頭は0。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1446) / [実装 `DxScript::Func_ObjFileB_GetPointer`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3533)

<a id="dxFunction-ObjFileB_ReadBoolean"></a>

## ObjFileB_ReadBoolean

- 書式　`ObjFileB_ReadBoolean(id)`
- 引数
  - `id`（real） バイナリファイルID
- 処理　現在位置から1バイトを読み、位置を1バイト進める。
- 戻り値　boolean 0はfalse、1はtrue。対象無効ならrealの−1。
- 使用例　`ObjFileB_ReadBoolean(id)`
- 注意　残量不足はエラー。0と1以外のバイトもエラー。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1448) / [実装 `DxScript::Func_ObjFileB_ReadBoolean`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3558)

<a id="dxFunction-ObjFileB_ReadByte"></a>

## ObjFileB_ReadByte

- 書式　`ObjFileB_ReadByte(id)`
- 引数
  - `id`（real） バイナリファイルID
- 処理　現在位置から1バイトを読み、位置を1バイト進める。
- 戻り値　real 符号付き8ビット整数（標準のWindowsビルド）。対象無効ならrealの−1。
- 使用例　`ObjFileB_ReadByte(id)`
- 注意　残量不足はエラー。バイト順の影響は受けない。符号はコンパイラの char 設定に依存する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1449) / [実装 `DxScript::Func_ObjFileB_ReadByte`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3568)

<a id="dxFunction-ObjFileB_ReadDouble"></a>

## ObjFileB_ReadDouble

- 書式　`ObjFileB_ReadDouble(id)`
- 引数
  - `id`（real） バイナリファイルID
- 処理　現在位置から8バイトを読み、位置を8バイト進める。
- 戻り値　real 倍精度浮動小数点数。対象無効ならrealの−1。
- 使用例　`ObjFileB_ReadDouble(id)`
- 注意　残量不足はエラー。設定したバイト順に従う。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1454) / [実装 `DxScript::Func_ObjFileB_ReadDouble`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3637)

<a id="dxFunction-ObjFileB_ReadFloat"></a>

## ObjFileB_ReadFloat

- 書式　`ObjFileB_ReadFloat(id)`
- 引数
  - `id`（real） バイナリファイルID
- 処理　現在位置から4バイトを読み、位置を4バイト進める。
- 戻り値　real 単精度浮動小数点数。対象無効ならrealの−1。
- 使用例　`ObjFileB_ReadFloat(id)`
- 注意　残量不足はエラー。設定したバイト順に従う。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1453) / [実装 `DxScript::Func_ObjFileB_ReadFloat`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3619)

<a id="dxFunction-ObjFileB_ReadInteger"></a>

## ObjFileB_ReadInteger

- 書式　`ObjFileB_ReadInteger(id)`
- 引数
  - `id`（real） バイナリファイルID
- 処理　現在位置から4バイトを読み、位置を4バイト進める。
- 戻り値　real 符号付き32ビット整数。対象無効ならrealの−1。
- 使用例　`ObjFileB_ReadInteger(id)`
- 注意　残量不足はエラー。設定したバイト順に従う。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1451) / [実装 `DxScript::Func_ObjFileB_ReadInteger`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3592)

<a id="dxFunction-ObjFileB_ReadLong"></a>

## ObjFileB_ReadLong

- 書式　`ObjFileB_ReadLong(id)`
- 引数
  - `id`（real） バイナリファイルID
- 処理　現在位置から8バイトを読み、位置を8バイト進める。
- 戻り値　real 符号付き64ビット整数。対象無効ならrealの−1。
- 使用例　`ObjFileB_ReadLong(id)`
- 注意　残量不足はエラー。設定したバイト順に従う。大きな値はrealへの変換で精度を失う場合がある。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1452) / [実装 `DxScript::Func_ObjFileB_ReadLong`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3606)

<a id="dxFunction-ObjFileB_ReadShort"></a>

## ObjFileB_ReadShort

- 書式　`ObjFileB_ReadShort(id)`
- 引数
  - `id`（real） バイナリファイルID
- 処理　現在位置から2バイトを読み、位置を2バイト進める。
- 戻り値　real 符号付き16ビット整数。対象無効ならrealの0。
- 使用例　`ObjFileB_ReadShort(id)`
- 注意　残量不足はエラー。設定したバイト順に従う。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1450) / [実装 `DxScript::Func_ObjFileB_ReadShort`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3578)

<a id="dxFunction-ObjFileB_ReadString"></a>

## ObjFileB_ReadString

- 書式　`ObjFileB_ReadString(id, size)`
- 引数
  - `id`（real） バイナリファイルID
  - `size`（real） 読み取るバイト数（非負整数）
- 処理　指定バイト数だけ位置を進め、選択した文字コードで文字列を得る。
- 戻り値　string 復元結果。無効な対象、0バイト、未対応の文字コードなら空文字列。
- 使用例　`ObjFileB_ReadString(id, 16)`
- 注意　不正な長さや残量不足はエラー。UTF-16で奇数バイトなら最後の1バイトも消費するが文字にはしない。システムのコードページを経由するため変換で文字を失う場合がある。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1455) / [実装 `DxScript::Func_ObjFileB_ReadString`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3655)

<a id="dxFunction-ObjFileB_Seek"></a>

## ObjFileB_Seek

- 書式　`ObjFileB_Seek(id, offset)`
- 引数
  - `id`（real） バイナリファイルID
  - `offset`（real） 先頭からのバイト数（0～サイズ）
- 処理　バッファの読み取り位置を絶対位置で指定する。
- 戻り値　返却なし
- 使用例　`ObjFileB_Seek(id, 0)`
- 注意　対象が無効なら何もしない。範囲外はエラー。末尾位置への移動は可能。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1447) / [実装 `DxScript::Func_ObjFileB_Seek`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3542)

<a id="dxFunction-ObjFileB_SetByteOrder"></a>

## ObjFileB_SetByteOrder

- 書式　`ObjFileB_SetByteOrder(id, order)`
- 引数
  - `id`（real） バイナリファイルID
  - `order`（real） ENDIAN_LITTLE または ENDIAN_BIG
- 処理　複数バイトの数値の読み取り順を設定する。
- 戻り値　返却なし
- 使用例　`ObjFileB_SetByteOrder(id, ENDIAN_BIG)`
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。初期値はリトルエンディアン。文字列には文字コード設定を使う。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1444) / [実装 `DxScript::Func_ObjFileB_SetByteOrder`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3513)

<a id="dxFunction-ObjFileB_SetCharacterCode"></a>

## ObjFileB_SetCharacterCode

- 書式　`ObjFileB_SetCharacterCode(id, code)`
- 引数
  - `id`（real） バイナリファイルID
  - `code`（real） CODE_ACP、CODE_UTF8、CODE_UTF16LE、CODE_UTF16BE
- 処理　バイナリから文字列を復元する文字コードを設定する。
- 戻り値　返却なし
- 使用例　`ObjFileB_SetCharacterCode(id, CODE_UTF8)`
- 注意　対象が無効なら何もしない。初期値は CODE_ACP。負数は無視する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1445) / [実装 `DxScript::Func_ObjFileB_SetCharacterCode`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3523)

<a id="dxFunction-ObjFileT_AddLine"></a>

## ObjFileT_AddLine

- 書式　`ObjFileT_AddLine(id, text)`
- 引数
  - `id`（real） テキストファイルID
  - `text`（string） 追加する行
- 処理　マルチバイト文字列に変換し行リストの末尾に追加する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。ファイルへの反映には ObjFile_Store を使う。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1440) / [実装 `DxScript::Func_ObjFileT_AddLine`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3494)

<a id="dxFunction-ObjFileT_ClearLine"></a>

## ObjFileT_ClearLine

- 書式　`ObjFileT_ClearLine(id)`
- 引数
  - `id`（real） テキストファイルID
- 処理　メモリ上の行リストを空にする。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。ファイルの内容は直接変更しない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1441) / [実装 `DxScript::Func_ObjFileT_ClearLine`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3503)

<a id="dxFunction-ObjFileT_GetLineCount"></a>

## ObjFileT_GetLineCount

- 書式　`ObjFileT_GetLineCount(id)`
- 引数
  - `id`（real） テキストファイルID
- 処理　保持している行数を取得する。
- 戻り値　real 行数。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1437) / [実装 `DxScript::Func_ObjFileT_GetLineCount`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3464)

<a id="dxFunction-ObjFileT_GetLineText"></a>

## ObjFileT_GetLineText

- 書式　`ObjFileT_GetLineText(id, line)`
- 引数
  - `id`（real） テキストファイルID
  - `line`（real） 1始まりの行番号
- 処理　指定した行を取得する。
- 戻り値　string 行の内容。無効な対象や範囲外は空文字列。
- 使用例　`ObjFileT_GetLineText(id, 1)`
- 注意　先頭行は1。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1438) / [実装 `DxScript::Func_ObjFileT_GetLineText`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3472)

<a id="dxFunction-ObjFileT_SplitLineText"></a>

## ObjFileT_SplitLineText

- 書式　`ObjFileT_SplitLineText(id, line, delimiters)`
- 引数
  - `id`（real） テキストファイルID
  - `line`（real） 1始まりの行番号
  - `delimiters`（string） 区切り文字の集合
- 処理　指定行を区切り文字ごとに分割し、空の部分を除く。
- 戻り値　string配列 分割結果。範囲外の行は空配列。
- 使用例　`ObjFileT_SplitLineText(id, 1, ",")`
- 注意　対象無効の場合は空文字列。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1439) / [実装 `DxScript::Func_ObjFileT_SplitLineText`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3482)

<a id="dxFunction-ObjFile_Create"></a>

## ObjFile_Create

- 書式　`ObjFile_Create(kind)`
- 引数
  - `kind`（real） OBJ_FILE_TEXT または OBJ_FILE_BINARY
- 処理　指定方式のファイル操作用オブジェクトを初期化して登録する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 使用例　`ObjFile_Create(OBJ_FILE_TEXT)`
- 注意　未対応の種別なら−1。まだファイルは開いていない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1430) / [実装 `DxScript::Func_ObjFile_Create`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3398)

<a id="dxFunction-ObjFile_GetSize"></a>

## ObjFile_GetSize

- 書式　`ObjFile_GetSize(id)`
- 引数
  - `id`（real） ファイルオブジェクトID
- 処理　開いているファイルのサイズを調べる。
- 戻り値　real バイト数。無効または未オープンなら0。
- 注意　テキストの行数には ObjFileT_GetLineCount を使う。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1434) / [実装 `DxScript::Func_ObjFile_GetSize`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3453)

<a id="dxFunction-ObjFile_Open"></a>

## ObjFile_Open

- 書式　`ObjFile_Open(id, path)`
- 引数
  - `id`（real） ファイルオブジェクトID
  - `path`（string） 読み込むファイルのパス
- 処理　パスを正規化し読み取り用に開く。テキストは行に分割し、バイナリはバッファに読み込む。
- 戻り値　boolean 成功ならtrue。対象無効や失敗ならfalse。
- 使用例　`ObjFile_Open(id, "data.txt")`
- 注意　読み込む形式は作成時の種別で決まる。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1431) / [実装 `DxScript::Func_ObjFile_Open`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3423)

<a id="dxFunction-ObjFile_OpenNW"></a>

## ObjFile_OpenNW

- 書式　`ObjFile_OpenNW(id, path)`
- 引数
  - `id`（real） ファイルオブジェクトID
  - `path`（string） 新規書き込み先のパス
- 処理　テキスト書き込み用ファイルを作成し、必要なディレクトリも作る。
- 戻り値　boolean 成功ならtrue。対象無効、バイナリ、作成失敗ならfalse。
- 注意　同名の既存ファイルは開いた時点で内容が消える。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1432) / [実装 `DxScript::Func_ObjFile_OpenNW`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3434)

<a id="dxFunction-ObjFile_Store"></a>

## ObjFile_Store

- 書式　`ObjFile_Store(id)`
- 引数
  - `id`（real） ファイルオブジェクトID
- 処理　テキストの各行をCRLFでつないで現在の書き込み位置から出力する。
- 戻り値　real 成功なら1、失敗やバイナリなら0。無効な対象ではbooleanのfalse。
- 注意　末尾に改行は自動追加しない。再度呼んでも先頭に巻き戻さない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1433) / [実装 `DxScript::Func_ObjFile_Store`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3445)

<a id="dxFunction-ObjMesh_Create"></a>

## ObjMesh_Create

- 書式　`ObjMesh_Create()`
- 引数なし
- 処理　メッシュオブジェクトを作成して管理側に登録する。
- 戻り値　real オブジェクトID。登録失敗時は−1。
- 使用例　`ObjMesh_Create()`
- 注意　不要になったら Obj_Delete で削除する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1379) / [実装 `DxScript::Func_ObjMesh_Create`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2918)

<a id="dxFunction-ObjMesh_GetPath"></a>

## ObjMesh_GetPath

- 書式　`ObjMesh_GetPath(id)`
- 引数
  - `id`（real） メッシュID
- 処理　読み込んだメッシュのパスを参照する。
- 戻り値　string ファイルパス。無効または未読込なら空文字列。
- 注意　ObjMesh_Load 成功後に使う。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1385) / [実装 `DxScript::Func_ObjMesh_GetPath`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2994)

<a id="dxFunction-ObjMesh_Load"></a>

## ObjMesh_Load

- 書式　`ObjMesh_Load(id, path)`
- 引数
  - `id`（real） メッシュID
  - `path`（string） 読み込むファイルのパス
- 処理　パスを正規化し .mqo または .elem のメッシュを読み込む。
- 戻り値　boolean 成功ならtrue、未対応の拡張子や失敗ならfalse。対象無効なら値なし。
- 注意　成功した場合だけメッシュを差し替える。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1380) / [実装 `DxScript::Func_ObjMesh_Load`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2927)

<a id="dxFunction-ObjMesh_SetAlpha"></a>

## ObjMesh_SetAlpha

- 書式　`ObjMesh_SetAlpha(id, alpha)`
- 引数
  - `id`（real） メッシュID
  - `alpha`（real） 不透明度（0が透明、255が不透明）
- 処理　不透明度を整数化して設定する。
- 戻り値　返却なし
- 使用例　`ObjMesh_SetAlpha(id, 128)`
- 注意　対象が無効なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1382) / [実装 `DxScript::Func_ObjMesh_SetAlpha`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2962)

<a id="dxFunction-ObjMesh_SetAnimation"></a>

## ObjMesh_SetAnimation

- 書式　`ObjMesh_SetAnimation(id, animation, time)`
- 引数
  - `id`（real） メッシュID
  - `animation`（string） アニメーション名
  - `time`（real） アニメーションデータ上の時刻（整数）
- 処理　描画するアニメーションと再生位置を指定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。この呼び出しで時間を自動加算しない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1383) / [実装 `DxScript::Func_ObjMesh_SetAnimation`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2969)

<a id="dxFunction-ObjMesh_SetColor"></a>

## ObjMesh_SetColor

- 書式　`ObjMesh_SetColor(id, red, green, blue)`
- 引数
  - `id`（real） メッシュID
  - `red`（real） 赤（0～255）
  - `green`（real） 緑（0～255）
  - `blue`（real） 青（0～255）
- 処理　各成分を整数化してRGB色を設定する。
- 戻り値　返却なし
- 使用例　`ObjMesh_SetColor(id, 255, 128, 0)`
- 注意　対象が無効なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1381) / [実装 `DxScript::Func_ObjMesh_SetColor`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2955)

<a id="dxFunction-ObjMesh_SetCoordinate2D"></a>

## ObjMesh_SetCoordinate2D

- 書式　`ObjMesh_SetCoordinate2D(id, enabled)`
- 引数
  - `id`（real） メッシュID
  - `enabled`（boolean） 有効ならtrue
- 処理　メッシュの2D座標指定を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1384) / [実装 `DxScript::Func_ObjMesh_SetCoordinate2D`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2985)

<a id="dxFunction-ObjPrim_Create"></a>

## ObjPrim_Create

- 書式　`ObjPrim_Create(kind)`
- 引数
  - `kind`（real） プリミティブ種別の整数定数
- 処理　メインスレッドでプリミティブを初期化して登録する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 使用例　`ObjPrim_Create(OBJ_SPRITE_2D)`
- 注意　OBJ_PRIMITIVE_2D、OBJ_SPRITE_2D、OBJ_SPRITE_LIST_2D、OBJ_PRIMITIVE_3D、OBJ_SPRITE_3D、OBJ_TRAJECTORY_3D 以外は−1。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1342) / [実装 `DxScript::Func_ObjPrimitive_Create`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2590)

<a id="dxFunction-ObjPrim_GetVertexCount"></a>

## ObjPrim_GetVertexCount

- 書式　`ObjPrim_GetVertexCount(id)`
- 引数
  - `id`（real） プリミティブID
- 処理　頂点数を取得する。
- 戻り値　real 頂点の個数。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1346) / [実装 `DxScript::Func_ObjPrimitive_GetVertexCount`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2675)

<a id="dxFunction-ObjPrim_GetVertexPosition"></a>

## ObjPrim_GetVertexPosition

- 書式　`ObjPrim_GetVertexPosition(id, index)`
- 引数
  - `id`（real） プリミティブID
  - `index`（real） 0始まりの頂点番号
- 処理　指定頂点の座標を取得する。
- 戻り値　real配列 [X, Y, Z]。2DではZは0。
- 使用例　`ObjPrim_GetVertexPosition(id, 0)`
- 注意　無効な対象または頂点番号では [0, 0, 0]。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1352) / [実装 `DxScript::Func_ObjPrimitive_GetVertexPosition`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2731)

<a id="dxFunction-ObjPrim_SetPrimitiveType"></a>

## ObjPrim_SetPrimitiveType

- 書式　`ObjPrim_SetPrimitiveType(id, kind)`
- 引数
  - `id`（real） プリミティブID
  - `kind`（real） 頂点の結合方式（整数）
- 処理　点・線・三角形などの描画方式を設定する。
- 戻り値　返却なし
- 使用例　`ObjPrim_SetPrimitiveType(id, PRIMITIVE_TRIANGLELIST)`
- 注意　対象が無効なら何もしない。PRIMITIVE_POINT_LIST～PRIMITIVE_TRIANGLEFAN の範囲外は無視する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1343) / [実装 `DxScript::Func_ObjPrimitive_SetPrimitiveType`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2631)

<a id="dxFunction-ObjPrim_SetTexture"></a>

## ObjPrim_SetTexture

- 書式　`ObjPrim_SetTexture(id, path)`
- 引数
  - `id`（real） プリミティブID
  - `path`（string） 読み込むファイルのパス
- 処理　正規化したパスのテクスチャを探し、なければファイルから読み込んで割り当てる。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。読込失敗時は割り当てない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1345) / [実装 `DxScript::Func_ObjPrimitive_SetTexture`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2657)

<a id="dxFunction-ObjPrim_SetVertexAlpha"></a>

## ObjPrim_SetVertexAlpha

- 書式　`ObjPrim_SetVertexAlpha(id, index, alpha)`
- 引数
  - `id`（real） プリミティブID
  - `index`（real） 0始まりの頂点番号
  - `alpha`（real） 不透明度（0が透明、255が不透明）
- 処理　指定した頂点の不透明度を変更する。
- 戻り値　返却なし
- 注意　対象や頂点番号が無効なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1351) / [実装 `DxScript::Func_ObjPrimitive_SetVertexAlpha`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2723)

<a id="dxFunction-ObjPrim_SetVertexColor"></a>

## ObjPrim_SetVertexColor

- 書式　`ObjPrim_SetVertexColor(id, index, red, green, blue)`
- 引数
  - `id`（real） プリミティブID
  - `index`（real） 0始まりの頂点番号
  - `red`（real） 赤（0～255）
  - `green`（real） 緑（0～255）
  - `blue`（real） 青（0～255）
- 処理　指定した頂点のRGB色を変更する。
- 戻り値　返却なし
- 使用例　`ObjPrim_SetVertexColor(id, 0, 255, 128, 0)`
- 注意　対象や頂点番号が無効なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1350) / [実装 `DxScript::Func_ObjPrimitive_SetVertexColor`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2715)

<a id="dxFunction-ObjPrim_SetVertexCount"></a>

## ObjPrim_SetVertexCount

- 書式　`ObjPrim_SetVertexCount(id, count)`
- 引数
  - `id`（real） プリミティブID
  - `count`（real） 頂点数（0～1048576）
- 処理　頂点数を変更する。
- 戻り値　返却なし
- 使用例　`ObjPrim_SetVertexCount(id, 3)`
- 注意　対象が無効なら何もしない。範囲外の整数は無視する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1344) / [実装 `DxScript::Func_ObjPrimitive_SetVertexCount`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2646)

<a id="dxFunction-ObjPrim_SetVertexPosition"></a>

## ObjPrim_SetVertexPosition

- 書式　`ObjPrim_SetVertexPosition(id, index, x, y, z)`
- 引数
  - `id`（real） プリミティブID
  - `index`（real） 0始まりの頂点番号
  - `x`（real） X座標
  - `y`（real） Y座標
  - `z`（real） Z座標
- 処理　指定した頂点の座標を変更する。
- 戻り値　返却なし
- 使用例　`ObjPrim_SetVertexPosition(id, 0, 16, 32, 0)`
- 注意　対象や頂点番号が無効なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1347) / [実装 `DxScript::Func_ObjPrimitive_SetVertexPosition`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2684)

<a id="dxFunction-ObjPrim_SetVertexUV"></a>

## ObjPrim_SetVertexUV

- 書式　`ObjPrim_SetVertexUV(id, index, u, v)`
- 引数
  - `id`（real） プリミティブID
  - `index`（real） 0始まりの頂点番号
  - `u`（real） 横のテクスチャ座標（比率）
  - `v`（real） 縦のテクスチャ座標（比率）
- 処理　指定した頂点のUV座標を変更する。
- 戻り値　返却なし
- 使用例　`ObjPrim_SetVertexUV(id, 0, 0.5, 0.25)`
- 注意　対象や頂点番号が無効なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1348) / [実装 `DxScript::Func_ObjPrimitive_SetVertexUV`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2692)

<a id="dxFunction-ObjPrim_SetVertexUVT"></a>

## ObjPrim_SetVertexUVT

- 書式　`ObjPrim_SetVertexUVT(id, index, x, y)`
- 引数
  - `id`（real） プリミティブID
  - `index`（real） 0始まりの頂点番号
  - `x`（real） テクスチャ内のX座標（px）
  - `y`（real） テクスチャ内のY座標（px）
- 処理　画像の幅と高さで割ってから指定した頂点のUV座標を変更する。
- 戻り値　返却なし
- 使用例　`ObjPrim_SetVertexUVT(id, 0, 32, 16)`
- 注意　対象や頂点番号が無効なら何もしない。画像サイズが必要。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1349) / [実装 `DxScript::Func_ObjPrimitive_SetVertexUVT`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2700)

<a id="dxFunction-ObjRender_GetAngleX"></a>

## ObjRender_GetAngleX

- 書式　`ObjRender_GetAngleX(id)`
- 引数
  - `id`（real） 描画オブジェクトID
- 処理　X軸の回転角（度）を読み出す。
- 戻り値　real X軸の回転角（度）。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1314) / [実装 `DxScript::Func_ObjRender_GetAngleX`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2271)

<a id="dxFunction-ObjRender_GetAngleY"></a>

## ObjRender_GetAngleY

- 書式　`ObjRender_GetAngleY(id)`
- 引数
  - `id`（real） 描画オブジェクトID
- 処理　Y軸の回転角（度）を読み出す。
- 戻り値　real Y軸の回転角（度）。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1315) / [実装 `DxScript::Func_ObjRender_GetAngleY`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2279)

<a id="dxFunction-ObjRender_GetAngleZ"></a>

## ObjRender_GetAngleZ

- 書式　`ObjRender_GetAngleZ(id)`
- 引数
  - `id`（real） 描画オブジェクトID
- 処理　Z軸の回転角（度）を読み出す。
- 戻り値　real Z軸の回転角（度）。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1316) / [実装 `DxScript::Func_ObjRender_GetAngleZ`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2287)

<a id="dxFunction-ObjRender_GetBlendType"></a>

## ObjRender_GetBlendType

- 書式　`ObjRender_GetBlendType(id)`
- 引数
  - `id`（real） 描画オブジェクトID
- 処理　描画時の色合成方式を取得する。
- 戻り値　real ブレンド方式の番号。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1326) / [実装 `DxScript::Func_ObjRender_GetBlendType`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2376)

<a id="dxFunction-ObjRender_GetScaleX"></a>

## ObjRender_GetScaleX

- 書式　`ObjRender_GetScaleX(id)`
- 引数
  - `id`（real） 描画オブジェクトID
- 処理　X軸の拡大率（1が等倍）を読み出す。
- 戻り値　real X軸の拡大率（1が等倍）。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1317) / [実装 `DxScript::Func_ObjRender_GetScaleX`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2295)

<a id="dxFunction-ObjRender_GetScaleY"></a>

## ObjRender_GetScaleY

- 書式　`ObjRender_GetScaleY(id)`
- 引数
  - `id`（real） 描画オブジェクトID
- 処理　Y軸の拡大率（1が等倍）を読み出す。
- 戻り値　real Y軸の拡大率（1が等倍）。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1318) / [実装 `DxScript::Func_ObjRender_GetScaleY`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2303)

<a id="dxFunction-ObjRender_GetScaleZ"></a>

## ObjRender_GetScaleZ

- 書式　`ObjRender_GetScaleZ(id)`
- 引数
  - `id`（real） 描画オブジェクトID
- 処理　Z軸の拡大率（1が等倍）を読み出す。
- 戻り値　real Z軸の拡大率（1が等倍）。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1319) / [実装 `DxScript::Func_ObjRender_GetScaleZ`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2311)

<a id="dxFunction-ObjRender_GetX"></a>

## ObjRender_GetX

- 書式　`ObjRender_GetX(id)`
- 引数
  - `id`（real） 描画オブジェクトID
- 処理　X軸の座標（2Dはpx、3Dは空間座標）を読み出す。
- 戻り値　real X軸の座標（2Dはpx、3Dは空間座標）。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1311) / [実装 `DxScript::Func_ObjRender_GetX`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2247)

<a id="dxFunction-ObjRender_GetY"></a>

## ObjRender_GetY

- 書式　`ObjRender_GetY(id)`
- 引数
  - `id`（real） 描画オブジェクトID
- 処理　Y軸の座標（2Dはpx、3Dは空間座標）を読み出す。
- 戻り値　real Y軸の座標（2Dはpx、3Dは空間座標）。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1312) / [実装 `DxScript::Func_ObjRender_GetY`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2255)

<a id="dxFunction-ObjRender_GetZ"></a>

## ObjRender_GetZ

- 書式　`ObjRender_GetZ(id)`
- 引数
  - `id`（real） 描画オブジェクトID
- 処理　Z軸の座標（2Dはpx、3Dは空間座標）を読み出す。
- 戻り値　real Z軸の座標（2Dはpx、3Dは空間座標）。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1313) / [実装 `DxScript::Func_ObjRender_GetZ`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2263)

<a id="dxFunction-ObjRender_SetAlpha"></a>

## ObjRender_SetAlpha

- 書式　`ObjRender_SetAlpha(id, alpha)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `alpha`（real） 不透明度（0が透明、255が不透明）
- 処理　不透明度を整数化して設定する。
- 戻り値　返却なし
- 使用例　`ObjRender_SetAlpha(id, 128)`
- 注意　対象が無効なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1309) / [実装 `DxScript::Func_ObjRender_SetAlpha`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2232)

<a id="dxFunction-ObjRender_SetAngleX"></a>

## ObjRender_SetAngleX

- 書式　`ObjRender_SetAngleX(id, x)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `x`（real） X軸の回転角（度）
- 処理　X軸の回転角（度）を変更する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1299) / [実装 `DxScript::Func_ObjRender_SetAngleX`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2146)

<a id="dxFunction-ObjRender_SetAngleXYZ"></a>

## ObjRender_SetAngleXYZ

- 書式　`ObjRender_SetAngleXYZ(id, x, y, z)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `x`（real） X軸の回転角（度）
  - `y`（real） Y軸の回転角（度）
  - `z`（real） Z軸の回転角（度）
- 処理　X・Y・Z軸の回転角をまとめて変更する。
- 戻り値　返却なし
- 使用例　`ObjRender_SetAngleXYZ(id, 0, 0, 45)`
- 注意　対象が無効なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1302) / [実装 `DxScript::Func_ObjRender_SetAngleXYZ`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2167)

<a id="dxFunction-ObjRender_SetAngleY"></a>

## ObjRender_SetAngleY

- 書式　`ObjRender_SetAngleY(id, y)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `y`（real） Y軸の回転角（度）
- 処理　Y軸の回転角（度）を変更する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1300) / [実装 `DxScript::Func_ObjRender_SetAngleY`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2153)

<a id="dxFunction-ObjRender_SetAngleZ"></a>

## ObjRender_SetAngleZ

- 書式　`ObjRender_SetAngleZ(id, z)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `z`（real） Z軸の回転角（度）
- 処理　Z軸の回転角（度）を変更する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1301) / [実装 `DxScript::Func_ObjRender_SetAngleZ`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2160)

<a id="dxFunction-ObjRender_SetBlendType"></a>

## ObjRender_SetBlendType

- 書式　`ObjRender_SetBlendType(id, blend)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `blend`（real） ブレンド方式の整数定数
- 処理　描画時の色合成方式を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1310) / [実装 `DxScript::Func_ObjRender_SetBlendType`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2239)

<a id="dxFunction-ObjRender_SetColor"></a>

## ObjRender_SetColor

- 書式　`ObjRender_SetColor(id, red, green, blue)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `red`（real） 赤（0～255）
  - `green`（real） 緑（0～255）
  - `blue`（real） 青（0～255）
- 処理　各成分を整数化してRGB色を設定する。
- 戻り値　返却なし
- 使用例　`ObjRender_SetColor(id, 255, 128, 0)`
- 注意　対象が無効なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1307) / [実装 `DxScript::Func_ObjRender_SetColor`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2206)

<a id="dxFunction-ObjRender_SetColorHSV"></a>

## ObjRender_SetColorHSV

- 書式　`ObjRender_SetColorHSV(id, hue, saturation, value)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `hue`（real） 色相（度、0～359）
  - `saturation`（real） 彩度（0～255）
  - `value`（real） 明度（0～255）
- 処理　各成分を整数化しHSVからRGBに変換して色を変更する。
- 戻り値　返却なし
- 使用例　`ObjRender_SetColorHSV(id, 120, 255, 255)`
- 注意　対象が無効なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1308) / [実装 `DxScript::Func_ObjRender_SetColorHSV`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2213)

<a id="dxFunction-ObjRender_SetCullingMode"></a>

## ObjRender_SetCullingMode

- 書式　`ObjRender_SetCullingMode(id, mode)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `mode`（boolean） falseなら0、trueなら1
- 処理　真偽値を整数に変換して面のカリング設定に格納する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。複数の整数モードを直接指定する処理はない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1323) / [実装 `DxScript::Func_ObjRender_SetCullingMode`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2341)

<a id="dxFunction-ObjRender_SetFogEnable"></a>

## ObjRender_SetFogEnable

- 書式　`ObjRender_SetFogEnable(id, enabled)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `enabled`（boolean） 有効ならtrue
- 処理　フォグを切り替える。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1322) / [実装 `DxScript::Func_ObjRender_SetFogEnable`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2334)

<a id="dxFunction-ObjRender_SetPermitCamera"></a>

## ObjRender_SetPermitCamera

- 書式　`ObjRender_SetPermitCamera(id, enabled)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `enabled`（boolean） 有効ならtrue
- 処理　カメラ変換の適用を切り替える。
- 戻り値　返却なし
- 注意　2Dプリミティブとテキストだけに適用する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1325) / [実装 `DxScript::Func_ObjRender_SetPermitCamera`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2362)

<a id="dxFunction-ObjRender_SetPosition"></a>

## ObjRender_SetPosition

- 書式　`ObjRender_SetPosition(id, x, y, z)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `x`（real） X軸の座標（2Dはpx、3Dは空間座標）
  - `y`（real） Y軸の座標（2Dはpx、3Dは空間座標）
  - `z`（real） Z軸の座標（2Dはpx、3Dは空間座標）
- 処理　X・Y・Z軸の座標をまとめて変更する。
- 戻り値　返却なし
- 使用例　`ObjRender_SetPosition(id, 192, 224, 0)`
- 注意　対象が無効なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1298) / [実装 `DxScript::Func_ObjRender_SetPosition`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2137)

<a id="dxFunction-ObjRender_SetRalativeObject"></a>

## ObjRender_SetRalativeObject

- 書式　`ObjRender_SetRalativeObject(id, parent, bone)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `parent`（real） 基準オブジェクトID
  - `bone`（string） ボーン名
- 処理　相対描画の基準IDとボーン名を記録する。
- 戻り値　返却なし
- 注意　登録名の綴りは Ralative。基準オブジェクトの存在確認より先に設定する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1324) / [実装 `DxScript::Func_ObjRender_SetRalativeObject`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2348)

<a id="dxFunction-ObjRender_SetScaleX"></a>

## ObjRender_SetScaleX

- 書式　`ObjRender_SetScaleX(id, x)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `x`（real） X軸の拡大率（1が等倍）
- 処理　X軸の拡大率（1が等倍）を変更する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1303) / [実装 `DxScript::Func_ObjRender_SetScaleX`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2176)

<a id="dxFunction-ObjRender_SetScaleXYZ"></a>

## ObjRender_SetScaleXYZ

- 書式　`ObjRender_SetScaleXYZ(id, x, y, z)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `x`（real） X軸の拡大率（1が等倍）
  - `y`（real） Y軸の拡大率（1が等倍）
  - `z`（real） Z軸の拡大率（1が等倍）
- 処理　X・Y・Z軸の拡大率をまとめて変更する。
- 戻り値　返却なし
- 使用例　`ObjRender_SetScaleXYZ(id, 2, 2, 1)`
- 注意　対象が無効なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1306) / [実装 `DxScript::Func_ObjRender_SetScaleXYZ`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2197)

<a id="dxFunction-ObjRender_SetScaleY"></a>

## ObjRender_SetScaleY

- 書式　`ObjRender_SetScaleY(id, y)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `y`（real） Y軸の拡大率（1が等倍）
- 処理　Y軸の拡大率（1が等倍）を変更する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1304) / [実装 `DxScript::Func_ObjRender_SetScaleY`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2183)

<a id="dxFunction-ObjRender_SetScaleZ"></a>

## ObjRender_SetScaleZ

- 書式　`ObjRender_SetScaleZ(id, z)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `z`（real） Z軸の拡大率（1が等倍）
- 処理　Z軸の拡大率（1が等倍）を変更する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1305) / [実装 `DxScript::Func_ObjRender_SetScaleZ`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2190)

<a id="dxFunction-ObjRender_SetX"></a>

## ObjRender_SetX

- 書式　`ObjRender_SetX(id, x)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `x`（real） X軸の座標（2Dはpx、3Dは空間座標）
- 処理　X軸の座標（2Dはpx、3Dは空間座標）を変更する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1295) / [実装 `DxScript::Func_ObjRender_SetX`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2116)

<a id="dxFunction-ObjRender_SetY"></a>

## ObjRender_SetY

- 書式　`ObjRender_SetY(id, y)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `y`（real） Y軸の座標（2Dはpx、3Dは空間座標）
- 処理　Y軸の座標（2Dはpx、3Dは空間座標）を変更する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1296) / [実装 `DxScript::Func_ObjRender_SetY`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2123)

<a id="dxFunction-ObjRender_SetZ"></a>

## ObjRender_SetZ

- 書式　`ObjRender_SetZ(id, z)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `z`（real） Z軸の座標（2Dはpx、3Dは空間座標）
- 処理　Z軸の座標（2Dはpx、3Dは空間座標）を変更する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1297) / [実装 `DxScript::Func_ObjRender_SetZ`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2130)

<a id="dxFunction-ObjRender_SetZTest"></a>

## ObjRender_SetZTest

- 書式　`ObjRender_SetZTest(id, enabled)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `enabled`（boolean） 有効ならtrue
- 処理　深度テストを切り替える。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1321) / [実装 `DxScript::Func_ObjRender_SetZTest`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2327)

<a id="dxFunction-ObjRender_SetZWrite"></a>

## ObjRender_SetZWrite

- 書式　`ObjRender_SetZWrite(id, enabled)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `enabled`（boolean） 有効ならtrue
- 処理　深度バッファへの書き込みを切り替える。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1320) / [実装 `DxScript::Func_ObjRender_SetZWrite`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2320)

<a id="dxFunction-ObjShader_Create"></a>

## ObjShader_Create

- 書式　`ObjShader_Create()`
- 引数なし
- 処理　メインスレッドでシェーダー用オブジェクトを初期化して登録する。
- 戻り値　real オブジェクトID。失敗時は−1。
- 使用例　`ObjShader_Create()`
- 注意　ファイルの読込には ObjShader_SetShaderF を使う。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1329) / [実装 `DxScript::Func_ObjShader_Create`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2386)

<a id="dxFunction-ObjShader_ResetShader"></a>

## ObjShader_ResetShader

- 書式　`ObjShader_ResetShader(id)`
- 引数
  - `id`（real） 描画オブジェクトID
- 処理　対象からシェーダーの割り当てを外す。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1332) / [実装 `DxScript::Func_ObjShader_ResetShader`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2451)

<a id="dxFunction-ObjShader_SetFloat"></a>

## ObjShader_SetFloat

- 書式　`ObjShader_SetFloat(id, name, number)`
- 引数
  - `id`（real） シェーダーを持つ描画オブジェクトID
  - `name`（string） パラメーター名
  - `number`（real） 実数値
- 処理　指定したシェーダーパラメーターに単精度の数値を設定する。
- 戻り値　返却なし
- 注意　対象が無効またはシェーダー未設定なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1337) / [実装 `DxScript::Func_ObjShader_SetFloat`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2537)

<a id="dxFunction-ObjShader_SetFloatArray"></a>

## ObjShader_SetFloatArray

- 書式　`ObjShader_SetFloatArray(id, name, numbers)`
- 引数
  - `id`（real） シェーダーを持つ描画オブジェクトID
  - `name`（string） パラメーター名
  - `numbers`（real配列） 実数の並び
- 処理　指定したシェーダーパラメーターに単精度の数値配列を設定する。
- 戻り値　返却なし
- 使用例　`ObjShader_SetFloatArray(id, "weights", [0.25, 0.5, 0.25])`
- 注意　対象が無効またはシェーダー未設定なら何もしない。要素数上限は536870911。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1338) / [実装 `DxScript::Func_ObjShader_SetFloatArray`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2547)

<a id="dxFunction-ObjShader_SetMatrix"></a>

## ObjShader_SetMatrix

- 書式　`ObjShader_SetMatrix(id, name, matrix)`
- 引数
  - `id`（real） シェーダーを持つ描画オブジェクトID
  - `name`（string） パラメーター名
  - `matrix`（real配列） 行順で並べた16要素
- 処理　指定したシェーダーパラメーターに4×4行列を設定する。
- 戻り値　返却なし
- 使用例　`ObjShader_SetMatrix(id, "world", [1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1])`
- 注意　対象が無効またはシェーダー未設定なら何もしない。16要素以外は無視する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1334) / [実装 `DxScript::Func_ObjShader_SetMatrix`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2489)

<a id="dxFunction-ObjShader_SetMatrixArray"></a>

## ObjShader_SetMatrixArray

- 書式　`ObjShader_SetMatrixArray(id, name, matrices)`
- 引数
  - `id`（real） シェーダーを持つ描画オブジェクトID
  - `name`（string） パラメーター名
  - `matrices`（real二次元配列） 各行に行列1個分の16要素を行順で格納
- 処理　指定したシェーダーパラメーターに4×4行列の配列を設定する。
- 戻り値　返却なし
- 注意　対象が無効またはシェーダー未設定なら何もしない。行列数は33554431以下。1個でも16要素でなければ更新しない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1335) / [実装 `DxScript::Func_ObjShader_SetMatrixArray`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2501)

<a id="dxFunction-ObjShader_SetShaderF"></a>

## ObjShader_SetShaderF

- 書式　`ObjShader_SetShaderF(id, path)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `path`（string） 読み込むファイルのパス
- 処理　パスを正規化しファイルからシェーダーを作成して対象に設定する。
- 戻り値　boolean 成功ならtrue。対象無効ならfalse。
- 使用例　`ObjShader_SetShaderF(id, "effect.fx")`
- 注意　作成失敗は設定処理後にエラーを通知する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1330) / [実装 `DxScript::Func_ObjShader_SetShaderF`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2401)

<a id="dxFunction-ObjShader_SetShaderO"></a>

## ObjShader_SetShaderO

- 書式　`ObjShader_SetShaderO(dest, src)`
- 引数
  - `dest`（real） 設定先の描画オブジェクトID
  - `src`（real） 参照元の描画オブジェクトID
- 処理　参照元と同じシェーダーを設定先に割り当てる。
- 戻り値　boolean 成功ならtrue。
- 注意　どちらかのIDが無効または参照元にシェーダーがない場合はfalse。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1331) / [実装 `DxScript::Func_ObjShader_SetShaderO`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2437)

<a id="dxFunction-ObjShader_SetTechnique"></a>

## ObjShader_SetTechnique

- 書式　`ObjShader_SetTechnique(id, technique)`
- 引数
  - `id`（real） シェーダーを持つ描画オブジェクトID
  - `technique`（string） テクニック名
- 処理　シェーダーで使用するテクニックを指定する。
- 戻り値　返却なし
- 注意　対象が無効またはシェーダー未設定なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1333) / [実装 `DxScript::Func_ObjShader_SetTechnique`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2479)

<a id="dxFunction-ObjShader_SetTexture"></a>

## ObjShader_SetTexture

- 書式　`ObjShader_SetTexture(id, name, path)`
- 引数
  - `id`（real） シェーダーを持つ描画オブジェクトID
  - `name`（string） パラメーター名
  - `path`（string） 読み込むファイルのパス
- 処理　指定したシェーダーパラメーターにテクスチャを設定する。
- 戻り値　返却なし
- 使用例　`ObjShader_SetTexture(id, "image", "image.png")`
- 注意　対象が無効またはシェーダー未設定なら何もしない。キャッシュになければファイルから読み込む。失敗時は更新しない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1339) / [実装 `DxScript::Func_ObjShader_SetTexture`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2569)

<a id="dxFunction-ObjShader_SetVector"></a>

## ObjShader_SetVector

- 書式　`ObjShader_SetVector(id, name, x, y, z, w)`
- 引数
  - `id`（real） シェーダーを持つ描画オブジェクトID
  - `name`（string） パラメーター名
  - `x`（real） 第1成分
  - `y`（real） 第2成分
  - `z`（real） 第3成分
  - `w`（real） 第4成分
- 処理　指定したシェーダーパラメーターに4成分のベクトルを設定する。
- 戻り値　返却なし
- 使用例　`ObjShader_SetVector(id, "tint", 1, 0.5, 0, 1)`
- 注意　対象が無効またはシェーダー未設定なら何もしない。成分は単精度に変換する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1336) / [実装 `DxScript::Func_ObjShader_SetVector`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2523)

<a id="dxFunction-ObjSound_Create"></a>

## ObjSound_Create

- 書式　`ObjSound_Create()`
- 引数なし
- 処理　サウンドオブジェクトを作成して管理側に登録する。
- 戻り値　real オブジェクトID。登録失敗時は−1。
- 使用例　`ObjSound_Create()`
- 注意　不要になったら Obj_Delete で削除する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1414) / [実装 `DxScript::Func_ObjSound_Create`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3234)

<a id="dxFunction-ObjSound_GetVolumeRate"></a>

## ObjSound_GetVolumeRate

- 書式　`ObjSound_GetVolumeRate(id)`
- 引数
  - `id`（real） サウンドオブジェクトID
- 処理　音声プレイヤーの設定音量を取得する。
- 戻り値　real 音量（0～100）。未読込なら0。
- 注意　対象が無効なら値なし。音声区分の音量を掛ける前の値。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1427) / [実装 `DxScript::Func_ObjSound_GetVolumeRate`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3384)

<a id="dxFunction-ObjSound_IsPlaying"></a>

## ObjSound_IsPlaying

- 書式　`ObjSound_IsPlaying(id)`
- 引数
  - `id`（real） サウンドオブジェクトID
- 処理　音声プレイヤーの再生状態を確認する。
- 戻り値　boolean 再生中ならtrue、未読込ならfalse。
- 注意　対象が無効なら値なし。予約直後はまだ再生前の場合がある。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1426) / [実装 `DxScript::Func_ObjSound_IsPlaying`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3372)

<a id="dxFunction-ObjSound_Load"></a>

## ObjSound_Load

- 書式　`ObjSound_Load(id, path)`
- 引数
  - `id`（real） サウンドオブジェクトID
  - `path`（string） 読み込むファイルのパス
- 処理　パスを正規化し音声をオブジェクトに読み込む。
- 戻り値　boolean 読込処理の成否。対象無効なら値なし。
- 使用例　`ObjSound_Load(id, "effect.wav")`
- 注意　再生と再生条件の設定は読み込んだ後に行う。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1415) / [実装 `DxScript::Func_ObjSound_Load`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3243)

<a id="dxFunction-ObjSound_Play"></a>

## ObjSound_Play

- 書式　`ObjSound_Play(id)`
- 引数
  - `id`（real） サウンドオブジェクトID
- 処理　現在の再生設定を使って音声の再生を予約する。
- 戻り値　返却なし
- 使用例　`ObjSound_Play(id)`
- 注意　対象が無効または音声未読込なら何もしない。同じパスの未処理の予約は後の指定で上書きされる。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1416) / [実装 `DxScript::Func_ObjSound_Play`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3254)

<a id="dxFunction-ObjSound_SetFade"></a>

## ObjSound_SetFade

- 書式　`ObjSound_SetFade(id, delta)`
- 引数
  - `id`（real） サウンドオブジェクトID
  - `delta`（real） 1秒あたりの音量変化量
- 処理　音量の変化速度を設定する。
- 戻り値　返却なし
- 使用例　`ObjSound_SetFade(id, -25)`
- 注意　対象が無効または音声未読込なら何もしない。非有限値は無視する。負で減少、正で増加、0で変化を止める。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1420) / [実装 `DxScript::Func_ObjSound_SetFade`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3301)

<a id="dxFunction-ObjSound_SetLoopEnable"></a>

## ObjSound_SetLoopEnable

- 書式　`ObjSound_SetLoopEnable(id, enabled)`
- 引数
  - `id`（real） サウンドオブジェクトID
  - `enabled`（boolean） 有効ならtrue
- 処理　ループ再生を有効または無効にする。
- 戻り値　返却なし
- 使用例　`ObjSound_SetLoopEnable(id, true)`
- 注意　対象が無効または音声未読込なら何もしない。次の再生予約に使う設定。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1421) / [実装 `DxScript::Func_ObjSound_SetLoopEnable`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3313)

<a id="dxFunction-ObjSound_SetLoopSampleCount"></a>

## ObjSound_SetLoopSampleCount

- 書式　`ObjSound_SetLoopSampleCount(id, start, end)`
- 引数
  - `id`（real） サウンドオブジェクトID
  - `start`（real） ループ開始サンプル位置
  - `end`（real） ループ終了サンプル位置
- 処理　サンプル位置をサンプリング周波数で割って秒に換算し、ループ区間を設定する。
- 戻り値　返却なし
- 使用例　`ObjSound_SetLoopSampleCount(id, 44100, 88200)`
- 注意　対象が無効または音声未読込なら何もしない。非有限値は無視する。ループの有効化は ObjSound_SetLoopEnable で行う。例は44.1kHzの音声の1秒から2秒まで。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1423) / [実装 `DxScript::Func_ObjSound_SetLoopSampleCount`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3336)

<a id="dxFunction-ObjSound_SetLoopTime"></a>

## ObjSound_SetLoopTime

- 書式　`ObjSound_SetLoopTime(id, start, end)`
- 引数
  - `id`（real） サウンドオブジェクトID
  - `start`（real） ループ開始位置（秒）
  - `end`（real） ループ終了位置（秒）
- 処理　秒単位でループ区間を設定する。
- 戻り値　返却なし
- 使用例　`ObjSound_SetLoopTime(id, 1, 2)`
- 注意　対象が無効または音声未読込なら何もしない。非有限値は無視する。ループの有効化は ObjSound_SetLoopEnable で行う。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1422) / [実装 `DxScript::Func_ObjSound_SetLoopTime`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3326)

<a id="dxFunction-ObjSound_SetPanRate"></a>

## ObjSound_SetPanRate

- 書式　`ObjSound_SetPanRate(id, pan)`
- 引数
  - `id`（real） サウンドオブジェクトID
  - `pan`（real） 定位（−100が左、0が中央、100が右）
- 処理　左右の定位を設定する。
- 戻り値　返却なし
- 注意　対象が無効または音声未読込なら何もしない。非有限値は無視する。範囲外は制限する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1419) / [実装 `DxScript::Func_ObjSound_SetPanRate`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3289)

<a id="dxFunction-ObjSound_SetRestartEnable"></a>

## ObjSound_SetRestartEnable

- 書式　`ObjSound_SetRestartEnable(id, enabled)`
- 引数
  - `id`（real） サウンドオブジェクトID
  - `enabled`（boolean） 有効ならtrue
- 処理　再生中に再度再生を要求した場合の再スタートを有効または無効にする。
- 戻り値　返却なし
- 注意　対象が無効または音声未読込なら何もしない。次の再生予約に使う設定。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1424) / [実装 `DxScript::Func_ObjSound_SetRestartEnable`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3346)

<a id="dxFunction-ObjSound_SetSoundDivision"></a>

## ObjSound_SetSoundDivision

- 書式　`ObjSound_SetSoundDivision(id, division)`
- 引数
  - `id`（real） サウンドオブジェクトID
  - `division`（real） SOUND_BGM、SOUND_SE、SOUND_VOICE などの区分番号
- 処理　音声を指定した音量管理区分に割り当てる。
- 戻り値　返却なし
- 使用例　`ObjSound_SetSoundDivision(id, SOUND_SE)`
- 注意　対象が無効または音声未読込なら何もしない。存在しない区分には変更しない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1425) / [実装 `DxScript::Func_ObjSound_SetSoundDivision`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3359)

<a id="dxFunction-ObjSound_SetVolumeRate"></a>

## ObjSound_SetVolumeRate

- 書式　`ObjSound_SetVolumeRate(id, volume)`
- 引数
  - `id`（real） サウンドオブジェクトID
  - `volume`（real） 音量（0～100）
- 処理　音量を設定する。
- 戻り値　返却なし
- 使用例　`ObjSound_SetVolumeRate(id, 50)`
- 注意　対象が無効または音声未読込なら何もしない。非有限値は無視する。範囲外は制限する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1418) / [実装 `DxScript::Func_ObjSound_SetVolumeRate`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3277)

<a id="dxFunction-ObjSound_Stop"></a>

## ObjSound_Stop

- 書式　`ObjSound_Stop(id)`
- 引数
  - `id`（real） サウンドオブジェクトID
- 処理　音声を停止し、未実行の再生予約も取り消す。
- 戻り値　返却なし
- 注意　対象が無効または音声未読込なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1417) / [実装 `DxScript::Func_ObjSound_Stop`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3265)

<a id="dxFunction-ObjSprite2D_SetDestCenter"></a>

## ObjSprite2D_SetDestCenter

- 書式　`ObjSprite2D_SetDestCenter(id)`
- 引数
  - `id`（real） 2DスプライトID
- 処理　切り出し範囲の大きさを使い描画先矩形の中心を原点に合わせる。
- 戻り値　返却なし
- 注意　テクスチャと切り出し範囲を先に指定する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1357) / [実装 `DxScript::Func_ObjSprite2D_SetDestCenter`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2773)

<a id="dxFunction-ObjSprite2D_SetDestRect"></a>

## ObjSprite2D_SetDestRect

- 書式　`ObjSprite2D_SetDestRect(id, left, top, right, bottom)`
- 引数
  - `id`（real） 2DスプライトID
  - `left`（real） 左端（px）
  - `top`（real） 上端（px）
  - `right`（real） 右端（px）
  - `bottom`（real） 下端（px）
- 処理　描画先の矩形を設定する。
- 戻り値　返却なし
- 使用例　`ObjSprite2D_SetDestRect(id, -16, -16, 16, 16)`
- 注意　対象が無効なら何もしない。右端と下端は座標で指定する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1356) / [実装 `DxScript::Func_ObjSprite2D_SetDestRect`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2763)

<a id="dxFunction-ObjSprite2D_SetSourceRect"></a>

## ObjSprite2D_SetSourceRect

- 書式　`ObjSprite2D_SetSourceRect(id, left, top, right, bottom)`
- 引数
  - `id`（real） 2DスプライトID
  - `left`（real） 左端（px）
  - `top`（real） 上端（px）
  - `right`（real） 右端（px）
  - `bottom`（real） 下端（px）
- 処理　テクスチャの切り出し範囲を設定する。
- 戻り値　返却なし
- 使用例　`ObjSprite2D_SetSourceRect(id, 0, 0, 32, 32)`
- 注意　対象が無効なら何もしない。右端と下端は座標で指定する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1355) / [実装 `DxScript::Func_ObjSprite2D_SetSourceRect`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2753)

<a id="dxFunction-ObjSprite3D_SetBillboard"></a>

## ObjSprite3D_SetBillboard

- 書式　`ObjSprite3D_SetBillboard(id, enabled)`
- 引数
  - `id`（real） 3DスプライトID
  - `enabled`（boolean） 有効ならtrue
- 処理　スプライトをカメラに向けるビルボード描画を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1371) / [実装 `DxScript::Func_ObjSprite3D_SetBillboard`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2871)

<a id="dxFunction-ObjSprite3D_SetDestRect"></a>

## ObjSprite3D_SetDestRect

- 書式　`ObjSprite3D_SetDestRect(id, left, top, right, bottom)`
- 引数
  - `id`（real） 3DスプライトID
  - `left`（real） 左端（ローカル座標）
  - `top`（real） 上端（ローカル座標）
  - `right`（real） 右端（ローカル座標）
  - `bottom`（real） 下端（ローカル座標）
- 処理　描画先の矩形を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。右端と下端は座標で指定する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1369) / [実装 `DxScript::Func_ObjSprite3D_SetDestRect`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2852)

<a id="dxFunction-ObjSprite3D_SetSourceDestRect"></a>

## ObjSprite3D_SetSourceDestRect

- 書式　`ObjSprite3D_SetSourceDestRect(id, left, top, right, bottom)`
- 引数
  - `id`（real） 3DスプライトID
  - `left`（real） 左端（px）
  - `top`（real） 上端（px）
  - `right`（real） 右端（px）
  - `bottom`（real） 下端（px）
- 処理　切り出し範囲を設定し、その幅・高さを整数化して原点中心の描画先矩形を作る。
- 戻り値　返却なし
- 使用例　`ObjSprite3D_SetSourceDestRect(id, 0, 0, 64, 64)`
- 注意　対象が無効なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1370) / [実装 `DxScript::Func_ObjSprite3D_SetSourceDestRect`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2862)

<a id="dxFunction-ObjSprite3D_SetSourceRect"></a>

## ObjSprite3D_SetSourceRect

- 書式　`ObjSprite3D_SetSourceRect(id, left, top, right, bottom)`
- 引数
  - `id`（real） 3DスプライトID
  - `left`（real） 左端（px）
  - `top`（real） 上端（px）
  - `right`（real） 右端（px）
  - `bottom`（real） 下端（px）
- 処理　テクスチャの切り出し範囲を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。右端と下端は座標で指定する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1368) / [実装 `DxScript::Func_ObjSprite3D_SetSourceRect`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2842)

<a id="dxFunction-ObjSpriteList2D_AddVertex"></a>

## ObjSpriteList2D_AddVertex

- 書式　`ObjSpriteList2D_AddVertex(id)`
- 引数
  - `id`（real） 2DスプライトリストID
- 処理　現在の位置、回転、拡大率を使ってスプライトの頂点を追加する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1363) / [実装 `DxScript::Func_ObjSpriteList2D_AddVertex`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2813)

<a id="dxFunction-ObjSpriteList2D_ClearVertexCount"></a>

## ObjSpriteList2D_ClearVertexCount

- 書式　`ObjSpriteList2D_ClearVertexCount(id)`
- 引数
  - `id`（real） 2DスプライトリストID
- 処理　使用中の頂点数をクリアする。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1365) / [実装 `DxScript::Func_ObjSpriteList2D_ClearVertexCount`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2831)

<a id="dxFunction-ObjSpriteList2D_CloseVertex"></a>

## ObjSpriteList2D_CloseVertex

- 書式　`ObjSpriteList2D_CloseVertex(id)`
- 引数
  - `id`（real） 2DスプライトリストID
- 処理　頂点追加を締め切り、位置と回転を0、拡大率を1に戻す。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1364) / [実装 `DxScript::Func_ObjSpriteList2D_CloseVertex`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2822)

<a id="dxFunction-ObjSpriteList2D_SetDestCenter"></a>

## ObjSpriteList2D_SetDestCenter

- 書式　`ObjSpriteList2D_SetDestCenter(id)`
- 引数
  - `id`（real） 2DスプライトリストID
- 処理　切り出し範囲の大きさを使い描画先矩形の中心を原点に合わせる。
- 戻り値　返却なし
- 注意　テクスチャと切り出し範囲を先に指定する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1362) / [実装 `DxScript::Func_ObjSpriteList2D_SetDestCenter`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2804)

<a id="dxFunction-ObjSpriteList2D_SetDestRect"></a>

## ObjSpriteList2D_SetDestRect

- 書式　`ObjSpriteList2D_SetDestRect(id, left, top, right, bottom)`
- 引数
  - `id`（real） 2DスプライトリストID
  - `left`（real） 左端（px）
  - `top`（real） 上端（px）
  - `right`（real） 右端（px）
  - `bottom`（real） 下端（px）
- 処理　描画先の矩形を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。右端と下端は座標で指定する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1361) / [実装 `DxScript::Func_ObjSpriteList2D_SetDestRect`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2794)

<a id="dxFunction-ObjSpriteList2D_SetSourceRect"></a>

## ObjSpriteList2D_SetSourceRect

- 書式　`ObjSpriteList2D_SetSourceRect(id, left, top, right, bottom)`
- 引数
  - `id`（real） 2DスプライトリストID
  - `left`（real） 左端（px）
  - `top`（real） 上端（px）
  - `right`（real） 右端（px）
  - `bottom`（real） 下端（px）
- 処理　テクスチャの切り出し範囲を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。右端と下端は座標で指定する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1360) / [実装 `DxScript::Func_ObjSpriteList2D_SetSourceRect`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2784)

<a id="dxFunction-ObjText_Create"></a>

## ObjText_Create

- 書式　`ObjText_Create()`
- 引数なし
- 処理　テキストオブジェクトを作成して管理側に登録する。
- 戻り値　real オブジェクトID。登録失敗時は−1。
- 使用例　`ObjText_Create()`
- 注意　不要になったら Obj_Delete で削除する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1388) / [実装 `DxScript::Func_ObjText_Create`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3006)

<a id="dxFunction-ObjText_GetTextLength"></a>

## ObjText_GetTextLength

- 書式　`ObjText_GetTextLength(id)`
- 引数
  - `id`（real） テキストオブジェクトID
- 処理　元の文字列の長さを取得する。
- 戻り値　real 半角換算の長さ。対象が無効なら値なし。
- 使用例　`ObjText_GetTextLength(id)`
- 注意　Windowsの半角判定で1、それ以外は2として数える。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1407) / [実装 `DxScript::Func_ObjText_GetTextLength`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3181)

<a id="dxFunction-ObjText_GetTextLengthCU"></a>

## ObjText_GetTextLengthCU

- 書式　`ObjText_GetTextLengthCU(id)`
- 引数
  - `id`（real） テキストオブジェクトID
- 処理　レイアウト後の各行の文字コード数の合計を取得する。
- 戻り値　real 全行の合計。対象が無効なら値なし。
- 使用例　`ObjText_GetTextLengthCU(id)`
- 注意　半角幅への換算は行わない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1408) / [実装 `DxScript::Func_ObjText_GetTextLengthCU`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3189)

<a id="dxFunction-ObjText_GetTextLengthCUL"></a>

## ObjText_GetTextLengthCUL

- 書式　`ObjText_GetTextLengthCUL(id)`
- 引数
  - `id`（real） テキストオブジェクトID
- 処理　レイアウト後の各行の文字コード数を取得する。
- 戻り値　real配列 行ごとの個数。対象が無効なら値なし。
- 使用例　`ObjText_GetTextLengthCUL(id)`
- 注意　行順に並ぶ。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1409) / [実装 `DxScript::Func_ObjText_GetTextLengthCUL`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3202)

<a id="dxFunction-ObjText_GetTotalHeight"></a>

## ObjText_GetTotalHeight

- 書式　`ObjText_GetTotalHeight(id)`
- 引数
  - `id`（real） テキストオブジェクトID
- 処理　レイアウト全体の高さを取得する。
- 戻り値　real 高さ（px）。対象が無効なら値なし。
- 使用例　`ObjText_GetTotalHeight(id)`
- 注意　文字数とは異なる。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1411) / [実装 `DxScript::Func_ObjText_GetTotalHeight`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3224)

<a id="dxFunction-ObjText_GetTotalWidth"></a>

## ObjText_GetTotalWidth

- 書式　`ObjText_GetTotalWidth(id)`
- 引数
  - `id`（real） テキストオブジェクトID
- 処理　レイアウト全体の幅を取得する。
- 戻り値　real 幅（px）。対象が無効なら値なし。
- 使用例　`ObjText_GetTotalWidth(id)`
- 注意　文字数とは異なる。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1410) / [実装 `DxScript::Func_ObjText_GetTotalWidth`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3216)

<a id="dxFunction-ObjText_SetAutoTransCenter"></a>

## ObjText_SetAutoTransCenter

- 書式　`ObjText_SetAutoTransCenter(id, enabled)`
- 引数
  - `id`（real） テキストオブジェクトID
  - `enabled`（boolean） 有効ならtrue
- 処理　変形中心の自動設定を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1404) / [実装 `DxScript::Func_ObjText_SetAutoTransCenter`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3150)

<a id="dxFunction-ObjText_SetFontBold"></a>

## ObjText_SetFontBold

- 書式　`ObjText_SetFontBold(id, enabled)`
- 引数
  - `id`（real） テキストオブジェクトID
  - `enabled`（boolean） 有効ならtrue
- 処理　太字を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1392) / [実装 `DxScript::Func_ObjText_SetFontBold`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3042)

<a id="dxFunction-ObjText_SetFontBorderColor"></a>

## ObjText_SetFontBorderColor

- 書式　`ObjText_SetFontBorderColor(id, red, green, blue)`
- 引数
  - `id`（real） テキストオブジェクトID
  - `red`（real） 赤（0～255）
  - `green`（real） 緑（0～255）
  - `blue`（real） 青（0～255）
- 処理　縁取りの色を設定する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1397) / [実装 `DxScript::Func_ObjText_SetFontBorderColor`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3086)

<a id="dxFunction-ObjText_SetFontBorderType"></a>

## ObjText_SetFontBorderType

- 書式　`ObjText_SetFontBorderType(id, amount)`
- 引数
  - `id`（real） テキストオブジェクトID
  - `amount`（real） 文字の縁取り方式（整数、BORDER_NONE、BORDER_FULL、BORDER_SHADOW）
- 処理　文字の縁取り方式を設定する。
- 戻り値　返却なし
- 使用例　`ObjText_SetFontBorderType(id, BORDER_FULL)`
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1396) / [実装 `DxScript::Func_ObjText_SetFontBorderType`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3077)

<a id="dxFunction-ObjText_SetFontBorderWidth"></a>

## ObjText_SetFontBorderWidth

- 書式　`ObjText_SetFontBorderWidth(id, amount)`
- 引数
  - `id`（real） テキストオブジェクトID
  - `amount`（real） 縁取り幅（整数、0～8192px）
- 処理　縁取り幅を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。指定範囲外の値も無視する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1395) / [実装 `DxScript::Func_ObjText_SetFontBorderWidth`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3066)

<a id="dxFunction-ObjText_SetFontColorBottom"></a>

## ObjText_SetFontColorBottom

- 書式　`ObjText_SetFontColorBottom(id, red, green, blue)`
- 引数
  - `id`（real） テキストオブジェクトID
  - `red`（real） 赤（0～255）
  - `green`（real） 緑（0～255）
  - `blue`（real） 青（0～255）
- 処理　文字下端の色を設定する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1394) / [実装 `DxScript::Func_ObjText_SetFontColorBottom`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3058)

<a id="dxFunction-ObjText_SetFontColorTop"></a>

## ObjText_SetFontColorTop

- 書式　`ObjText_SetFontColorTop(id, red, green, blue)`
- 引数
  - `id`（real） テキストオブジェクトID
  - `red`（real） 赤（0～255）
  - `green`（real） 緑（0～255）
  - `blue`（real） 青（0～255）
- 処理　文字上端の色を設定する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1393) / [実装 `DxScript::Func_ObjText_SetFontColorTop`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3050)

<a id="dxFunction-ObjText_SetFontSize"></a>

## ObjText_SetFontSize

- 書式　`ObjText_SetFontSize(id, amount)`
- 引数
  - `id`（real） テキストオブジェクトID
  - `amount`（real） 文字サイズ（整数、−16384～16384）
- 処理　文字サイズを設定する。
- 戻り値　返却なし
- 使用例　`ObjText_SetFontSize(id, 24)`
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。指定範囲外の値も無視する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1391) / [実装 `DxScript::Func_ObjText_SetFontSize`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3031)

<a id="dxFunction-ObjText_SetFontType"></a>

## ObjText_SetFontType

- 書式　`ObjText_SetFontType(id, name)`
- 引数
  - `id`（real） テキストオブジェクトID
  - `name`（string） フォント名
- 処理　描画用フォントを変更する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1390) / [実装 `DxScript::Func_ObjText_SetFontType`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3023)

<a id="dxFunction-ObjText_SetHorizontalAlignment"></a>

## ObjText_SetHorizontalAlignment

- 書式　`ObjText_SetHorizontalAlignment(id, amount)`
- 引数
  - `id`（real） テキストオブジェクトID
  - `amount`（real） 水平方向の配置（整数、ALIGNMENT_LEFT、ALIGNMENT_RIGHT、ALIGNMENT_CENTER）
- 処理　水平方向の配置を設定する。
- 戻り値　返却なし
- 使用例　`ObjText_SetHorizontalAlignment(id, ALIGNMENT_CENTER)`
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1405) / [実装 `DxScript::Func_ObjText_SetHorizontalAlignment`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3160)

<a id="dxFunction-ObjText_SetLinePitch"></a>

## ObjText_SetLinePitch

- 書式　`ObjText_SetLinePitch(id, amount)`
- 引数
  - `id`（real） テキストオブジェクトID
  - `amount`（real） 行間隔（整数、px）
- 処理　行間隔を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1400) / [実装 `DxScript::Func_ObjText_SetLinePitch`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3112)

<a id="dxFunction-ObjText_SetMaxHeight"></a>

## ObjText_SetMaxHeight

- 書式　`ObjText_SetMaxHeight(id, amount)`
- 引数
  - `id`（real） テキストオブジェクトID
  - `amount`（real） 描画領域の最大高さ（整数、px）
- 処理　描画領域の最大高さを設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1399) / [実装 `DxScript::Func_ObjText_SetMaxHeight`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3103)

<a id="dxFunction-ObjText_SetMaxWidth"></a>

## ObjText_SetMaxWidth

- 書式　`ObjText_SetMaxWidth(id, amount)`
- 引数
  - `id`（real） テキストオブジェクトID
  - `amount`（real） 描画領域の最大幅（整数、px）
- 処理　描画領域の最大幅を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1398) / [実装 `DxScript::Func_ObjText_SetMaxWidth`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3094)

<a id="dxFunction-ObjText_SetSidePitch"></a>

## ObjText_SetSidePitch

- 書式　`ObjText_SetSidePitch(id, amount)`
- 引数
  - `id`（real） テキストオブジェクトID
  - `amount`（real） 文字間隔（整数、px）
- 処理　文字間隔を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1401) / [実装 `DxScript::Func_ObjText_SetSidePitch`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3121)

<a id="dxFunction-ObjText_SetSyntacticAnalysis"></a>

## ObjText_SetSyntacticAnalysis

- 書式　`ObjText_SetSyntacticAnalysis(id, enabled)`
- 引数
  - `id`（real） テキストオブジェクトID
  - `enabled`（boolean） 有効ならtrue
- 処理　テキストの構文解析を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1406) / [実装 `DxScript::Func_ObjText_SetSyntacticAnalysis`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3171)

<a id="dxFunction-ObjText_SetText"></a>

## ObjText_SetText

- 書式　`ObjText_SetText(id, text)`
- 引数
  - `id`（real） テキストオブジェクトID
  - `text`（string） 表示文字列
- 処理　表示する文字列を変更する。
- 戻り値　返却なし
- 使用例　`ObjText_SetText(id, "Score")`
- 注意　対象が無効なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1389) / [実装 `DxScript::Func_ObjText_SetText`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3015)

<a id="dxFunction-ObjText_SetTransCenter"></a>

## ObjText_SetTransCenter

- 書式　`ObjText_SetTransCenter(id, x, y)`
- 引数
  - `id`（real） テキストオブジェクトID
  - `x`（real） 中心X（px）
  - `y`（real） 中心Y（px）
- 処理　変形の中心座標を指定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。自動設定は ObjText_SetAutoTransCenter で切り替える。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1403) / [実装 `DxScript::Func_ObjText_SetTransCenter`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3139)

<a id="dxFunction-ObjText_SetVertexColor"></a>

## ObjText_SetVertexColor

- 書式　`ObjText_SetVertexColor(id, alpha, red, green, blue)`
- 引数
  - `id`（real） テキストオブジェクトID
  - `alpha`（real） 不透明度（0が透明、255が不透明）
  - `red`（real） 赤（0～255）
  - `green`（real） 緑（0～255）
  - `blue`（real） 青（0～255）
- 処理　描画頂点の色と不透明度を設定する。
- 戻り値　返却なし
- 使用例　`ObjText_SetVertexColor(id, 200, 255, 128, 0)`
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1402) / [実装 `DxScript::Func_ObjText_SetVertexColor`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L3130)

<a id="dxFunction-ObjTrajectory3D_SetAlphaVariation"></a>

## ObjTrajectory3D_SetAlphaVariation

- 書式　`ObjTrajectory3D_SetAlphaVariation(id, diff)`
- 引数
  - `id`（real） 3D軌跡ID
  - `diff`（real） 更新ごとのアルファ減少量（非負整数）
- 処理　軌跡の透明化の速さを設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。負の整数は無視する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1375) / [実装 `DxScript::Func_ObjTrajectory3D_SetAlphaVariation`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2893)

<a id="dxFunction-ObjTrajectory3D_SetComplementCount"></a>

## ObjTrajectory3D_SetComplementCount

- 書式　`ObjTrajectory3D_SetComplementCount(id, count)`
- 引数
  - `id`（real） 3D軌跡ID
  - `count`（real） 補間数（1～65536）
- 処理　軌跡の補間数を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。範囲外の整数は無視する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1376) / [実装 `DxScript::Func_ObjTrajectory3D_SetComplementCount`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2904)

<a id="dxFunction-ObjTrajectory3D_SetInitialPoint"></a>

## ObjTrajectory3D_SetInitialPoint

- 書式　`ObjTrajectory3D_SetInitialPoint(id, x1, y1, z1, x2, y2, z2)`
- 引数
  - `id`（real） 3D軌跡ID
  - `x1`（real） 第1端点のX座標
  - `y1`（real） 第1端点のY座標
  - `z1`（real） 第1端点のZ座標
  - `x2`（real） 第2端点のX座標
  - `y2`（real） 第2端点のY座標
  - `z2`（real） 第2端点のZ座標
- 処理　軌跡の初期線分を2点で指定する。
- 戻り値　返却なし
- 使用例　`ObjTrajectory3D_SetInitialPoint(id, -1, 0, 0, 1, 0, 0)`
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1374) / [実装 `DxScript::Func_ObjTrajectory3D_SetInitialPoint`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2882)

<a id="dxFunction-Obj_Delete"></a>

## Obj_Delete

- 書式　`Obj_Delete(id)`
- 引数
  - `id`（real） オブジェクトID
- 処理　メインスレッドで削除フラグを立て、管理表から対象を外す。
- 戻り値　返却なし
- 使用例　`Obj_Delete(id)`
- 注意　無効IDなら何もしない。最後の参照がなくなるとIDは再利用され得る。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1279) / [実装 `DxScript::Func_Obj_Delete`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1985)

<a id="dxFunction-Obj_DeleteValue"></a>

## Obj_DeleteValue

- 書式　`Obj_DeleteValue(id, key)`
- 引数
  - `id`（real） オブジェクトID
  - `key`（string） オブジェクト内のキー
- 処理　指定したキーとその値を削除する。
- 戻り値　返却なし
- 注意　対象やキーが存在しなければ何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1290) / [実装 `DxScript::Func_Obj_DeleteValue`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2087)

<a id="dxFunction-Obj_GetRenderPriority"></a>

## Obj_GetRenderPriority

- 書式　`Obj_GetRenderPriority(id)`
- 引数
  - `id`（real） オブジェクトID
- 処理　正規化した描画優先度を取得する。
- 戻り値　real 0～1の優先度。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1285) / [実装 `DxScript::Func_Obj_GetRenderPriority`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2042)

<a id="dxFunction-Obj_GetRenderPriorityI"></a>

## Obj_GetRenderPriorityI

- 書式　`Obj_GetRenderPriorityI(id)`
- 引数
  - `id`（real） オブジェクトID
- 処理　優先度に描画区分数から1を引いた値を掛け、最も近い番号に丸める。
- 戻り値　real 0始まりの描画区分番号。区分がなければ−1。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1286) / [実装 `DxScript::Func_Obj_GetRenderPriorityI`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2052)

<a id="dxFunction-Obj_GetType"></a>

## Obj_GetType

- 書式　`Obj_GetType(id)`
- 引数
  - `id`（real） オブジェクトID
- 処理　登録されているオブジェクトの種類を調べる。
- 戻り値　real オブジェクト種別。無効なら−1。
- 使用例　`Obj_GetType(id)`
- 注意　オブジェクト固有のIDとは異なる。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1292) / [実装 `DxScript::Func_Obj_GetType`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2103)

<a id="dxFunction-Obj_GetValue"></a>

## Obj_GetValue

- 書式　`Obj_GetValue(id, key)`
- 引数
  - `id`（real） オブジェクトID
  - `key`（string） オブジェクト内のキー
- 処理　キーに対応する値を取得する。存在しないキーは空の値で登録する。
- 戻り値　任意 保存値。対象や値がなければ値なし。
- 使用例　`Obj_GetValue(id, "hp")`
- 注意　キーを追加したくないときは Obj_GetValueD を使う。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1287) / [実装 `DxScript::Func_Obj_GetValue`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2063)

<a id="dxFunction-Obj_GetValueD"></a>

## Obj_GetValueD

- 書式　`Obj_GetValueD(id, key, fallback)`
- 引数
  - `id`（real） オブジェクトID
  - `key`（string） オブジェクト内のキー
  - `fallback`（任意） 既定値
- 処理　キーを追加せずに値を参照する。
- 戻り値　任意 保存値。キーまたは対象がなければ既定値。
- 使用例　`Obj_GetValueD(id, "hp", 0)`
- 注意　空の値が登録済みならその値を返す。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1288) / [実装 `DxScript::Func_Obj_GetValueD`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2071)

<a id="dxFunction-Obj_IsDeleted"></a>

## Obj_IsDeleted

- 書式　`Obj_IsDeleted(id)`
- 引数
  - `id`（real） オブジェクトID
- 処理　IDからオブジェクトを参照できるか調べる。
- 戻り値　boolean 参照できなければtrue。
- 使用例　`Obj_IsDeleted(id)`
- 注意　無効なIDでもtrueになる。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1280) / [実装 `DxScript::Func_Obj_IsDeleted`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1993)

<a id="dxFunction-Obj_IsValueExists"></a>

## Obj_IsValueExists

- 書式　`Obj_IsValueExists(id, key)`
- 引数
  - `id`（real） オブジェクトID
  - `key`（string） オブジェクト内のキー
- 処理　キーの登録有無を調べる。
- 戻り値　boolean 登録済みならtrue。対象無効なら値なし。
- 注意　登録された値の真偽は問わない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1291) / [実装 `DxScript::Func_Obj_IsValueExists`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2095)

<a id="dxFunction-Obj_IsVisible"></a>

## Obj_IsVisible

- 書式　`Obj_IsVisible(id)`
- 引数
  - `id`（real） オブジェクトID
- 処理　表示フラグを確認する。
- 戻り値　boolean 表示が有効ならtrue、無効な対象ならfalse。
- 注意　実際に画面内にあるかは判定しない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1282) / [実装 `DxScript::Func_Obj_IsVisible`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2008)

<a id="dxFunction-Obj_SetRenderPriority"></a>

## Obj_SetRenderPriority

- 書式　`Obj_SetRenderPriority(id, priority)`
- 引数
  - `id`（real） オブジェクトID
  - `priority`（real） 描画優先度（0～1）
- 処理　描画優先度を正規化された値で設定する。
- 戻り値　返却なし
- 使用例　`Obj_SetRenderPriority(id, 0.5)`
- 注意　対象が無効なら何もしない。範囲外は0～1に制限し、NaNは0にする。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1283) / [実装 `DxScript::Func_Obj_SetRenderPriority`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2015)

<a id="dxFunction-Obj_SetRenderPriorityI"></a>

## Obj_SetRenderPriorityI

- 書式　`Obj_SetRenderPriorityI(id, index)`
- 引数
  - `id`（real） オブジェクトID
  - `index`（real） 描画区分の番号（0始まり）
- 処理　0.5を加えて整数化し、区分数から1を引いた値で割って描画優先度を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。区分数が1以下なら変更せず、計算結果は0～1に制限する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1284) / [実装 `DxScript::Func_Obj_SetRenderPriorityI`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2026)

<a id="dxFunction-Obj_SetValue"></a>

## Obj_SetValue

- 書式　`Obj_SetValue(id, key, item)`
- 引数
  - `id`（real） オブジェクトID
  - `key`（string） オブジェクト内のキー
  - `item`（任意） 保存する値
- 処理　キーに値を登録し、既存なら上書きする。
- 戻り値　返却なし
- 使用例　`Obj_SetValue(id, "hp", 10)`
- 注意　対象が無効なら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1289) / [実装 `DxScript::Func_Obj_SetValue`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2079)

<a id="dxFunction-Obj_SetVisible"></a>

## Obj_SetVisible

- 書式　`Obj_SetVisible(id, visible)`
- 引数
  - `id`（real） オブジェクトID
  - `visible`（boolean） 表示するならtrue
- 処理　表示フラグを変更する。
- 戻り値　返却なし
- 使用例　`Obj_SetVisible(id, false)`
- 注意　対象が無効なら何もしない。非表示にしても削除しない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1281) / [実装 `DxScript::Func_Obj_SetVisible`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L2000)

<a id="dxFunction-PlayBGM"></a>

## PlayBGM

- 書式　`PlayBGM(path, start, end)`
- 引数
  - `path`（string） 登録した音声ファイルのパス
  - `start`（real） ループ開始位置（秒）
  - `end`（real） ループ終了位置（秒）
- 処理　BGM区分でループを有効にし、指定区間で再生を予約する。
- 戻り値　返却なし
- 注意　LoadSound で未登録のパス、または非有限の開始・終了位置なら予約しない。同じパスの未処理の予約は後の指定で上書きされる。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1199) / [実装 `DxScript::Func_PlayBGM`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1748)

<a id="dxFunction-PlaySE"></a>

## PlaySE

- 書式　`PlaySE(path)`
- 引数
  - `path`（string） 登録した音声ファイルのパス
- 処理　ループなしの効果音として再生を予約する。
- 戻り値　返却なし
- 使用例　`PlaySE("effect.wav")`
- 注意　LoadSound で登録されていないパスなら何もしない。同じパスの未処理の予約は後の指定で上書きされる。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1200) / [実装 `DxScript::Func_PlaySE`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1770)

<a id="dxFunction-RemoveSound"></a>

## RemoveSound

- 書式　`RemoveSound(path)`
- 引数
  - `path`（string） 登録した音声ファイルのパス
- 処理　音声プレイヤーに削除を要求し、登録を解除する。
- 戻り値　返却なし
- 使用例　`RemoveSound("effect.wav")`
- 注意　LoadSound で登録されていないパスなら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1198) / [実装 `DxScript::Func_RemoveSound`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1733)

<a id="dxFunction-RemoveTexture"></a>

## RemoveTexture

- 書式　`RemoveTexture(path)`
- 引数
  - `path`（string） 登録された画像のパス
- 処理　正規化したパスのテクスチャをスクリプトの管理表から外す。
- 戻り値　返却なし
- 注意　登録がなければ何もしない。ファイル自体は削除しない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1217) / [実装 `DxScript::Func_RemoveTexture`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1896)

<a id="dxFunction-Reset2DCamera"></a>

## Reset2DCamera

- 書式　`Reset2DCamera()`
- 引数なし
- 処理　2Dカメラを初期位置、両軸等倍、回転0度、画面全体のクリップ範囲に戻す。
- 戻り値　返却なし
- 注意　リセット位置が未指定なら画面中央を使う。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1265) / [実装 `DxScript::Func_Reset2DCamera`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L405)

<a id="dxFunction-ResetShader"></a>

## ResetShader

- 書式　`ResetShader(low, high)`
- 引数
  - `low`（real） 開始優先度（0～1）
  - `high`（real） 終了優先度（0～1）
- 処理　指定優先度範囲のシェーダーを解除する。
- 戻り値　返却なし
- 注意　描画区分の番号に四捨五入し両端を含める。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1230) / [実装 `DxScript::Func_ResetShader`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L184)

<a id="dxFunction-ResetShaderI"></a>

## ResetShaderI

- 書式　`ResetShaderI(low, high)`
- 引数
  - `low`（real） 開始描画優先度（整数）
  - `high`（real） 終了描画優先度（整数）
- 処理　指定優先度範囲のシェーダーを解除する。
- 戻り値　返却なし
- 使用例　`ResetShaderI(20, 40)`
- 注意　両端に0.5を加えて整数化し、正規化した後に描画区分の番号に再変換する。区分数が1以下なら無視する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1231) / [実装 `DxScript::Func_ResetShaderI`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L196)

<a id="dxFunction-SaveRenderedTextureA1"></a>

## SaveRenderedTextureA1

- 書式　`SaveRenderedTextureA1(name, path)`
- 引数
  - `name`（string） 描画先テクスチャ名
  - `path`（string） 書き出し先のパス
- 処理　描画先テクスチャから画面サイズの領域をBMP形式で保存する。
- 戻り値　返却なし
- 注意　対象未取得なら保存しない。成功の戻り値はない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1225) / [実装 `DxScript::Func_SaveRenderedTextureA1`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L100)

<a id="dxFunction-SaveRenderedTextureA2"></a>

## SaveRenderedTextureA2

- 書式　`SaveRenderedTextureA2(name, path, left, top, right, bottom)`
- 引数
  - `name`（string） 描画先テクスチャ名
  - `path`（string） 書き出し先のパス
  - `left`（real） 左端（px、整数）
  - `top`（real） 上端（px、整数）
  - `right`（real） 右端（px、整数）
  - `bottom`（real） 下端（px、整数）
- 処理　描画先テクスチャから指定した矩形領域をBMP形式で保存する。
- 戻り値　返却なし
- 注意　対象未取得なら保存しない。成功の戻り値はない。整数変換できなければ何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1226) / [実装 `DxScript::Func_SaveRenderedTextureA2`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L110)

<a id="dxFunction-Set2DCameraAngleZ"></a>

## Set2DCameraAngleZ

- 書式　`Set2DCameraAngleZ(amount)`
- 引数
  - `amount`（real） Z軸回転角（度）
- 処理　2DカメラのZ軸回転角を設定する。
- 戻り値　返却なし
- 使用例　`Set2DCameraAngleZ(30)`
- 注意　入力は単精度に変換される。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1261) / [実装 `DxScript::Func_Set2DCameraAngleZ`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L377)

<a id="dxFunction-Set2DCameraFocusX"></a>

## Set2DCameraFocusX

- 書式　`Set2DCameraFocusX(amount)`
- 引数
  - `amount`（real） 注視点のX座標（px）
- 処理　2Dカメラの注視点のX座標を設定する。
- 戻り値　返却なし
- 注意　入力は単精度に変換される。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1259) / [実装 `DxScript::Func_Set2DCameraFocusX`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L363)

<a id="dxFunction-Set2DCameraFocusY"></a>

## Set2DCameraFocusY

- 書式　`Set2DCameraFocusY(amount)`
- 引数
  - `amount`（real） 注視点のY座標（px）
- 処理　2Dカメラの注視点のY座標を設定する。
- 戻り値　返却なし
- 注意　入力は単精度に変換される。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1260) / [実装 `DxScript::Func_Set2DCameraFocusY`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L370)

<a id="dxFunction-Set2DCameraRatio"></a>

## Set2DCameraRatio

- 書式　`Set2DCameraRatio(amount)`
- 引数
  - `amount`（real） 両軸の拡大率（1が等倍）
- 処理　2Dカメラの両軸の拡大率を設定する。
- 戻り値　返却なし
- 使用例　`Set2DCameraRatio(1.5)`
- 注意　入力は単精度に変換される。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1262) / [実装 `DxScript::Func_Set2DCameraRatio`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L384)

<a id="dxFunction-Set2DCameraRatioX"></a>

## Set2DCameraRatioX

- 書式　`Set2DCameraRatioX(amount)`
- 引数
  - `amount`（real） 横方向の拡大率（1が等倍）
- 処理　2Dカメラの横方向の拡大率を設定する。
- 戻り値　返却なし
- 注意　入力は単精度に変換される。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1263) / [実装 `DxScript::Func_Set2DCameraRatioX`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L391)

<a id="dxFunction-Set2DCameraRatioY"></a>

## Set2DCameraRatioY

- 書式　`Set2DCameraRatioY(amount)`
- 引数
  - `amount`（real） 縦方向の拡大率（1が等倍）
- 処理　2Dカメラの縦方向の拡大率を設定する。
- 戻り値　返却なし
- 注意　入力は単精度に変換される。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1264) / [実装 `DxScript::Func_Set2DCameraRatioY`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L398)

<a id="dxFunction-SetCameraAzimuthAngle"></a>

## SetCameraAzimuthAngle

- 書式　`SetCameraAzimuthAngle(amount)`
- 引数
  - `amount`（real） 方位角（度、XZ平面で+Xを0として+Z方向が正）
- 処理　3Dカメラの方位角を設定する。
- 戻り値　返却なし
- 注意　単精度に変換して保持する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1239) / [実装 `DxScript::Func_SetCameraAzimuthAngle`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L243)

<a id="dxFunction-SetCameraElevationAngle"></a>

## SetCameraElevationAngle

- 書式　`SetCameraElevationAngle(amount)`
- 引数
  - `amount`（real） 仰角（度、+Y方向が正）
- 処理　3Dカメラの仰角を設定する。
- 戻り値　返却なし
- 注意　単精度に変換して保持する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1240) / [実装 `DxScript::Func_SetCameraElevationAngle`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L250)

<a id="dxFunction-SetCameraFocusX"></a>

## SetCameraFocusX

- 書式　`SetCameraFocusX(amount)`
- 引数
  - `amount`（real） 注視点のX座標（空間座標単位）
- 処理　3Dカメラの注視点のX座標を設定する。
- 戻り値　返却なし
- 注意　単精度に変換して保持する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1234) / [実装 `DxScript::Func_SetCameraFocusX`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L204)

<a id="dxFunction-SetCameraFocusXYZ"></a>

## SetCameraFocusXYZ

- 書式　`SetCameraFocusXYZ(x, y, z)`
- 引数
  - `x`（real） X座標
  - `y`（real） Y座標
  - `z`（real） Z座標
- 処理　3Dカメラの注視点を3軸まとめて設定する。
- 戻り値　返却なし
- 使用例　`SetCameraFocusXYZ(0, 0, 0)`
- 注意　各値を単精度に変換する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1237) / [実装 `DxScript::Func_SetCameraFocusXYZ`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L225)

<a id="dxFunction-SetCameraFocusY"></a>

## SetCameraFocusY

- 書式　`SetCameraFocusY(amount)`
- 引数
  - `amount`（real） 注視点のY座標（空間座標単位）
- 処理　3Dカメラの注視点のY座標を設定する。
- 戻り値　返却なし
- 注意　単精度に変換して保持する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1235) / [実装 `DxScript::Func_SetCameraFocusY`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L211)

<a id="dxFunction-SetCameraFocusZ"></a>

## SetCameraFocusZ

- 書式　`SetCameraFocusZ(amount)`
- 引数
  - `amount`（real） 注視点のZ座標（空間座標単位）
- 処理　3Dカメラの注視点のZ座標を設定する。
- 戻り値　返却なし
- 注意　単精度に変換して保持する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1236) / [実装 `DxScript::Func_SetCameraFocusZ`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L218)

<a id="dxFunction-SetCameraPerspectiveClip"></a>

## SetCameraPerspectiveClip

- 書式　`SetCameraPerspectiveClip(near, far)`
- 引数
  - `near`（real） 手前のクリップ距離
  - `far`（real） 奥のクリップ距離
- 処理　描画画面の幅・高さと指定した距離で3Dカメラの投影行列を再設定する。
- 戻り値　返却なし
- 使用例　`SetCameraPerspectiveClip(1, 2000)`
- 注意　正の距離で手前より奥を大きく指定する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1256) / [実装 `DxScript::Func_SetCameraPerspectiveClip`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L350)

<a id="dxFunction-SetCameraPitch"></a>

## SetCameraPitch

- 書式　`SetCameraPitch(amount)`
- 引数
  - `amount`（real） ピッチ角（度）
- 処理　3Dカメラのピッチ角を設定する。
- 戻り値　返却なし
- 注意　単精度に変換して保持する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1242) / [実装 `DxScript::Func_SetCameraPitch`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L264)

<a id="dxFunction-SetCameraRadius"></a>

## SetCameraRadius

- 書式　`SetCameraRadius(amount)`
- 引数
  - `amount`（real） 注視点を中心とする半径（空間座標単位）
- 処理　3Dカメラの注視点を中心とする半径を設定する。
- 戻り値　返却なし
- 注意　単精度に変換して保持する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1238) / [実装 `DxScript::Func_SetCameraRadius`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L236)

<a id="dxFunction-SetCameraRoll"></a>

## SetCameraRoll

- 書式　`SetCameraRoll(amount)`
- 引数
  - `amount`（real） ロール角（度）
- 処理　3Dカメラのロール角を設定する。
- 戻り値　返却なし
- 注意　単精度に変換して保持する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1243) / [実装 `DxScript::Func_SetCameraRoll`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L271)

<a id="dxFunction-SetCameraYaw"></a>

## SetCameraYaw

- 書式　`SetCameraYaw(amount)`
- 引数
  - `amount`（real） ヨー角（度）
- 処理　3Dカメラのヨー角を設定する。
- 戻り値　返却なし
- 注意　単精度に変換して保持する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1241) / [実装 `DxScript::Func_SetCameraYaw`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L257)

<a id="dxFunction-SetFogEnable"></a>

## SetFogEnable

- 書式　`SetFogEnable(enabled)`
- 引数
  - `enabled`（boolean） 有効ならtrue
- 処理　フォグの有効状態を切り替え、色・開始距離・終了距離を0に設定する。
- 戻り値　返却なし
- 注意　以前の設定は保持しない。色や距離も指定するには SetFogParam を使う。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1220) / [実装 `DxScript::Func_SetFogEnable`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L20)

<a id="dxFunction-SetFogParam"></a>

## SetFogParam

- 書式　`SetFogParam(start, end, red, green, blue)`
- 引数
  - `start`（real） 開始距離
  - `end`（real） 終了距離
  - `red`（real） 赤（0～255）
  - `green`（real） 緑（0～255）
  - `blue`（real） 青（0～255）
- 処理　フォグを有効にし、開始距離・終了距離とRGB色を設定する。
- 戻り値　返却なし
- 使用例　`SetFogParam(100, 500, 128, 128, 128)`
- 注意　アルファは255固定。オブジェクト側には ObjRender_SetFogEnable がある。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1221) / [実装 `DxScript::Func_SetFogParam`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L27)

<a id="dxFunction-SetRenderTarget"></a>

## SetRenderTarget

- 書式　`SetRenderTarget(name)`
- 引数
  - `name`（string） 描画先テクスチャ名
- 処理　指定した描画先に一時的に切り替えてクリアし、元の描画先へ戻す。
- 戻り値　返却なし
- 注意　未取得・切替失敗時は何もしない。切り替えた状態は維持しない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1223) / [実装 `DxScript::Func_SetRenderTarget`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L63)

<a id="dxFunction-SetShader"></a>

## SetShader

- 書式　`SetShader(id, low, high)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `low`（real） 開始優先度（0～1）
  - `high`（real） 終了優先度（0～1）
- 処理　対象のシェーダーを指定優先度範囲に適用する。
- 戻り値　返却なし
- 注意　描画区分の番号に四捨五入し両端を含める。対象無効なら変更せず、対象にシェーダーがなければ解除する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1228) / [実装 `DxScript::Func_SetShader`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L158)

<a id="dxFunction-SetShaderI"></a>

## SetShaderI

- 書式　`SetShaderI(id, low, high)`
- 引数
  - `id`（real） 描画オブジェクトID
  - `low`（real） 開始描画優先度（整数）
  - `high`（real） 終了描画優先度（整数）
- 処理　対象のシェーダーを指定優先度範囲に適用する。
- 戻り値　返却なし
- 使用例　`SetShaderI(id, 20, 40)`
- 注意　両端に0.5を加えて整数化し、正規化した後に描画区分の番号に再変換する。区分数が1以下なら無視する。対象無効なら変更せず、対象にシェーダーがなければ解除する。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1229) / [実装 `DxScript::Func_SetShaderI`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScriptRenderSettings.cpp#L173)

<a id="dxFunction-SetVirtualKeyState"></a>

## SetVirtualKeyState

- 書式　`SetVirtualKeyState(id, state)`
- 引数
  - `id`（real） 仮想キーID（整数）
  - `state`（real） KEY_FREE、KEY_PUSH、KEY_HOLD、KEY_PULL などの状態番号
- 処理　登録済みの仮想キーの状態を上書きする。
- 戻り値　返却なし
- 注意　整数変換できなければ何もしない。未登録のキーには作用しない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1210) / [実装 `DxScript::Func_SetVirtualKeyState`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1849)

<a id="dxFunction-StopSound"></a>

## StopSound

- 書式　`StopSound(path)`
- 引数
  - `path`（string） 登録した音声ファイルのパス
- 処理　再生を止め、予約も取り消す。
- 戻り値　返却なし
- 使用例　`StopSound("effect.wav")`
- 注意　LoadSound で登録されていないパスなら何もしない。
- 根拠　[登録 dxFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1201) / [実装 `DxScript::Func_StopSound`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/DxScript.cpp#L1789)
