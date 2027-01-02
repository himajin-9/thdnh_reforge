# キー・マウス入力

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`GetKeyState`](#dxFunction-GetKeyState)
- [`GetMouseMoveZ`](#dxFunction-GetMouseMoveZ)
- [`GetMouseState`](#dxFunction-GetMouseState)
- [`GetMouseX`](#dxFunction-GetMouseX)
- [`GetMouseY`](#dxFunction-GetMouseY)
- [`GetVirtualKeyState`](#dxFunction-GetVirtualKeyState)
- [`SetVirtualKeyState`](#dxFunction-SetVirtualKeyState)
- [`AddReplayTargetVirtualKey`](#stgControlFunction-AddReplayTargetVirtualKey)
- [`AddVirtualKey`](#stgControlFunction-AddVirtualKey)
- [`SetSkipModeKey`](#stgControlFunction-SetSkipModeKey)

<a id="stgControlFunction-AddReplayTargetVirtualKey"></a>

## AddReplayTargetVirtualKey（引数：1）

- 書式　`AddReplayTargetVirtualKey(id)`

**引数**

1. `id`（real）仮想キーID（整数）

- 処理　仮想キーをリプレイ記録対象に追加する。実行中のキー記録管理にも反映する。
- 戻り値　返却なし
- 注意　IDの整数変換失敗はエラー。キー割当そのものは AddVirtualKey で行う。
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-AddReplayTargetVirtualKey)

---

<a id="stgControlFunction-AddVirtualKey"></a>

## AddVirtualKey（引数：3）

- 書式　`AddVirtualKey(id, key, button)`

**引数**

1. `id`（real）仮想キーID（整数）
2. `key`（real）キーボードのキーコード（整数）
3. `button`（real）パッドのボタン番号（整数）

- 処理　現在選択中のパッドとキーボードを仮想キーに割り当てる。
- 戻り値　返却なし
- 注意　IDの整数変換失敗はエラー。ほかの2値の変換失敗なら登録しない。
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-AddVirtualKey)

---

<a id="dxFunction-GetKeyState"></a>

## GetKeyState（引数：1）

- 書式　`GetKeyState(key)`

**引数**

1. `key`（real）キーボードのキーコード

- 処理　キーボードの入力状態を取得する。
- 戻り値　real KEY_FREE（未押下）、KEY_PUSH（押下直後）、KEY_HOLD（押下中）、KEY_PULL（解放直後）。
- 注意　範囲外または未登録なら KEY_FREE。
- 使用例　`GetKeyState(KEY_ESCAPE)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetKeyState)

---

<a id="dxFunction-GetMouseMoveZ"></a>

## GetMouseMoveZ（引数：0）

- 書式　`GetMouseMoveZ()`

**引数：** なし


- 処理　マウスホイールの入力を読み取る。
- 戻り値　real DirectInputのZ方向移動量。
- 注意　累積位置ではなく移動量。
- 使用例　`GetMouseMoveZ()`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetMouseMoveZ)

---

<a id="dxFunction-GetMouseState"></a>

## GetMouseState（引数：1）

- 書式　`GetMouseState(button)`

**引数**

1. `button`（real）MOUSE_LEFT、MOUSE_RIGHT、MOUSE_MIDDLE など

- 処理　マウスボタンの入力状態を取得する。
- 戻り値　real KEY_FREE（未押下）、KEY_PUSH（押下直後）、KEY_HOLD（押下中）、KEY_PULL（解放直後）。
- 注意　範囲外または未登録なら KEY_FREE。
- 使用例　`GetMouseState(MOUSE_LEFT)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetMouseState)

---

<a id="dxFunction-GetMouseX"></a>

## GetMouseX（引数：0）

- 書式　`GetMouseX()`

**引数：** なし


- 処理　カーソルのクライアント座標を描画画面の寸法に換算する。
- 戻り値　real マウスのX座標（px）。
- 注意　ウィンドウの表示倍率を反映した座標。
- 使用例　`GetMouseX()`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetMouseX)

---

<a id="dxFunction-GetMouseY"></a>

## GetMouseY（引数：0）

- 書式　`GetMouseY()`

**引数：** なし


- 処理　カーソルのクライアント座標を描画画面の寸法に換算する。
- 戻り値　real マウスのY座標（px）。
- 注意　ウィンドウの表示倍率を反映した座標。
- 使用例　`GetMouseY()`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetMouseY)

---

<a id="dxFunction-GetVirtualKeyState"></a>

## GetVirtualKeyState（引数：1）

- 書式　`GetVirtualKeyState(id)`

**引数**

1. `id`（real）仮想キーID（整数）

- 処理　仮想キーの入力状態を取得する。
- 戻り値　real KEY_FREE（未押下）、KEY_PUSH（押下直後）、KEY_HOLD（押下中）、KEY_PULL（解放直後）。
- 注意　範囲外または未登録なら KEY_FREE。
- 使用例　`GetVirtualKeyState(id)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-GetVirtualKeyState)

---

<a id="stgControlFunction-SetSkipModeKey"></a>

## SetSkipModeKey（引数：1）

- 書式　`SetSkipModeKey(key)`

**引数**

1. `key`（real）高速実行に使うキーコード（整数）

- 処理　FPS制御部の高速実行キーを変更する。
- 戻り値　返却なし
- 注意　整数変換失敗はエラー。初期値は左Ctrl。
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-SetSkipModeKey)

---

<a id="dxFunction-SetVirtualKeyState"></a>

## SetVirtualKeyState（引数：2）

- 書式　`SetVirtualKeyState(id, state)`

**引数**

1. `id`（real）仮想キーID（整数）
2. `state`（real）KEY_FREE、KEY_PUSH、KEY_HOLD、KEY_PULL などの状態番号

- 処理　登録済みの仮想キーの状態を上書きする。
- 戻り値　返却なし
- 注意　整数変換できなければ何もしない。未登録のキーには作用しない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-SetVirtualKeyState)

---

