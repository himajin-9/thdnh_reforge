# 弾・レーザー関連

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`CreateCurveLaserA1`](#stgFunction-CreateCurveLaserA1)
- [`CreateLooseLaserA1`](#stgFunction-CreateLooseLaserA1)
- [`CreateShotA1`](#stgFunction-CreateShotA1)
- [`CreateShotA2`](#stgFunction-CreateShotA2)
- [`CreateShotB1`](#stgFunction-CreateShotB1)
- [`CreateShotB2`](#stgFunction-CreateShotB2)
- [`CreateShotOA1`](#stgFunction-CreateShotOA1)
- [`CreateShotOB1`](#stgFunction-CreateShotOB1)
- [`CreateStraightLaserA1`](#stgFunction-CreateStraightLaserA1)
- [`DeleteShotAll`](#stgFunction-DeleteShotAll)
- [`DeleteShotInCircle`](#stgFunction-DeleteShotInCircle)
- [`GetShotCount`](#stgFunction-GetShotCount)
- [`GetShotDataInfoA1`](#stgFunction-GetShotDataInfoA1)
- [`GetShotIdInCircleA1`](#stgFunction-GetShotIdInCircleA1)
- [`GetShotIdInCircleA2`](#stgFunction-GetShotIdInCircleA2)
- [`GetShotRenderPriorityI`](#stgFunction-GetShotRenderPriorityI)
- [`SetShotAutoDeleteClip`](#stgFunction-SetShotAutoDeleteClip)
- [`SetShotIntersectionCircle`](#stgFunction-SetShotIntersectionCircle)
- [`SetShotIntersectionLine`](#stgFunction-SetShotIntersectionLine)
- [`SetShotRenderPriorityI`](#stgFunction-SetShotRenderPriorityI)
- [`StartShotScript`](#stgFunction-StartShotScript)

<a id="stgFunction-CreateCurveLaserA1"></a>

## CreateCurveLaserA1（引数：8）

- 書式　`CreateCurveLaserA1(x, y, speed, angle, length, width, graphic, delay)`

**引数**

1. `x`（real）ステージ内のX座標（px）
2. `y`（real）ステージ内のY座標（px）
3. `speed`（real）速度（px/フレーム）
4. `angle`（real）進行方向（度。右が0、下が90）
5. `length`（real）長さ（px、整数）
6. `width`（real）描画幅（px、整数）
7. `graphic`（real）弾画像ID（32ビット整数）
8. `delay`（real）遅延フレーム数（32ビット整数）

- 処理　軌跡が曲がるのレーザーを生成して弾管理に登録する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　自機スクリプトでは自機弾、それ以外では敵弾になる。
- 使用例　`CreateCurveLaserA1(192, 64, 4, 90, 128, 12, graphic, 0)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-CreateCurveLaserA1)

---

<a id="stgFunction-CreateLooseLaserA1"></a>

## CreateLooseLaserA1（引数：8）

- 書式　`CreateLooseLaserA1(x, y, speed, angle, length, width, graphic, delay)`

**引数**

1. `x`（real）ステージ内のX座標（px）
2. `y`（real）ステージ内のY座標（px）
3. `speed`（real）速度（px/フレーム）
4. `angle`（real）進行方向（度。右が0、下が90）
5. `length`（real）長さ（px、整数）
6. `width`（real）描画幅（px、整数）
7. `graphic`（real）弾画像ID（32ビット整数）
8. `delay`（real）遅延フレーム数（32ビット整数）

- 処理　移動する直線状のレーザーを生成して弾管理に登録する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　自機スクリプトでは自機弾、それ以外では敵弾になる。
- 使用例　`CreateLooseLaserA1(192, 64, 4, 90, 128, 12, graphic, 0)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-CreateLooseLaserA1)

---

<a id="stgFunction-CreateShotA1"></a>

## CreateShotA1（引数：6）

- 書式　`CreateShotA1(x, y, speed, angle, graphic, delay)`

**引数**

1. `x`（real）ステージ内のX座標（px）
2. `y`（real）ステージ内のY座標（px）
3. `speed`（real）速度（px/フレーム）
4. `angle`（real）進行方向（度。右が0、下が90）
5. `graphic`（real）弾画像ID（32ビット整数）
6. `delay`（real）遅延フレーム数（32ビット整数）

- 処理　指定位置から速度と角度を指定して通常弾を生成する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　自機スクリプトでは自機弾、それ以外では敵弾になる。
- 使用例　`CreateShotA1(192, 64, 3, 90, graphic, 0)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-CreateShotA1)

---

<a id="stgFunction-CreateShotA2"></a>

## CreateShotA2（引数：8）

- 書式　`CreateShotA2(x, y, speed, angle, accel, limit, graphic, delay)`

**引数**

1. `x`（real）ステージ内のX座標（px）
2. `y`（real）ステージ内のY座標（px）
3. `speed`（real）速度（px/フレーム）
4. `angle`（real）進行方向（度。右が0、下が90）
5. `accel`（real）加速度（px/フレーム²）
6. `limit`（real）正加速時の上限、負加速時の下限（px/フレーム）
7. `graphic`（real）弾画像ID（32ビット整数）
8. `delay`（real）遅延フレーム数（32ビット整数）

- 処理　指定位置から速度と角度を指定して通常弾を生成する。加速度と速度制限も設定する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　自機スクリプトでは自機弾、それ以外では敵弾になる。
- 使用例　`CreateShotA2(192, 64, 3, 90, 0.1, 6, graphic, 0)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-CreateShotA2)

---

<a id="stgFunction-CreateShotB1"></a>

## CreateShotB1（引数：6）

- 書式　`CreateShotB1(x, y, vx, vy, graphic, delay)`

**引数**

1. `x`（real）ステージ内のX座標（px）
2. `y`（real）ステージ内のY座標（px）
3. `vx`（real）X方向の速度（px/フレーム）
4. `vy`（real）Y方向の速度（px/フレーム）
5. `graphic`（real）弾画像ID（32ビット整数）
6. `delay`（real）遅延フレーム数（32ビット整数）

- 処理　指定位置からX・Y方向の速度を指定して通常弾を生成する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　自機スクリプトでは自機弾、それ以外では敵弾になる。
- 使用例　`CreateShotB1(192, 64, 0, 3, graphic, 0)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-CreateShotB1)

---

<a id="stgFunction-CreateShotB2"></a>

## CreateShotB2（引数：10）

- 書式　`CreateShotB2(x, y, vx, vy, ax, ay, limitX, limitY, graphic, delay)`

**引数**

1. `x`（real）ステージ内のX座標（px）
2. `y`（real）ステージ内のY座標（px）
3. `vx`（real）X方向の速度（px/フレーム）
4. `vy`（real）Y方向の速度（px/フレーム）
5. `ax`（real）X方向の加速度（px/フレーム²）
6. `ay`（real）Y方向の加速度（px/フレーム²）
7. `limitX`（real）X速度の制限値（px/フレーム）
8. `limitY`（real）Y速度の制限値（px/フレーム）
9. `graphic`（real）弾画像ID（32ビット整数）
10. `delay`（real）遅延フレーム数（32ビット整数）

- 処理　指定位置からX・Y方向の速度を指定して通常弾を生成する。加速度と速度制限も設定する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　自機スクリプトでは自機弾、それ以外では敵弾になる。
- 使用例　`CreateShotB2(192, 64, 0, 3, 0, 0.1, 0, 6, graphic, 0)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-CreateShotB2)

---

<a id="stgFunction-CreateShotOA1"></a>

## CreateShotOA1（引数：5）

- 書式　`CreateShotOA1(origin, speed, angle, graphic, delay)`

**引数**

1. `origin`（real）発射元の描画オブジェクトID
2. `speed`（real）速度（px/フレーム）
3. `angle`（real）進行方向（度。右が0、下が90）
4. `graphic`（real）弾画像ID（32ビット整数）
5. `delay`（real）遅延フレーム数（32ビット整数）

- 処理　発射元の現在位置から速度と角度を指定して通常弾を生成する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　自機スクリプトでは自機弾、それ以外では敵弾になる。発射元が無効なら−1。生成後は追従しない。
- 使用例　`CreateShotOA1(origin, 3, 90, graphic, 0)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-CreateShotOA1)

---

<a id="stgFunction-CreateShotOB1"></a>

## CreateShotOB1（引数：5）

- 書式　`CreateShotOB1(origin, vx, vy, graphic, delay)`

**引数**

1. `origin`（real）発射元の描画オブジェクトID
2. `vx`（real）X方向の速度（px/フレーム）
3. `vy`（real）Y方向の速度（px/フレーム）
4. `graphic`（real）弾画像ID（32ビット整数）
5. `delay`（real）遅延フレーム数（32ビット整数）

- 処理　発射元の現在位置からX・Y方向の速度を指定して通常弾を生成する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　自機スクリプトでは自機弾、それ以外では敵弾になる。発射元が無効なら−1。生成後は追従しない。
- 使用例　`CreateShotOB1(origin, 0, 3, graphic, 0)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-CreateShotOB1)

---

<a id="stgFunction-CreateStraightLaserA1"></a>

## CreateStraightLaserA1（引数：8）

- 書式　`CreateStraightLaserA1(x, y, angle, length, width, duration, graphic, delay)`

**引数**

1. `x`（real）ステージ内のX座標（px）
2. `y`（real）ステージ内のY座標（px）
3. `angle`（real）レーザーの向き（度）
4. `length`（real）長さ（px、整数）
5. `width`（real）描画幅（px、整数）
6. `duration`（real）削除までのフレーム数（整数）
7. `graphic`（real）弾画像ID（32ビット整数）
8. `delay`（real）遅延フレーム数（32ビット整数）

- 処理　射出元から伸びる直線状のレーザーを生成して弾管理に登録する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　自機スクリプトでは自機弾、それ以外では敵弾になる。
- 使用例　`CreateStraightLaserA1(192, 64, 90, 256, 12, 60, graphic, 0)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-CreateStraightLaserA1)

---

<a id="stgFunction-DeleteShotAll"></a>

## DeleteShotAll（引数：2）

- 書式　`DeleteShotAll(kind, mode)`

**引数**

1. `kind`（real）TYPE_ALL、TYPE_SHOT、TYPE_CHILD
2. `mode`（real）TYPE_IMMEDIATE（即時）、TYPE_FADE（フェード）、TYPE_ITEM（アイテム化）

- 処理　原点から半径65536px以内の敵弾に指定の削除処理を行う。
- 戻り値　返却なし
- 注意　TYPE_SHOT はスペル耐性弾を除外する。TYPE_CHILD は実装上 TYPE_ALL と同じ。
- 使用例　`DeleteShotAll(TYPE_SHOT, TYPE_FADE)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-DeleteShotAll)

---

<a id="stgFunction-DeleteShotInCircle"></a>

## DeleteShotInCircle（引数：5）

- 書式　`DeleteShotInCircle(kind, mode, x, y, radius)`

**引数**

1. `kind`（real）TYPE_ALL、TYPE_SHOT、TYPE_CHILD
2. `mode`（real）TYPE_IMMEDIATE（即時）、TYPE_FADE（フェード）、TYPE_ITEM（アイテム化）
3. `x`（real）中心X（px、整数）
4. `y`（real）中心Y（px、整数）
5. `radius`（real）半径（px）

- 処理　弾の位置が円内または円周上にある敵弾に削除処理を行う。
- 戻り値　返却なし
- 注意　TYPE_SHOT はスペル耐性弾を除外する。TYPE_CHILD は実装上 TYPE_ALL と同じ。
- 使用例　`DeleteShotInCircle(TYPE_ALL, TYPE_ITEM, 192, 224, 64)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-DeleteShotInCircle)

---

<a id="stgFunction-GetShotCount"></a>

## GetShotCount（引数：1）

- 書式　`GetShotCount(target)`

**引数**

1. `target`（real）TARGET_ALL、TARGET_PLAYER、TARGET_ENEMY のいずれか

- 処理　弾管理リスト内で指定した所有者の未削除弾を数える。
- 戻り値　real 弾数。整数変換失敗時は0。
- 注意　一覧から除かれる前の非アクティブ弾を含む。未定義の整数は全所有者扱い。
- 使用例　`GetShotCount(TARGET_ENEMY)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetShotCount)

---

<a id="stgFunction-GetShotDataInfoA1"></a>

## GetShotDataInfoA1（引数：3）

- 書式　`GetShotDataInfoA1(graphic, target, info)`

**引数**

1. `graphic`（real）弾画像ID（32ビット整数）
2. `target`（real）TARGET_PLAYER なら自機弾、それ以外は敵弾
3. `info`（real）取得項目を示す INFO 定数

- 処理　登録済みの弾定義を参照する。
- 戻り値　INFO_RECT は先頭矩形の左・上・右・下、INFO_DELAY_COLOR は遅延色のRGBのreal配列。INFO_BLEND は合成方式、INFO_COLLISION は先頭判定半径（なければ0）のreal値。INFO_COLLISION_LIST は半径・X・Yのreal配列の一覧。
- 注意　整数変換失敗や存在しない弾定義はエラー。未知の項目は値なし。
- 使用例　`GetShotDataInfoA1(graphic, TARGET_ENEMY, INFO_RECT)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetShotDataInfoA1)

---

<a id="stgFunction-GetShotIdInCircleA1"></a>

## GetShotIdInCircleA1（引数：3）

- 書式　`GetShotIdInCircleA1(x, y, radius)`

**引数**

1. `x`（real）中心X（px、整数）
2. `y`（real）中心Y（px、整数）
3. `radius`（real）半径（px、整数）

- 処理　弾の位置が円内または円周上にある未削除弾を探す。
- 戻り値　real配列 弾のID一覧。整数変換失敗時は空配列。
- 注意　自機スクリプトなら敵弾、それ以外では自機弾を検索する。
- 使用例　`GetShotIdInCircleA1(192, 224, 64)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetShotIdInCircleA1)

---

<a id="stgFunction-GetShotIdInCircleA2"></a>

## GetShotIdInCircleA2（引数：4）

- 書式　`GetShotIdInCircleA2(x, y, radius, target)`

**引数**

1. `x`（real）中心X（px、整数）
2. `y`（real）中心Y（px、整数）
3. `radius`（real）半径（px、整数）
4. `target`（real）TARGET_ALL、TARGET_PLAYER、TARGET_ENEMY のいずれか

- 処理　弾の位置が円内または円周上にある未削除弾を探す。
- 戻り値　real配列 弾のID一覧。整数変換失敗時は空配列。
- 注意　対象に未定義の整数を渡すと全所有者を検索する。
- 使用例　`GetShotIdInCircleA2(192, 224, 64, TARGET_ENEMY)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetShotIdInCircleA2)

---

<a id="stgFunction-GetShotRenderPriorityI"></a>

## GetShotRenderPriorityI（引数：0）

- 書式　`GetShotRenderPriorityI()`

**引数：** なし


- 処理　弾の描画優先度を取得する。
- 戻り値　real 優先度の番号。
- 注意　ステージ情報の設定値を返す。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetShotRenderPriorityI)

---

<a id="stgFunction-SetShotAutoDeleteClip"></a>

## SetShotAutoDeleteClip（引数：4）

- 書式　`SetShotAutoDeleteClip(left, top, right, bottom)`

**引数**

1. `left`（real）左の余白（px、整数）
2. `top`（real）上の余白（px、整数）
3. `right`（real）右の余白（px、整数）
4. `bottom`（real）下の余白（px、整数）

- 処理　ステージ枠を基準に弾の自動削除範囲を設定する。左と上は符号を反転し、右と下は幅と高さに加算する。
- 戻り値　返却なし
- 注意　整数変換できなければ何もしない。左と上には−2147483648を指定できない。
- 使用例　`SetShotAutoDeleteClip(32, 32, 32, 32)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-SetShotAutoDeleteClip)

---

<a id="stgFunction-SetShotIntersectionCircle"></a>

## SetShotIntersectionCircle（引数：3）

- 書式　`SetShotIntersectionCircle(x, y, radius)`

**引数**

1. `x`（real）中心X（px、整数）
2. `y`（real）中心Y（px、整数）
3. `radius`（real）半径（px、整数）

- 処理　個別の弾に結び付けず、円の当たり判定を登録する。
- 戻り値　返却なし
- 注意　整数変換できなければ何もしない。自機スクリプトでは自機弾、それ以外では敵弾になる。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-SetShotIntersectionCircle)

---

<a id="stgFunction-SetShotIntersectionLine"></a>

## SetShotIntersectionLine（引数：5）

- 書式　`SetShotIntersectionLine(x1, y1, x2, y2, width)`

**引数**

1. `x1`（real）始点X（px、整数）
2. `y1`（real）始点Y（px、整数）
3. `x2`（real）終点X（px、整数）
4. `y2`（real）終点Y（px、整数）
5. `width`（real）判定幅（px、整数）

- 処理　個別の弾に結び付けず、線分の当たり判定を登録する。
- 戻り値　返却なし
- 注意　整数変換できなければ何もしない。自機スクリプトでは自機弾、それ以外では敵弾になる。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-SetShotIntersectionLine)

---

<a id="stgFunction-SetShotRenderPriorityI"></a>

## SetShotRenderPriorityI（引数：1）

- 書式　`SetShotRenderPriorityI(priority)`

**引数**

1. `priority`（real）描画優先度（0始まりの整数）

- 処理　弾の描画優先度を指定する。
- 戻り値　返却なし
- 注意　負数または描画区分数以上は無視する。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-SetShotRenderPriorityI)

---

<a id="stgFunction-StartShotScript"></a>

## StartShotScript（引数：1）

- 書式　`StartShotScript(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　弾スクリプトを読み込んで開始し、IDを管理側に記録する。
- 戻り値　返却なし
- 注意　既に開始済みならエラー。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-StartShotScript)

---

