# 自機関連

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`GetAngleToPlayer`](#stgFunction-GetAngleToPlayer)
- [`GetPlayerClip`](#stgFunction-GetPlayerClip)
- [`GetPlayerDownStateFrame`](#stgFunction-GetPlayerDownStateFrame)
- [`GetPlayerInvincibilityFrame`](#stgFunction-GetPlayerInvincibilityFrame)
- [`GetPlayerLife`](#stgFunction-GetPlayerLife)
- [`GetPlayerObjectID`](#stgFunction-GetPlayerObjectID)
- [`GetPlayerPower`](#stgFunction-GetPlayerPower)
- [`GetPlayerRebirthFrame`](#stgFunction-GetPlayerRebirthFrame)
- [`GetPlayerScriptID`](#stgFunction-GetPlayerScriptID)
- [`GetPlayerSpeed`](#stgFunction-GetPlayerSpeed)
- [`GetPlayerSpell`](#stgFunction-GetPlayerSpell)
- [`GetPlayerState`](#stgFunction-GetPlayerState)
- [`GetPlayerX`](#stgFunction-GetPlayerX)
- [`GetPlayerY`](#stgFunction-GetPlayerY)
- [`IsPermitPlayerShot`](#stgFunction-IsPermitPlayerShot)
- [`IsPermitPlayerSpell`](#stgFunction-IsPermitPlayerSpell)
- [`IsPlayerLastSpellWait`](#stgFunction-IsPlayerLastSpellWait)
- [`IsPlayerSpellActive`](#stgFunction-IsPlayerSpellActive)
- [`SetForbidPlayerShot`](#stgFunction-SetForbidPlayerShot)
- [`SetForbidPlayerSpell`](#stgFunction-SetForbidPlayerSpell)
- [`SetPlayerAutoItemCollectLine`](#stgFunction-SetPlayerAutoItemCollectLine)
- [`SetPlayerClip`](#stgFunction-SetPlayerClip)
- [`SetPlayerDownStateFrame`](#stgFunction-SetPlayerDownStateFrame)
- [`SetPlayerInvincibilityFrame`](#stgFunction-SetPlayerInvincibilityFrame)
- [`SetPlayerLife`](#stgFunction-SetPlayerLife)
- [`SetPlayerPower`](#stgFunction-SetPlayerPower)
- [`SetPlayerRebirthFrame`](#stgFunction-SetPlayerRebirthFrame)
- [`SetPlayerRebirthLossFrame`](#stgFunction-SetPlayerRebirthLossFrame)
- [`SetPlayerSpeed`](#stgFunction-SetPlayerSpeed)
- [`SetPlayerSpell`](#stgFunction-SetPlayerSpell)

<a id="stgFunction-GetAngleToPlayer"></a>

## GetAngleToPlayer（引数：1）

- 書式　`GetAngleToPlayer(id)`

**引数**

1. `id`（real）描画オブジェクトID

- 処理　対象の描画位置から自機位置への方向を求める。
- 戻り値　real −180～180度。自機または対象がない場合は−1。
- 注意　右が0度、下が90度。−1度は実際の方向とも重なる。
- 使用例　`GetAngleToPlayer(id)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetAngleToPlayer)

---

<a id="stgFunction-GetPlayerClip"></a>

## GetPlayerClip（引数：0）

- 書式　`GetPlayerClip()`

**引数：** なし


- 処理　自機の移動範囲を調べる。
- 戻り値　real配列 左、上、右、下の順（px）。
- 注意　自機を直接参照するため生成後に呼び出す。
- 使用例　`GetPlayerClip()`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetPlayerClip)

---

<a id="stgFunction-GetPlayerDownStateFrame"></a>

## GetPlayerDownStateFrame（引数：0）

- 書式　`GetPlayerDownStateFrame()`

**引数：** なし


- 処理　自機の撃墜状態の設定フレーム数を読み取る。
- 戻り値　real 撃墜状態の設定フレーム数。自機がなければ0。
- 注意　0は正常時にも返り得る。
- 使用例　`GetPlayerDownStateFrame()`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetPlayerDownStateFrame)

---

<a id="stgFunction-GetPlayerInvincibilityFrame"></a>

## GetPlayerInvincibilityFrame（引数：0）

- 書式　`GetPlayerInvincibilityFrame()`

**引数：** なし


- 処理　自機の無敵時間の残りフレーム数を読み取る。
- 戻り値　real 無敵時間の残りフレーム数。自機がなければ0。
- 注意　0は正常時にも返り得る。
- 使用例　`GetPlayerInvincibilityFrame()`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetPlayerInvincibilityFrame)

---

<a id="stgFunction-GetPlayerLife"></a>

## GetPlayerLife（引数：0）

- 書式　`GetPlayerLife()`

**引数：** なし


- 処理　自機の残機数を読み取る。
- 戻り値　real 残機数。自機がなければ0。
- 注意　0は正常時にも返り得る。
- 使用例　`GetPlayerLife()`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetPlayerLife)

---

<a id="stgFunction-GetPlayerObjectID"></a>

## GetPlayerObjectID（引数：0）

- 書式　`GetPlayerObjectID()`

**引数：** なし


- 処理　オブジェクト管理側の自機IDを読む。
- 戻り値　real 自機オブジェクトID。初期値は−1。
- 注意　スクリプトIDとは用途が異なる。
- 使用例　`GetPlayerObjectID()`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetPlayerObjectID)

---

<a id="stgFunction-GetPlayerPower"></a>

## GetPlayerPower（引数：0）

- 書式　`GetPlayerPower()`

**引数：** なし


- 処理　自機のパワーを読み取る。
- 戻り値　real パワー。自機がなければ0。
- 注意　0は正常時にも返り得る。
- 使用例　`GetPlayerPower()`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetPlayerPower)

---

<a id="stgFunction-GetPlayerRebirthFrame"></a>

## GetPlayerRebirthFrame（引数：0）

- 書式　`GetPlayerRebirthFrame()`

**引数：** なし


- 処理　自機の喰らいボムの受付フレーム数を読み取る。
- 戻り値　real 喰らいボムの受付フレーム数。自機がなければ0。
- 注意　0は正常時にも返り得る。
- 使用例　`GetPlayerRebirthFrame()`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetPlayerRebirthFrame)

---

<a id="stgFunction-GetPlayerScriptID"></a>

## GetPlayerScriptID（引数：0）

- 書式　`GetPlayerScriptID()`

**引数：** なし


- 処理　自機用スクリプト管理側からIDを取得する。
- 戻り値　real 自機スクリプトID。初期値は−1。
- 注意　オブジェクトを操作する場合は GetPlayerObjectID を使う。
- 使用例　`GetPlayerScriptID()`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetPlayerScriptID)

---

<a id="stgFunction-GetPlayerSpeed"></a>

## GetPlayerSpeed（引数：0）

- 書式　`GetPlayerSpeed()`

**引数：** なし


- 処理　自機の移動速度を調べる。
- 戻り値　real配列 高速、低速の順（px/フレーム）。
- 注意　自機を直接参照するため生成後に呼び出す。
- 使用例　`GetPlayerSpeed()`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetPlayerSpeed)

---

<a id="stgFunction-GetPlayerSpell"></a>

## GetPlayerSpell（引数：0）

- 書式　`GetPlayerSpell()`

**引数：** なし


- 処理　自機のスペル残数を読み取る。
- 戻り値　real 残りスペル数。自機がなければ0。
- 注意　0は正常時にも返り得る。
- 使用例　`GetPlayerSpell()`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetPlayerSpell)

---

<a id="stgFunction-GetPlayerState"></a>

## GetPlayerState（引数：0）

- 書式　`GetPlayerState()`

**引数：** なし


- 処理　自機の動作状態を取得する。
- 戻り値　real 自機の状態番号。自機不在の場合は終了状態（STATE_END）。
- 注意　残機数は GetPlayerLife で確認する。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetPlayerState)

---

<a id="stgFunction-GetPlayerX"></a>

## GetPlayerX（引数：0）

- 書式　`GetPlayerX()`

**引数：** なし


- 処理　自機のX座標（px）を読み取る。
- 戻り値　real X座標（px）。自機がなければ0。
- 注意　0は正常時にも返り得る。
- 使用例　`GetPlayerX()`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetPlayerX)

---

<a id="stgFunction-GetPlayerY"></a>

## GetPlayerY（引数：0）

- 書式　`GetPlayerY()`

**引数：** なし


- 処理　自機のY座標（px）を読み取る。
- 戻り値　real Y座標（px）。自機がなければ0。
- 注意　0は正常時にも返り得る。
- 使用例　`GetPlayerY()`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetPlayerY)

---

<a id="stgFunction-IsPermitPlayerShot"></a>

## IsPermitPlayerShot（引数：0）

- 書式　`IsPermitPlayerShot()`

**引数：** なし


- 処理　自機のショット発射が許可されているか調べる。
- 戻り値　boolean 許可ならtrue。自機不在ならfalse。
- 注意　禁止フラグが立っていればfalse。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-IsPermitPlayerShot)

---

<a id="stgFunction-IsPermitPlayerSpell"></a>

## IsPermitPlayerSpell（引数：0）

- 書式　`IsPermitPlayerSpell()`

**引数：** なし


- 処理　自機のスペル発動が許可されているか調べる。
- 戻り値　boolean 許可ならtrue。自機不在ならfalse。
- 注意　禁止フラグに加え敵のラストスペル中もfalse。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-IsPermitPlayerSpell)

---

<a id="stgFunction-IsPlayerLastSpellWait"></a>

## IsPlayerLastSpellWait（引数：0）

- 書式　`IsPlayerLastSpellWait()`

**引数：** なし


- 処理　スペル発動可能かつ被弾状態か調べる。
- 戻り値　boolean 両条件を満たせばtrue。自機不在ならfalse。
- 注意　敵のラストスペル中は発動できない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-IsPlayerLastSpellWait)

---

<a id="stgFunction-IsPlayerSpellActive"></a>

## IsPlayerSpellActive（引数：0）

- 書式　`IsPlayerSpellActive()`

**引数：** なし


- 処理　自機に削除されていないスペル管理オブジェクトがあるか調べる。
- 戻り値　boolean 存在すればtrue。自機不在ならfalse。
- 注意　スペルの残数は参照しない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-IsPlayerSpellActive)

---

<a id="stgFunction-SetForbidPlayerShot"></a>

## SetForbidPlayerShot（引数：1）

- 書式　`SetForbidPlayerShot(forbid)`

**引数**

1. `forbid`（boolean）禁止するならtrue

- 処理　自機のショット発射禁止フラグを設定する。
- 戻り値　返却なし
- 注意　自機がないときは何もしない。falseでこの禁止を解除する。
- 使用例　`SetForbidPlayerShot(true)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-SetForbidPlayerShot)

---

<a id="stgFunction-SetForbidPlayerSpell"></a>

## SetForbidPlayerSpell（引数：1）

- 書式　`SetForbidPlayerSpell(forbid)`

**引数**

1. `forbid`（boolean）禁止するならtrue

- 処理　自機のスペル発動禁止フラグを設定する。
- 戻り値　返却なし
- 注意　自機がないときは何もしない。falseでこの禁止を解除する。
- 使用例　`SetForbidPlayerSpell(false)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-SetForbidPlayerSpell)

---

<a id="stgFunction-SetPlayerAutoItemCollectLine"></a>

## SetPlayerAutoItemCollectLine（引数：1）

- 書式　`SetPlayerAutoItemCollectLine(y)`

**引数**

1. `y`（real）一括回収ラインのY座標（px、整数）

- 処理　自機のY座標が指定値以下のときに上部回収を有効にする。
- 戻り値　返却なし
- 注意　自機がない場合や整数変換に失敗した場合は変更しない。負数でラインによる回収を無効にする。
- 使用例　`SetPlayerAutoItemCollectLine(100)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-SetPlayerAutoItemCollectLine)

---

<a id="stgFunction-SetPlayerClip"></a>

## SetPlayerClip（引数：4）

- 書式　`SetPlayerClip(left, top, right, bottom)`

**引数**

1. `left`（real）左端（px、整数）
2. `top`（real）上端（px、整数）
3. `right`（real）右端（px、整数）
4. `bottom`（real）下端（px、整数）

- 処理　自機の移動可能範囲を設定する。
- 戻り値　返却なし
- 注意　自機がない場合や整数変換に失敗した場合は変更しない。右端と下端には座標を渡す。
- 使用例　`SetPlayerClip(8, 8, 376, 440)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-SetPlayerClip)

---

<a id="stgFunction-SetPlayerDownStateFrame"></a>

## SetPlayerDownStateFrame（引数：1）

- 書式　`SetPlayerDownStateFrame(frames)`

**引数**

1. `frames`（real）撃墜状態の設定フレーム数（整数）

- 処理　自機の撃墜状態の設定フレーム数を上書きする。
- 戻り値　返却なし
- 注意　自機がない場合や整数変換に失敗した場合は変更しない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-SetPlayerDownStateFrame)

---

<a id="stgFunction-SetPlayerInvincibilityFrame"></a>

## SetPlayerInvincibilityFrame（引数：1）

- 書式　`SetPlayerInvincibilityFrame(frames)`

**引数**

1. `frames`（real）無敵時間の残りフレーム数（整数）

- 処理　自機の無敵時間の残りフレーム数を上書きする。
- 戻り値　返却なし
- 注意　自機がない場合や整数変換に失敗した場合は変更しない。
- 使用例　`SetPlayerInvincibilityFrame(120)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-SetPlayerInvincibilityFrame)

---

<a id="stgFunction-SetPlayerLife"></a>

## SetPlayerLife（引数：1）

- 書式　`SetPlayerLife(amount)`

**引数**

1. `amount`（real）残機数

- 処理　自機の残機数を上書きする。
- 戻り値　返却なし
- 注意　自機がないときは何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-SetPlayerLife)

---

<a id="stgFunction-SetPlayerPower"></a>

## SetPlayerPower（引数：1）

- 書式　`SetPlayerPower(amount)`

**引数**

1. `amount`（real）パワー

- 処理　自機のパワーを上書きする。
- 戻り値　返却なし
- 注意　自機がないときは何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-SetPlayerPower)

---

<a id="stgFunction-SetPlayerRebirthFrame"></a>

## SetPlayerRebirthFrame（引数：1）

- 書式　`SetPlayerRebirthFrame(frames)`

**引数**

1. `frames`（real）喰らいボムの受付フレーム数（整数）

- 処理　自機の喰らいボムの受付フレーム数を上書きする。初期値も同時に変更する。
- 戻り値　返却なし
- 注意　自機がない場合や整数変換に失敗した場合は変更しない。
- 使用例　`SetPlayerRebirthFrame(12)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-SetPlayerRebirthFrame)

---

<a id="stgFunction-SetPlayerRebirthLossFrame"></a>

## SetPlayerRebirthLossFrame（引数：1）

- 書式　`SetPlayerRebirthLossFrame(frames)`

**引数**

1. `frames`（real）減少フレーム数（整数）

- 処理　被弾中のスペル成功時に喰らいボム受付時間から引く量を設定する。
- 戻り値　返却なし
- 注意　自機がない場合や整数変換に失敗した場合は変更しない。減算結果は0以上になる。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-SetPlayerRebirthLossFrame)

---

<a id="stgFunction-SetPlayerSpeed"></a>

## SetPlayerSpeed（引数：2）

- 書式　`SetPlayerSpeed(fast, slow)`

**引数**

1. `fast`（real）高速時の速度（px/フレーム）
2. `slow`（real）低速時の速度（px/フレーム）

- 処理　自機の高速・低速移動の速度を設定する。
- 戻り値　返却なし
- 注意　自機がないときは何もしない。
- 使用例　`SetPlayerSpeed(5, 2)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-SetPlayerSpeed)

---

<a id="stgFunction-SetPlayerSpell"></a>

## SetPlayerSpell（引数：1）

- 書式　`SetPlayerSpell(amount)`

**引数**

1. `amount`（real）残りスペル数

- 処理　自機の残りスペル数を上書きする。
- 戻り値　返却なし
- 注意　自機がないときは何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-SetPlayerSpell)

---

