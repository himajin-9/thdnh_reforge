# ステージ（181件）

[関数索引](functions.md)

<a id="stgFunction-CancelCollectItems"></a>

## CancelCollectItems

- 書式　`CancelCollectItems()`
- 処理　アイテム管理の更新で自機への移動を解除するよう要求する。
- 戻り値　返却なし
- 注意　回収要求より優先し、更新終了時に解除要求も消える。

<a id="stgFunction-CloseStgScene"></a>

## CloseStgScene

- 書式　`CloseStgScene()`
- 処理　現在のステージ情報に終了フラグを立てる。
- 戻り値　返却なし
- 注意　呼び出し位置で処理を即座に中断する命令ではない。
- 使用例　`CloseStgScene()`

<a id="stgFunction-CollectAllItems"></a>

## CollectAllItems

- 書式　`CollectAllItems()`
- 処理　すべてのアイテムを自機へ引き寄せるよう要求する。
- 戻り値　返却なし
- 注意　自機が通常状態で自動移動を許可したアイテムが対象。要求はアイテム管理の更新終了時に消える。

<a id="stgFunction-CollectItemsByType"></a>

## CollectItemsByType

- 書式　`CollectItemsByType(kind)`
- `kind`（real）アイテム種別（整数）
- 処理　指定種別のアイテムを自機へ引き寄せるよう要求する。
- 戻り値　返却なし
- 注意　自機が通常状態で自動移動を許可したアイテムが対象。要求はアイテム管理の更新終了時に消える。

<a id="stgFunction-CollectItemsInCircle"></a>

## CollectItemsInCircle

- 書式　`CollectItemsInCircle(x, y, radius)`
- `x`（real）中心X（px、整数）
- `y`（real）中心Y（px、整数）
- `radius`（real）半径（px、整数）
- 処理　円内と円周上のアイテムを自機へ引き寄せるよう要求する。
- 戻り値　返却なし
- 注意　自機が通常状態で自動移動を許可したアイテムが対象。要求はアイテム管理の更新終了時に消える。
- 使用例　`CollectItemsInCircle(192, 224, 48)`

<a id="stgFunction-CreateCurveLaserA1"></a>

## CreateCurveLaserA1

- 書式　`CreateCurveLaserA1(x, y, speed, angle, length, width, graphic, delay)`
- `x`（real）ステージ内のX座標（px）
- `y`（real）ステージ内のY座標（px）
- `speed`（real）速度（px/フレーム）
- `angle`（real）進行方向（度。右が0、下が90）
- `length`（real）長さ（px、整数）
- `width`（real）描画幅（px、整数）
- `graphic`（real）弾画像ID（32ビット整数）
- `delay`（real）遅延フレーム数（32ビット整数）
- 処理　軌跡が曲がるのレーザーを生成して弾管理に登録する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　自機スクリプトでは自機弾、それ以外では敵弾になる。
- 使用例　`CreateCurveLaserA1(192, 64, 4, 90, 128, 12, graphic, 0)`

<a id="stgFunction-CreateItemA1"></a>

## CreateItemA1

- 書式　`CreateItemA1(kind, x, y, score)`
- `kind`（real）アイテム種別（整数）
- `x`（real）中心X（px、整数）
- `y`（real）中心Y（px、整数）
- `score`（real）得点（符号付き64ビット整数に制限）
- 処理　指定種別のアイテムを生成して得点を設定し、生成位置の128px上を移動目標にする。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　未対応の種別なら−1。Y座標が−2147483520未満なら−1。
- 使用例　`CreateItemA1(ITEM_POINT, 192, 120, 100)`

<a id="stgFunction-CreateItemA2"></a>

## CreateItemA2

- 書式　`CreateItemA2(kind, x, y, toX, toY, score)`
- `kind`（real）アイテム種別（整数）
- `x`（real）中心X（px、整数）
- `y`（real）中心Y（px、整数）
- `toX`（real）目標X座標（px、整数）
- `toY`（real）目標Y座標（px、整数）
- `score`（real）得点（符号付き64ビット整数に制限）
- 処理　指定種別のアイテムを生成して得点を設定し、指定座標を移動目標にする。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　未対応の種別なら−1。目標は絶対座標。
- 使用例　`CreateItemA2(ITEM_POWER, 192, 120, 192, 40, 100)`

<a id="stgFunction-CreateItemScore"></a>

## CreateItemScore

- 書式　`CreateItemScore(score, x, y)`
- `score`（real）得点（符号付き64ビット整数に制限）
- `x`（real）中心X（px、整数）
- `y`（real）中心Y（px、整数）
- 処理　指定した位置に得点表示用のアイテムを生成する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　表示は徐々に薄くなり自動削除される。
- 使用例　`CreateItemScore(1000, 192, 120)`

<a id="stgFunction-CreateItemU1"></a>

## CreateItemU1

- 書式　`CreateItemU1(image, x, y, score)`
- `image`（real）ユーザーアイテムの画像ID（整数）
- `x`（real）中心X（px、整数）
- `y`（real）中心Y（px、整数）
- `score`（real）得点（符号付き64ビット整数に制限）
- 処理　ユーザーアイテムを生成して得点を設定し、生成位置の128px上を移動目標にする。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　種別は ITEM_USER。Y座標が−2147483520未満なら−1。
- 使用例　`CreateItemU1(image, 192, 120, 100)`

<a id="stgFunction-CreateItemU2"></a>

## CreateItemU2

- 書式　`CreateItemU2(image, x, y, toX, toY, score)`
- `image`（real）ユーザーアイテムの画像ID（整数）
- `x`（real）中心X（px、整数）
- `y`（real）中心Y（px、整数）
- `toX`（real）目標X座標（px、整数）
- `toY`（real）目標Y座標（px、整数）
- `score`（real）得点（符号付き64ビット整数に制限）
- 処理　ユーザーアイテムを生成して得点を設定し、指定座標を移動目標にする。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　種別は ITEM_USER。目標は絶対座標。
- 使用例　`CreateItemU2(image, 192, 120, 220, 48, 100)`

<a id="stgFunction-CreateLooseLaserA1"></a>

## CreateLooseLaserA1

- 書式　`CreateLooseLaserA1(x, y, speed, angle, length, width, graphic, delay)`
- `x`（real）ステージ内のX座標（px）
- `y`（real）ステージ内のY座標（px）
- `speed`（real）速度（px/フレーム）
- `angle`（real）進行方向（度。右が0、下が90）
- `length`（real）長さ（px、整数）
- `width`（real）描画幅（px、整数）
- `graphic`（real）弾画像ID（32ビット整数）
- `delay`（real）遅延フレーム数（32ビット整数）
- 処理　移動する直線状のレーザーを生成して弾管理に登録する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　自機スクリプトでは自機弾、それ以外では敵弾になる。
- 使用例　`CreateLooseLaserA1(192, 64, 4, 90, 128, 12, graphic, 0)`

<a id="stgFunction-CreateShotA1"></a>

## CreateShotA1

- 書式　`CreateShotA1(x, y, speed, angle, graphic, delay)`
- `x`（real）ステージ内のX座標（px）
- `y`（real）ステージ内のY座標（px）
- `speed`（real）速度（px/フレーム）
- `angle`（real）進行方向（度。右が0、下が90）
- `graphic`（real）弾画像ID（32ビット整数）
- `delay`（real）遅延フレーム数（32ビット整数）
- 処理　指定位置から速度と角度を指定して通常弾を生成する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　自機スクリプトでは自機弾、それ以外では敵弾になる。
- 使用例　`CreateShotA1(192, 64, 3, 90, graphic, 0)`

<a id="stgFunction-CreateShotA2"></a>

## CreateShotA2

- 書式　`CreateShotA2(x, y, speed, angle, accel, limit, graphic, delay)`
- `x`（real）ステージ内のX座標（px）
- `y`（real）ステージ内のY座標（px）
- `speed`（real）速度（px/フレーム）
- `angle`（real）進行方向（度。右が0、下が90）
- `accel`（real）加速度（px/フレーム²）
- `limit`（real）正加速時の上限、負加速時の下限（px/フレーム）
- `graphic`（real）弾画像ID（32ビット整数）
- `delay`（real）遅延フレーム数（32ビット整数）
- 処理　指定位置から速度と角度を指定して通常弾を生成する。加速度と速度制限も設定する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　自機スクリプトでは自機弾、それ以外では敵弾になる。
- 使用例　`CreateShotA2(192, 64, 3, 90, 0.1, 6, graphic, 0)`

<a id="stgFunction-CreateShotB1"></a>

## CreateShotB1

- 書式　`CreateShotB1(x, y, vx, vy, graphic, delay)`
- `x`（real）ステージ内のX座標（px）
- `y`（real）ステージ内のY座標（px）
- `vx`（real）X方向の速度（px/フレーム）
- `vy`（real）Y方向の速度（px/フレーム）
- `graphic`（real）弾画像ID（32ビット整数）
- `delay`（real）遅延フレーム数（32ビット整数）
- 処理　指定位置からX・Y方向の速度を指定して通常弾を生成する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　自機スクリプトでは自機弾、それ以外では敵弾になる。
- 使用例　`CreateShotB1(192, 64, 0, 3, graphic, 0)`

<a id="stgFunction-CreateShotB2"></a>

## CreateShotB2

- 書式　`CreateShotB2(x, y, vx, vy, ax, ay, limitX, limitY, graphic, delay)`
- `x`（real）ステージ内のX座標（px）
- `y`（real）ステージ内のY座標（px）
- `vx`（real）X方向の速度（px/フレーム）
- `vy`（real）Y方向の速度（px/フレーム）
- `ax`（real）X方向の加速度（px/フレーム²）
- `ay`（real）Y方向の加速度（px/フレーム²）
- `limitX`（real）X速度の制限値（px/フレーム）
- `limitY`（real）Y速度の制限値（px/フレーム）
- `graphic`（real）弾画像ID（32ビット整数）
- `delay`（real）遅延フレーム数（32ビット整数）
- 処理　指定位置からX・Y方向の速度を指定して通常弾を生成する。加速度と速度制限も設定する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　自機スクリプトでは自機弾、それ以外では敵弾になる。
- 使用例　`CreateShotB2(192, 64, 0, 3, 0, 0.1, 0, 6, graphic, 0)`

<a id="stgFunction-CreateShotOA1"></a>

## CreateShotOA1

- 書式　`CreateShotOA1(origin, speed, angle, graphic, delay)`
- `origin`（real）発射元の描画オブジェクトID
- `speed`（real）速度（px/フレーム）
- `angle`（real）進行方向（度。右が0、下が90）
- `graphic`（real）弾画像ID（32ビット整数）
- `delay`（real）遅延フレーム数（32ビット整数）
- 処理　発射元の現在位置から速度と角度を指定して通常弾を生成する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　自機スクリプトでは自機弾、それ以外では敵弾になる。発射元が無効なら−1。生成後は追従しない。
- 使用例　`CreateShotOA1(origin, 3, 90, graphic, 0)`

<a id="stgFunction-CreateShotOB1"></a>

## CreateShotOB1

- 書式　`CreateShotOB1(origin, vx, vy, graphic, delay)`
- `origin`（real）発射元の描画オブジェクトID
- `vx`（real）X方向の速度（px/フレーム）
- `vy`（real）Y方向の速度（px/フレーム）
- `graphic`（real）弾画像ID（32ビット整数）
- `delay`（real）遅延フレーム数（32ビット整数）
- 処理　発射元の現在位置からX・Y方向の速度を指定して通常弾を生成する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　自機スクリプトでは自機弾、それ以外では敵弾になる。発射元が無効なら−1。生成後は追従しない。
- 使用例　`CreateShotOB1(origin, 0, 3, graphic, 0)`

<a id="stgFunction-CreateStraightLaserA1"></a>

## CreateStraightLaserA1

- 書式　`CreateStraightLaserA1(x, y, angle, length, width, duration, graphic, delay)`
- `x`（real）ステージ内のX座標（px）
- `y`（real）ステージ内のY座標（px）
- `angle`（real）レーザーの向き（度）
- `length`（real）長さ（px、整数）
- `width`（real）描画幅（px、整数）
- `duration`（real）削除までのフレーム数（整数）
- `graphic`（real）弾画像ID（32ビット整数）
- `delay`（real）遅延フレーム数（32ビット整数）
- 処理　射出元から伸びる直線状のレーザーを生成して弾管理に登録する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　自機スクリプトでは自機弾、それ以外では敵弾になる。
- 使用例　`CreateStraightLaserA1(192, 64, 90, 256, 12, 60, graphic, 0)`

<a id="stgFunction-DeleteShotAll"></a>

## DeleteShotAll

- 書式　`DeleteShotAll(kind, mode)`
- `kind`（real）TYPE_ALL、TYPE_SHOT、TYPE_CHILD
- `mode`（real）TYPE_IMMEDIATE（即時）、TYPE_FADE（フェード）、TYPE_ITEM（アイテム化）
- 処理　原点から半径65536px以内の敵弾に指定の削除処理を行う。
- 戻り値　返却なし
- 注意　TYPE_SHOT はスペル耐性弾を除外する。TYPE_CHILD は実装上 TYPE_ALL と同じ。
- 使用例　`DeleteShotAll(TYPE_SHOT, TYPE_FADE)`

<a id="stgFunction-DeleteShotInCircle"></a>

## DeleteShotInCircle

- 書式　`DeleteShotInCircle(kind, mode, x, y, radius)`
- `kind`（real）TYPE_ALL、TYPE_SHOT、TYPE_CHILD
- `mode`（real）TYPE_IMMEDIATE（即時）、TYPE_FADE（フェード）、TYPE_ITEM（アイテム化）
- `x`（real）中心X（px、整数）
- `y`（real）中心Y（px、整数）
- `radius`（real）半径（px）
- 処理　弾の位置が円内または円周上にある敵弾に削除処理を行う。
- 戻り値　返却なし
- 注意　TYPE_SHOT はスペル耐性弾を除外する。TYPE_CHILD は実装上 TYPE_ALL と同じ。
- 使用例　`DeleteShotInCircle(TYPE_ALL, TYPE_ITEM, 192, 224, 64)`

<a id="stgFunction-GetAllEnemyID"></a>

## GetAllEnemyID

- 書式　`GetAllEnemyID()`
- 処理　敵管理リストから削除済みの敵を除いて列挙する。
- 戻り値　real配列 敵ID一覧。該当なしなら空配列。
- 注意　当たり判定の有無は問わない。
- 使用例　`GetAllEnemyID()`

<a id="stgFunction-GetAllEnemyIntersectionPosition"></a>

## GetAllEnemyIntersectionPosition

- 書式　`GetAllEnemyIntersectionPosition()`
- 処理　敵の登録済み判定点を登録リスト順に列挙する。
- 戻り値　real二次元配列 各点は [X, Y]（px）。該当なしなら空配列。
- 注意　敵の原点とは異なる場合がある。
- 使用例　`GetAllEnemyIntersectionPosition()`

<a id="stgFunction-GetAngleToPlayer"></a>

## GetAngleToPlayer

- 書式　`GetAngleToPlayer(id)`
- `id`（real）描画オブジェクトID
- 処理　対象の描画位置から自機位置への方向を求める。
- 戻り値　real −180～180度。自機または対象がない場合は−1。
- 注意　右が0度、下が90度。−1度は実際の方向とも重なる。
- 使用例　`GetAngleToPlayer(id)`

<a id="stgFunction-GetCameraFocusPermitPriorityI"></a>

## GetCameraFocusPermitPriorityI

- 書式　`GetCameraFocusPermitPriorityI()`
- 処理　カメラのフォーカス制御を切り替える描画優先度を調べる。
- 戻り値　real 優先度の番号。
- 注意　現在のステージ情報を参照する。

<a id="stgFunction-GetEnemyBossObjectID"></a>

## GetEnemyBossObjectID

- 書式　`GetEnemyBossObjectID()`
- 処理　ボスシーンの進行中データから削除済みを除いて敵を列挙する。
- 戻り値　real配列 ボスの敵ID一覧。シーンや進行中データがなければ空配列。
- 注意　ボスが1体でも配列になる。
- 使用例　`GetEnemyBossObjectID()`

<a id="stgFunction-GetEnemyBossSceneObjectID"></a>

## GetEnemyBossSceneObjectID

- 書式　`GetEnemyBossSceneObjectID()`
- 処理　敵管理側のボスシーンを参照する。
- 戻り値　real ボスシーンID。未登録または削除済みなら−1。
- 注意　個々のボスIDは GetEnemyBossObjectID で得る。
- 使用例　`GetEnemyBossSceneObjectID()`

<a id="stgFunction-GetEnemyIntersectionPosition"></a>

## GetEnemyIntersectionPosition

- 書式　`GetEnemyIntersectionPosition(x, y, count)`
- `x`（real）中心X（px、整数）
- `y`（real）中心Y（px、整数）
- `count`（real）最大取得件数（整数）
- 処理　指定点に近い順に登録済みの敵判定点を最大件数まで抽出する。
- 戻り値　real二次元配列 各点は [X, Y]（px）。該当なしなら空配列。
- 注意　引数は32ビット整数に制限する。件数が0以下なら空配列。等距離では登録順を優先する。
- 使用例　`GetEnemyIntersectionPosition(192, 224, 3)`

<a id="stgFunction-GetEnemyIntersectionPositionByIdA1"></a>

## GetEnemyIntersectionPositionByIdA1

- 書式　`GetEnemyIntersectionPositionByIdA1(id)`
- `id`（real）敵オブジェクトID
- 処理　指定した敵の判定点を敵の位置に近い順に取得する。
- 戻り値　real二次元配列 各点は [X, Y]（px）。該当なしなら空配列。
- 注意　敵が無効なら空配列。比較の基準座標は整数化し、等距離では最後に登録された点だけを残す。
- 使用例　`GetEnemyIntersectionPositionByIdA1(id)`

<a id="stgFunction-GetEnemyIntersectionPositionByIdA2"></a>

## GetEnemyIntersectionPositionByIdA2

- 書式　`GetEnemyIntersectionPositionByIdA2(id, x, y)`
- `id`（real）敵オブジェクトID
- `x`（real）中心X（px、整数）
- `y`（real）中心Y（px、整数）
- 処理　指定した敵の判定点を指定座標に近い順に取得する。
- 戻り値　real二次元配列 各点は [X, Y]（px）。該当なしなら空配列。
- 注意　敵が無効なら空配列。比較の基準座標は整数化し、等距離では最後に登録された点だけを残す。
- 使用例　`GetEnemyIntersectionPositionByIdA2(id, 192, 224)`

<a id="stgFunction-GetIntersectionRegistedEnemyID"></a>

## GetIntersectionRegistedEnemyID

- 書式　`GetIntersectionRegistedEnemyID()`
- 処理　敵の登録済み判定点ごとに所有する敵のIDを列挙する。
- 戻り値　real配列 敵ID一覧。点がなければ空配列。
- 注意　同じ敵のIDが複数回現れ得る。

<a id="stgFunction-GetItemRenderPriorityI"></a>

## GetItemRenderPriorityI

- 書式　`GetItemRenderPriorityI()`
- 処理　アイテムの描画優先度を取得する。
- 戻り値　real 優先度の番号。
- 注意　ステージ情報の設定値を返す。

<a id="stgFunction-GetMainStgScriptDirectory"></a>

## GetMainStgScriptDirectory

- 書式　`GetMainStgScriptDirectory()`
- 処理　ステージ情報のメインスクリプトパスを正規化して格納ディレクトリを取得する。
- 戻り値　string ステージのメインスクリプトの格納ディレクトリ。
- 注意　実行中の子スクリプトの位置には依存しない。

<a id="stgFunction-GetMainStgScriptPath"></a>

## GetMainStgScriptPath

- 書式　`GetMainStgScriptPath()`
- 処理　ステージ情報のメインスクリプトパスを正規化してファイルパスを取得する。
- 戻り値　string ステージのメインスクリプトのファイルパス。
- 注意　実行中の子スクリプトの位置には依存しない。

<a id="stgFunction-GetPlayerClip"></a>

## GetPlayerClip

- 書式　`GetPlayerClip()`
- 処理　自機の移動範囲を調べる。
- 戻り値　real配列 左、上、右、下の順（px）。
- 注意　自機を直接参照するため生成後に呼び出す。
- 使用例　`GetPlayerClip()`

<a id="stgFunction-GetPlayerDownStateFrame"></a>

## GetPlayerDownStateFrame

- 書式　`GetPlayerDownStateFrame()`
- 処理　自機の撃墜状態の設定フレーム数を読み取る。
- 戻り値　real 撃墜状態の設定フレーム数。自機がなければ0。
- 注意　0は正常時にも返り得る。
- 使用例　`GetPlayerDownStateFrame()`

<a id="stgFunction-GetPlayerInvincibilityFrame"></a>

## GetPlayerInvincibilityFrame

- 書式　`GetPlayerInvincibilityFrame()`
- 処理　自機の無敵時間の残りフレーム数を読み取る。
- 戻り値　real 無敵時間の残りフレーム数。自機がなければ0。
- 注意　0は正常時にも返り得る。
- 使用例　`GetPlayerInvincibilityFrame()`

<a id="stgFunction-GetPlayerLife"></a>

## GetPlayerLife

- 書式　`GetPlayerLife()`
- 処理　自機の残機数を読み取る。
- 戻り値　real 残機数。自機がなければ0。
- 注意　0は正常時にも返り得る。
- 使用例　`GetPlayerLife()`

<a id="stgFunction-GetPlayerObjectID"></a>

## GetPlayerObjectID

- 書式　`GetPlayerObjectID()`
- 処理　オブジェクト管理側の自機IDを読む。
- 戻り値　real 自機オブジェクトID。初期値は−1。
- 注意　スクリプトIDとは用途が異なる。
- 使用例　`GetPlayerObjectID()`

<a id="stgFunction-GetPlayerPower"></a>

## GetPlayerPower

- 書式　`GetPlayerPower()`
- 処理　自機のパワーを読み取る。
- 戻り値　real パワー。自機がなければ0。
- 注意　0は正常時にも返り得る。
- 使用例　`GetPlayerPower()`

<a id="stgFunction-GetPlayerRebirthFrame"></a>

## GetPlayerRebirthFrame

- 書式　`GetPlayerRebirthFrame()`
- 処理　自機の喰らいボムの受付フレーム数を読み取る。
- 戻り値　real 喰らいボムの受付フレーム数。自機がなければ0。
- 注意　0は正常時にも返り得る。
- 使用例　`GetPlayerRebirthFrame()`

<a id="stgFunction-GetPlayerRenderPriorityI"></a>

## GetPlayerRenderPriorityI

- 書式　`GetPlayerRenderPriorityI()`
- 処理　自機の描画優先度に描画区分数から1を引いた値を掛ける。
- 戻り値　real 描画優先度。自機を取得できなければ30。
- 注意　整数への丸め処理はない。

<a id="stgFunction-GetPlayerScriptID"></a>

## GetPlayerScriptID

- 書式　`GetPlayerScriptID()`
- 処理　自機用スクリプト管理側からIDを取得する。
- 戻り値　real 自機スクリプトID。初期値は−1。
- 注意　オブジェクトを操作する場合は GetPlayerObjectID を使う。
- 使用例　`GetPlayerScriptID()`

<a id="stgFunction-GetPlayerSpeed"></a>

## GetPlayerSpeed

- 書式　`GetPlayerSpeed()`
- 処理　自機の移動速度を調べる。
- 戻り値　real配列 高速、低速の順（px/フレーム）。
- 注意　自機を直接参照するため生成後に呼び出す。
- 使用例　`GetPlayerSpeed()`

<a id="stgFunction-GetPlayerSpell"></a>

## GetPlayerSpell

- 書式　`GetPlayerSpell()`
- 処理　自機のスペル残数を読み取る。
- 戻り値　real 残りスペル数。自機がなければ0。
- 注意　0は正常時にも返り得る。
- 使用例　`GetPlayerSpell()`

<a id="stgFunction-GetPlayerState"></a>

## GetPlayerState

- 書式　`GetPlayerState()`
- 処理　自機の動作状態を取得する。
- 戻り値　real 自機の状態番号。自機不在の場合は終了状態（STATE_END）。
- 注意　残機数は GetPlayerLife で確認する。

<a id="stgFunction-GetPlayerX"></a>

## GetPlayerX

- 書式　`GetPlayerX()`
- 処理　自機のX座標（px）を読み取る。
- 戻り値　real X座標（px）。自機がなければ0。
- 注意　0は正常時にも返り得る。
- 使用例　`GetPlayerX()`

<a id="stgFunction-GetPlayerY"></a>

## GetPlayerY

- 書式　`GetPlayerY()`
- 処理　自機のY座標（px）を読み取る。
- 戻り値　real Y座標（px）。自機がなければ0。
- 注意　0は正常時にも返り得る。
- 使用例　`GetPlayerY()`

<a id="stgFunction-GetReplayFps"></a>

## GetReplayFps

- 書式　`GetReplayFps()`
- 処理　リプレイ再生位置に対応する60フレーム単位の記録を読む。
- 戻り値　real 記録されたFPSの整数部。通常プレイ、記録範囲外、変換不能時は0。
- 注意　再生中の実測値ではない。
- 使用例　`GetReplayFps()`

<a id="stgFunction-GetShotCount"></a>

## GetShotCount

- 書式　`GetShotCount(target)`
- `target`（real）TARGET_ALL、TARGET_PLAYER、TARGET_ENEMY のいずれか
- 処理　弾管理リスト内で指定した所有者の未削除弾を数える。
- 戻り値　real 弾数。整数変換失敗時は0。
- 注意　一覧から除かれる前の非アクティブ弾を含む。未定義の整数は全所有者扱い。
- 使用例　`GetShotCount(TARGET_ENEMY)`

<a id="stgFunction-GetShotDataInfoA1"></a>

## GetShotDataInfoA1

- 書式　`GetShotDataInfoA1(graphic, target, info)`
- `graphic`（real）弾画像ID（32ビット整数）
- `target`（real）TARGET_PLAYER なら自機弾、それ以外は敵弾
- `info`（real）取得項目を示す INFO 定数
- 処理　登録済みの弾定義を参照する。
- 戻り値　INFO_RECT は先頭矩形の左・上・右・下、INFO_DELAY_COLOR は遅延色のRGBのreal配列。INFO_BLEND は合成方式、INFO_COLLISION は先頭判定半径（なければ0）のreal値。INFO_COLLISION_LIST は半径・X・Yのreal配列の一覧。
- 注意　整数変換失敗や存在しない弾定義はエラー。未知の項目は値なし。
- 使用例　`GetShotDataInfoA1(graphic, TARGET_ENEMY, INFO_RECT)`

<a id="stgFunction-GetShotIdInCircleA1"></a>

## GetShotIdInCircleA1

- 書式　`GetShotIdInCircleA1(x, y, radius)`
- `x`（real）中心X（px、整数）
- `y`（real）中心Y（px、整数）
- `radius`（real）半径（px、整数）
- 処理　弾の位置が円内または円周上にある未削除弾を探す。
- 戻り値　real配列 弾のID一覧。整数変換失敗時は空配列。
- 注意　自機スクリプトなら敵弾、それ以外では自機弾を検索する。
- 使用例　`GetShotIdInCircleA1(192, 224, 64)`

<a id="stgFunction-GetShotIdInCircleA2"></a>

## GetShotIdInCircleA2

- 書式　`GetShotIdInCircleA2(x, y, radius, target)`
- `x`（real）中心X（px、整数）
- `y`（real）中心Y（px、整数）
- `radius`（real）半径（px、整数）
- `target`（real）TARGET_ALL、TARGET_PLAYER、TARGET_ENEMY のいずれか
- 処理　弾の位置が円内または円周上にある未削除弾を探す。
- 戻り値　real配列 弾のID一覧。整数変換失敗時は空配列。
- 注意　対象に未定義の整数を渡すと全所有者を検索する。
- 使用例　`GetShotIdInCircleA2(192, 224, 64, TARGET_ENEMY)`

<a id="stgFunction-GetShotRenderPriorityI"></a>

## GetShotRenderPriorityI

- 書式　`GetShotRenderPriorityI()`
- 処理　弾の描画優先度を取得する。
- 戻り値　real 優先度の番号。
- 注意　ステージ情報の設定値を返す。

<a id="stgFunction-GetStgFrameRenderPriorityMaxI"></a>

## GetStgFrameRenderPriorityMaxI

- 書式　`GetStgFrameRenderPriorityMaxI()`
- 処理　ステージ枠を適用する描画優先度の上限を調べる。
- 戻り値　real 優先度の番号。
- 注意　現在のステージ情報を参照する。

<a id="stgFunction-GetStgFrameRenderPriorityMinI"></a>

## GetStgFrameRenderPriorityMinI

- 書式　`GetStgFrameRenderPriorityMinI()`
- 処理　ステージ枠を適用する描画優先度の下限を調べる。
- 戻り値　real 優先度の番号。
- 注意　現在のステージ情報を参照する。

<a id="stgFunction-IsIntersected_Line_Circle"></a>

## IsIntersected_Line_Circle

- 書式　`IsIntersected_Line_Circle(x1, y1, x2, y2, width, x, y, radius)`
- `x1`（real）始点X（px）
- `y1`（real）始点Y（px）
- `x2`（real）終点X（px）
- `y2`（real）終点Y（px）
- `width`（real）判定幅（px）
- `x`（real）中心X（px）
- `y`（real）中心Y（px）
- `radius`（real）半径（px）
- 処理　両端のいずれかが円内か円周上なら交差とする。ほかは中心の射影が線分内にあり距離が幅と半径の和より小さいか調べる。
- 戻り値　boolean 交差ならtrue。
- 注意　端点検査には線幅を加算しない。長さ0なら端点検査のみ。
- 使用例　`IsIntersected_Line_Circle(0, 0, 10, 0, 1, 5, 0, 2)`

<a id="stgFunction-IsIntersected_Obj_Obj"></a>

## IsIntersected_Obj_Obj

- 書式　`IsIntersected_Obj_Obj(first, second)`
- `first`（real）弾オブジェクトID
- `second`（real）比較する弾オブジェクトID
- 処理　両方の弾の判定形状を組み合わせ、交差する組を探す。
- 戻り値　boolean 1組でも交差すればtrue。
- 注意　対象が弾でない、存在しない、または判定形状が空の場合はfalse。

<a id="stgFunction-IsPermitPlayerShot"></a>

## IsPermitPlayerShot

- 書式　`IsPermitPlayerShot()`
- 処理　自機のショット発射が許可されているか調べる。
- 戻り値　boolean 許可ならtrue。自機不在ならfalse。
- 注意　禁止フラグが立っていればfalse。

<a id="stgFunction-IsPermitPlayerSpell"></a>

## IsPermitPlayerSpell

- 書式　`IsPermitPlayerSpell()`
- 処理　自機のスペル発動が許可されているか調べる。
- 戻り値　boolean 許可ならtrue。自機不在ならfalse。
- 注意　禁止フラグに加え敵のラストスペル中もfalse。

<a id="stgFunction-IsPlayerLastSpellWait"></a>

## IsPlayerLastSpellWait

- 書式　`IsPlayerLastSpellWait()`
- 処理　スペル発動可能かつ被弾状態か調べる。
- 戻り値　boolean 両条件を満たせばtrue。自機不在ならfalse。
- 注意　敵のラストスペル中は発動できない。

<a id="stgFunction-IsPlayerSpellActive"></a>

## IsPlayerSpellActive

- 書式　`IsPlayerSpellActive()`
- 処理　自機に削除されていないスペル管理オブジェクトがあるか調べる。
- 戻り値　boolean 存在すればtrue。自機不在ならfalse。
- 注意　スペルの残数は参照しない。

<a id="stgFunction-LoadCommonDataAreaFromReplayFile"></a>

## LoadCommonDataAreaFromReplayFile

- 書式　`LoadCommonDataAreaFromReplayFile(area)`
- `area`（string）共通データの領域名
- 処理　ステージのリプレイ情報から指定領域を読み、同名の共通データを置き換える。
- 戻り値　boolean 復元時true、記録がなければfalse。
- 注意　リプレイ再生時以外はエラー。
- 使用例　`LoadCommonDataAreaFromReplayFile("run")`

<a id="stgFunction-LoadEnemyShotData"></a>

## LoadEnemyShotData

- 書式　`LoadEnemyShotData(path)`
- `path`（string）読み込むファイルのパス
- 処理　パスを正規化して敵弾の定義を読み込む。
- 戻り値　boolean 読み込み処理の成否。
- 注意　同じファイルを強制的に読み直すには ReloadEnemyShotData を使う。

<a id="stgFunction-LoadItemData"></a>

## LoadItemData

- 書式　`LoadItemData(path)`
- `path`（string）読み込むファイルのパス
- 処理　パスを正規化してアイテムの定義を読み込む。
- 戻り値　boolean 読み込み処理の成否。
- 注意　同じファイルを強制的に読み直すには ReloadItemData を使う。

<a id="stgFunction-ObjCol_GetIntersectedCount"></a>

## ObjCol_GetIntersectedCount

- 書式　`ObjCol_GetIntersectedCount(id)`
- `id`（real）衝突判定を持つオブジェクトID
- 処理　衝突相手の記録リストの要素数を調べる。
- 戻り値　real 件数。対象無効なら0。
- 注意　敵以外の相手も含む。

<a id="stgFunction-ObjCol_GetListOfIntersectedEnemyID"></a>

## ObjCol_GetListOfIntersectedEnemyID

- 書式　`ObjCol_GetListOfIntersectedEnemyID(id)`
- `id`（real）衝突判定を持つオブジェクトID
- 処理　記録された衝突相手を現在も参照可能な敵に絞り込む。
- 戻り値　real配列 敵ID一覧。有効な対象で該当なしなら空配列。
- 注意　対象自体が無効なら値なし。

<a id="stgFunction-ObjCol_IsIntersected"></a>

## ObjCol_IsIntersected

- 書式　`ObjCol_IsIntersected(id)`
- `id`（real）衝突判定を持つオブジェクトID
- 処理　対象の衝突フラグを調べる。
- 戻り値　boolean 衝突していればtrue。対象が無効なら値なし。
- 注意　新たに衝突判定を計算する処理はない。

<a id="stgFunction-ObjCrLaser_SetTipDecrement"></a>

## ObjCrLaser_SetTipDecrement

- 書式　`ObjCrLaser_SetTipDecrement(id, ratio)`
- `id`（real）曲線レーザーID
- `ratio`（real）端の減衰率（0～1）
- 処理　端の透明度に使う減衰率を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。範囲外は0～1に制限する。

<a id="stgFunction-ObjEnemyBossScene_Add"></a>

## ObjEnemyBossScene_Add

- 書式　`ObjEnemyBossScene_Add(id, step, path)`
- `id`（real）ボスシーンID
- `step`（real）段階番号（0～65535）
- `path`（string）読み込むファイルのパス
- 処理　パスを正規化し、ボスシーンの指定段階にスクリプト情報を追加する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。非負の番号は小数部を切り捨てる。範囲外なら追加しない。
- 使用例　`ObjEnemyBossScene_Add(id, 0, "boss.txt")`

<a id="stgFunction-ObjEnemyBossScene_Create"></a>

## ObjEnemyBossScene_Create

- 書式　`ObjEnemyBossScene_Create()`
- 処理　メインスレッドで非アクティブなボスシーンを作成する。
- 戻り値　real ボスシーンID。失敗なら−1。
- 注意　登録には ObjEnemyBossScene_Regist を使う。
- 使用例　`ObjEnemyBossScene_Create()`

<a id="stgFunction-ObjEnemyBossScene_GetInfo"></a>

## ObjEnemyBossScene_GetInfo

- 書式　`ObjEnemyBossScene_GetInfo(id, info)`
- `id`（real）ボスシーンID
- `info`（real）取得項目の整数定数
- 処理　ボスシーンと進行中の段階を参照する。INFO_TIMER は残り秒数（整数、負のタイマーは99）、INFO_TIMERF と INFO_ORGTIMERF は残りと初期フレーム数。INFO_SPELL_SCORE は現得点。INFO_REMAIN_STEP_COUNT は現在より後の段階数。INFO_ACTIVE_STEP_LIFE_COUNT、INFO_ACTIVE_STEP_TOTAL_MAX_LIFE、INFO_ACTIVE_STEP_TOTAL_LIFE は現在段階の体力区分数、最大体力合計、残り体力合計。INFO_CURRENT_LIFE と INFO_CURRENT_LIFE_MAX は現在区分の残りと最大体力。INFO_PLAYER_SHOOTDOWN_COUNT と INFO_PLAYER_SPELL_COUNT は被撃墜数とスペル使用数。
- 戻り値　上記はreal。INFO_IS_SPELL、INFO_IS_LAST_SPELL、INFO_IS_DURABLE_SPELL は各スペル種別、INFO_IS_LAST_STEP は後続段階なしで現在段階の総体力が0かを返すboolean。INFO_ACTIVE_STEP_LIFE_RATE_LIST は最大体力の累積比率のreal配列。
- 注意　シーン無効なら型ごとに0、false、空配列。未知の項目は値なし。項目の整数変換失敗はエラー。
- 使用例　`ObjEnemyBossScene_GetInfo(id, INFO_TIMERF)`

<a id="stgFunction-ObjEnemyBossScene_LoadInThread"></a>

## ObjEnemyBossScene_LoadInThread

- 書式　`ObjEnemyBossScene_LoadInThread(id)`
- `id`（real）ボスシーンID
- 処理　シーンに登録した全スクリプトを別スレッドで読み込むよう要求する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。この呼び出しは読込完了を保証しない。

<a id="stgFunction-ObjEnemyBossScene_Regist"></a>

## ObjEnemyBossScene_Regist

- 書式　`ObjEnemyBossScene_Regist(id)`
- `id`（real）ボスシーンID
- 処理　敵管理側にボスシーンを登録し、有効化する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。

<a id="stgFunction-ObjEnemyBossScene_SetSpellTimer"></a>

## ObjEnemyBossScene_SetSpellTimer

- 書式　`ObjEnemyBossScene_SetSpellTimer(id, frames)`
- `id`（real）ボスシーンID
- `frames`（real）残りフレーム数（60で1秒）
- 処理　進行中のスペルタイマーを更新する。
- 戻り値　返却なし
- 注意　進行中のデータがなければ何もしない。負数またはNaNは−1で計時停止。非負値は最大2147483647に制限し小数部を落とす。
- 使用例　`ObjEnemyBossScene_SetSpellTimer(id, 1800)`

<a id="stgFunction-ObjEnemyBossScene_StartSpell"></a>

## ObjEnemyBossScene_StartSpell

- 書式　`ObjEnemyBossScene_StartSpell(id)`
- `id`（real）ボスシーンID
- 処理　進行中のデータをスペル扱いにし、EV_START_BOSS_SPELL を一括通知する。
- 戻り値　返却なし
- 注意　進行中のデータがなければ何もしない。
- 使用例　`ObjEnemyBossScene_StartSpell(id)`

<a id="stgFunction-ObjEnemy_AddIntersectionCircleA"></a>

## ObjEnemy_AddIntersectionCircleA

- 書式　`ObjEnemy_AddIntersectionCircleA(id, x, y, radius)`
- `id`（real）敵オブジェクトID
- `x`（real）中心X（px、整数）
- `y`（real）中心Y（px、整数）
- `radius`（real）判定半径（px）
- 処理　敵に追従する相対位置の円を追加する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。中心座標は敵からの相対値。
- 使用例　`ObjEnemy_AddIntersectionCircleA(id, 0, 0, 12)`

<a id="stgFunction-ObjEnemy_AddLife"></a>

## ObjEnemy_AddLife

- 書式　`ObjEnemy_AddLife(id, delta)`
- `id`（real）敵オブジェクトID
- `delta`（real）体力の増減量
- 処理　体力に増減量を加算し、負の結果を0に戻す。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。減らすには負の値を渡す。
- 使用例　`ObjEnemy_AddLife(id, -10)`

<a id="stgFunction-ObjEnemy_Create"></a>

## ObjEnemy_Create

- 書式　`ObjEnemy_Create(kind)`
- `kind`（real）OBJ_ENEMY または OBJ_ENEMY_BOSS
- 処理　通常敵は非アクティブな状態で作成する。ボスは進行中のシーンから次の敵IDを取得する。
- 戻り値　real 敵ID。未対応の種類や通常敵の登録失敗なら−1。
- 注意　ボスシーン未作成やボスの割当数超過はエラー。
- 使用例　`ObjEnemy_Create(OBJ_ENEMY)`

<a id="stgFunction-ObjEnemy_GetInfo"></a>

## ObjEnemy_GetInfo

- 書式　`ObjEnemy_GetInfo(id, info)`
- `id`（real）敵オブジェクトID
- `info`（real）取得項目の整数定数
- 処理　敵の状態を調べる。
- 戻り値　real INFO_LIFE は体力、INFO_DAMAGE_RATE_SHOT と INFO_DAMAGE_RATE_SPELL は被ダメージ率（%）、INFO_SHOT_HIT_COUNT は自機弾の命中数。
- 注意　対象不在なら既知項目は0。未知の項目は値なし。項目の整数変換失敗はエラー。
- 使用例　`ObjEnemy_GetInfo(id, INFO_LIFE)`

<a id="stgFunction-ObjEnemy_Regist"></a>

## ObjEnemy_Regist

- 書式　`ObjEnemy_Regist(id)`
- `id`（real）敵オブジェクトID
- 処理　敵を管理リストに追加して有効化する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。

<a id="stgFunction-ObjEnemy_SetDamageRate"></a>

## ObjEnemy_SetDamageRate

- 書式　`ObjEnemy_SetDamageRate(id, shot, spell)`
- `id`（real）敵オブジェクトID
- `shot`（real）通常弾の被ダメージ率（%）
- `spell`（real）スペルの被ダメージ率（%）
- 処理　ダメージに掛ける割合を種類別に設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。100が等倍。スペル扱いの弾には第3引数を使う。
- 使用例　`ObjEnemy_SetDamageRate(id, 100, 50)`

<a id="stgFunction-ObjEnemy_SetIntersectionCircleToPlayer"></a>

## ObjEnemy_SetIntersectionCircleToPlayer

- 書式　`ObjEnemy_SetIntersectionCircleToPlayer(id, x, y, radius)`
- `id`（real）敵オブジェクトID
- `x`（real）中心X（px、整数）
- `y`（real）中心Y（px、整数）
- `radius`（real）判定半径（px）
- 処理　自機との接触判定に使う円を登録する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。中心座標はステージ内の位置。

<a id="stgFunction-ObjEnemy_SetIntersectionCircleToShot"></a>

## ObjEnemy_SetIntersectionCircleToShot

- 書式　`ObjEnemy_SetIntersectionCircleToShot(id, x, y, radius)`
- `id`（real）敵オブジェクトID
- `x`（real）中心X（px、整数）
- `y`（real）中心Y（px、整数）
- `radius`（real）判定半径（px）
- 処理　弾との衝突判定に使う円を登録する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。中心座標はステージ内の位置。

<a id="stgFunction-ObjEnemy_SetLife"></a>

## ObjEnemy_SetLife

- 書式　`ObjEnemy_SetLife(id, life)`
- `id`（real）敵オブジェクトID
- `life`（real）体力
- 処理　体力を指定値で上書きする。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。加算とは異なり0への下限制限は行わない。

<a id="stgFunction-ObjItem_Create"></a>

## ObjItem_Create

- 書式　`ObjItem_Create(kind)`
- `kind`（real）アイテム種別（整数）
- 処理　メインスレッドでユーザーアイテムを非アクティブな状態で生成する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　ITEM_USER 以外は−1。設定後に ObjItem_Regist を使う。
- 使用例　`ObjItem_Create(ITEM_USER)`

<a id="stgFunction-ObjItem_GetInfo"></a>

## ObjItem_GetInfo

- 書式　`ObjItem_GetInfo(id, info)`
- `id`（real）アイテムID
- `info`（real）INFO_ITEM_SCORE
- 処理　アイテムに設定された得点を取得する。
- 戻り値　real 得点。存在しない対象の得点は0。
- 注意　取得項目が整数変換できなければエラー。未定義の整数なら値なし。
- 使用例　`ObjItem_GetInfo(id, INFO_ITEM_SCORE)`

<a id="stgFunction-ObjItem_Regist"></a>

## ObjItem_Regist

- 書式　`ObjItem_Regist(id)`
- `id`（real）アイテムID
- 処理　アイテム管理に登録し有効化する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。

<a id="stgFunction-ObjItem_SetAutoCollectEnable"></a>

## ObjItem_SetAutoCollectEnable

- 書式　`ObjItem_SetAutoCollectEnable(id, enabled)`
- `id`（real）アイテムID
- `enabled`（boolean）有効ならtrue
- 処理　自機への自動移動を許可するか設定する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。

<a id="stgFunction-ObjItem_SetDefinedMovePatternA1"></a>

## ObjItem_SetDefinedMovePatternA1

- 書式　`ObjItem_SetDefinedMovePatternA1(id, kind)`
- `id`（real）アイテムID
- `kind`（real）定義済みのアイテム移動方式（整数）
- 処理　現在の移動を指定したアイテム用移動パターンで置き換える。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。

<a id="stgFunction-ObjItem_SetItemID"></a>

## ObjItem_SetItemID

- 書式　`ObjItem_SetItemID(id, image)`
- `id`（real）アイテムID
- `image`（real）ユーザーアイテムの画像ID（整数）
- 処理　ユーザーアイテムの画像IDを変更する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。ユーザーアイテム以外には作用しない。

<a id="stgFunction-ObjItem_SetRenderScoreEnable"></a>

## ObjItem_SetRenderScoreEnable

- 書式　`ObjItem_SetRenderScoreEnable(id, enabled)`
- `id`（real）アイテムID
- `enabled`（boolean）有効ならtrue
- 処理　取得時の得点表示を許可するか設定する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。

<a id="stgFunction-ObjLaser_GetIntersectionWidth"></a>

## ObjLaser_GetIntersectionWidth

- 書式　`ObjLaser_GetIntersectionWidth(id)`
- `id`（real）レーザーID
- 処理　当たり判定幅の内部値を取得する。
- 戻り値　real 当たり判定幅（px）。対象無効なら0。
- 注意　SetIntersectionWidth で12を指定した場合は内部値6を返す。
- 使用例　`ObjLaser_GetIntersectionWidth(id)`

<a id="stgFunction-ObjLaser_GetLength"></a>

## ObjLaser_GetLength

- 書式　`ObjLaser_GetLength(id)`
- `id`（real）レーザーID
- 処理　レーザーの長さの内部値を取得する。
- 戻り値　real レーザーの長さ（px）。対象無効なら0。
- 注意　0は有効な値の場合もある。

<a id="stgFunction-ObjLaser_GetRenderWidth"></a>

## ObjLaser_GetRenderWidth

- 書式　`ObjLaser_GetRenderWidth(id)`
- `id`（real）レーザーID
- 処理　描画幅の内部値を取得する。
- 戻り値　real 描画幅（px）。対象無効なら0。
- 注意　0は有効な値の場合もある。

<a id="stgFunction-ObjLaser_SetGrazeInvalidFrame"></a>

## ObjLaser_SetGrazeInvalidFrame

- 書式　`ObjLaser_SetGrazeInvalidFrame(id, frames)`
- `id`（real）レーザーID
- `frames`（real）再グレイズまでのフレーム数（整数）
- 処理　グレイズ後の判定を無効にする期間を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。

<a id="stgFunction-ObjLaser_SetIntersectionWidth"></a>

## ObjLaser_SetIntersectionWidth

- 書式　`ObjLaser_SetIntersectionWidth(id, width)`
- `id`（real）レーザーID
- `width`（real）判定幅（px、整数）
- 処理　当たり判定幅を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。2で割り小数部を切り捨てて保持する。
- 使用例　`ObjLaser_SetIntersectionWidth(id, 12)`

<a id="stgFunction-ObjLaser_SetInvalidLength"></a>

## ObjLaser_SetInvalidLength

- 書式　`ObjLaser_SetInvalidLength(id, start, end)`
- `id`（real）レーザーID
- `start`（real）始端の無効長（px、整数）
- `end`（real）終端の無効長（px、整数）
- 処理　両端で当たり判定を除外する長さを設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。

<a id="stgFunction-ObjLaser_SetItemDistance"></a>

## ObjLaser_SetItemDistance

- 書式　`ObjLaser_SetItemDistance(id, distance)`
- `id`（real）レーザーID
- `distance`（real）アイテム配置間隔（px）
- 処理　アイテム変換時の配置間隔を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。長さに対して間隔が小さすぎる場合は変換処理が抑制される。

<a id="stgFunction-ObjLaser_SetLength"></a>

## ObjLaser_SetLength

- 書式　`ObjLaser_SetLength(id, length)`
- `id`（real）レーザーID
- `length`（real）長さ（px、整数）
- 処理　レーザーの長さを設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。未設定の両端の無効長は長さの10分の1に初期化する。

<a id="stgFunction-ObjLaser_SetRenderWidth"></a>

## ObjLaser_SetRenderWidth

- 書式　`ObjLaser_SetRenderWidth(id, width)`
- `id`（real）レーザーID
- `width`（real）描画幅（px、整数）
- 処理　描画幅を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。判定幅が未設定なら描画幅の4分の1を内部値にする。

<a id="stgFunction-ObjMove_AddPatternA1"></a>

## ObjMove_AddPatternA1

- 書式　`ObjMove_AddPatternA1(id, frames, speed, angle)`
- `id`（real）移動オブジェクトID
- `frames`（real）現在からの待ちフレーム数（0以上の整数）
- `speed`（real）速度（px/フレーム）
- `angle`（real）進行方向（度。右が0、下が90）
- 処理　角度方式の移動を予約する。0なら即時に切り替え、同じ時点の予約は後の指定で置き換える。
- 戻り値　返却なし
- 注意　対象無効・整数変換失敗時は予約しない。速度と方向に−16777216を指定すると切替時の値を引き継ぐ。
- 使用例　`ObjMove_AddPatternA1(id, frames, speed, angle)`

<a id="stgFunction-ObjMove_AddPatternA2"></a>

## ObjMove_AddPatternA2

- 書式　`ObjMove_AddPatternA2(id, frames, speed, angle, accel, omega, limit)`
- `id`（real）移動オブジェクトID
- `frames`（real）現在からの待ちフレーム数（0以上の整数）
- `speed`（real）速度（px/フレーム）
- `angle`（real）進行方向（度。右が0、下が90）
- `accel`（real）加速度（px/フレーム²）
- `omega`（real）角速度（度/フレーム）
- `limit`（real）正加速時の上限、負加速時の下限（px/フレーム）
- 処理　角度方式の移動を予約する。0なら即時に切り替え、同じ時点の予約は後の指定で置き換える。
- 戻り値　返却なし
- 注意　対象無効・整数変換失敗時は予約しない。速度と方向に−16777216を指定すると切替時の値を引き継ぐ。
- 使用例　`ObjMove_AddPatternA2(id, frames, speed, angle, accel, omega, limit)`

<a id="stgFunction-ObjMove_AddPatternA3"></a>

## ObjMove_AddPatternA3

- 書式　`ObjMove_AddPatternA3(id, frames, speed, angle, accel, omega, limit, graphic)`
- `id`（real）移動オブジェクトID
- `frames`（real）現在からの待ちフレーム数（0以上の整数）
- `speed`（real）速度（px/フレーム）
- `angle`（real）進行方向（度。右が0、下が90）
- `accel`（real）加速度（px/フレーム²）
- `omega`（real）角速度（度/フレーム）
- `limit`（real）正加速時の上限、負加速時の下限（px/フレーム）
- `graphic`（real）弾画像ID（32ビット整数）
- 処理　角度方式の移動を予約する。0なら即時に切り替え、同じ時点の予約は後の指定で置き換える。
- 戻り値　返却なし
- 注意　対象無効・整数変換失敗時は予約しない。速度と方向に−16777216を指定すると切替時の値を引き継ぐ。
- 使用例　`ObjMove_AddPatternA3(id, frames, speed, angle, accel, omega, limit, graphic)`

<a id="stgFunction-ObjMove_AddPatternA4"></a>

## ObjMove_AddPatternA4

- 書式　`ObjMove_AddPatternA4(id, frames, speed, angle, accel, omega, limit, relative, graphic)`
- `id`（real）移動オブジェクトID
- `frames`（real）現在からの待ちフレーム数（0以上の整数）
- `speed`（real）速度（px/フレーム）
- `angle`（real）進行方向（度。右が0、下が90）
- `accel`（real）加速度（px/フレーム²）
- `omega`（real）角速度（度/フレーム）
- `limit`（real）正加速時の上限、負加速時の下限（px/フレーム）
- `relative`（real）基準となる移動オブジェクトID
- `graphic`（real）弾画像ID（32ビット整数）
- 処理　角度方式の移動を予約する。0なら即時に切り替え、同じ時点の予約は後の指定で置き換える。最初の移動時に基準対象があれば、その方向を指定角に加算する。
- 戻り値　返却なし
- 注意　対象無効・整数変換失敗時は予約しない。速度と方向に−16777216を指定すると切替時の値を引き継ぐ。
- 使用例　`ObjMove_AddPatternA4(id, frames, speed, angle, accel, omega, limit, relative, graphic)`

<a id="stgFunction-ObjMove_AddPatternB1"></a>

## ObjMove_AddPatternB1

- 書式　`ObjMove_AddPatternB1(id, frames, vx, vy)`
- `id`（real）移動オブジェクトID
- `frames`（real）現在からの待ちフレーム数（0以上の整数）
- `vx`（real）X方向の速度（px/フレーム）
- `vy`（real）Y方向の速度（px/フレーム）
- 処理　XY方式の移動を予約する。0なら即時に切り替え、同じ時点の予約は後の指定で置き換える。
- 戻り値　返却なし
- 注意　対象無効・整数変換失敗時は予約しない。各軸の速度に−16777216を指定すると切替時の値を引き継ぐ。
- 使用例　`ObjMove_AddPatternB1(id, frames, vx, vy)`

<a id="stgFunction-ObjMove_AddPatternB2"></a>

## ObjMove_AddPatternB2

- 書式　`ObjMove_AddPatternB2(id, frames, vx, vy, ax, ay, limitX, limitY)`
- `id`（real）移動オブジェクトID
- `frames`（real）現在からの待ちフレーム数（0以上の整数）
- `vx`（real）X方向の速度（px/フレーム）
- `vy`（real）Y方向の速度（px/フレーム）
- `ax`（real）X方向の加速度（px/フレーム²）
- `ay`（real）Y方向の加速度（px/フレーム²）
- `limitX`（real）X速度の制限値（px/フレーム）
- `limitY`（real）Y速度の制限値（px/フレーム）
- 処理　XY方式の移動を予約する。0なら即時に切り替え、同じ時点の予約は後の指定で置き換える。
- 戻り値　返却なし
- 注意　対象無効・整数変換失敗時は予約しない。各軸の速度に−16777216を指定すると切替時の値を引き継ぐ。
- 使用例　`ObjMove_AddPatternB2(id, frames, vx, vy, ax, ay, limitX, limitY)`

<a id="stgFunction-ObjMove_AddPatternB3"></a>

## ObjMove_AddPatternB3

- 書式　`ObjMove_AddPatternB3(id, frames, vx, vy, ax, ay, limitX, limitY, graphic)`
- `id`（real）移動オブジェクトID
- `frames`（real）現在からの待ちフレーム数（0以上の整数）
- `vx`（real）X方向の速度（px/フレーム）
- `vy`（real）Y方向の速度（px/フレーム）
- `ax`（real）X方向の加速度（px/フレーム²）
- `ay`（real）Y方向の加速度（px/フレーム²）
- `limitX`（real）X速度の制限値（px/フレーム）
- `limitY`（real）Y速度の制限値（px/フレーム）
- `graphic`（real）弾画像ID（32ビット整数）
- 処理　XY方式の移動を予約する。0なら即時に切り替え、同じ時点の予約は後の指定で置き換える。
- 戻り値　返却なし
- 注意　対象無効・整数変換失敗時は予約しない。各軸の速度に−16777216を指定すると切替時の値を引き継ぐ。
- 使用例　`ObjMove_AddPatternB3(id, frames, vx, vy, ax, ay, limitX, limitY, graphic)`

<a id="stgFunction-ObjMove_GetAngle"></a>

## ObjMove_GetAngle

- 書式　`ObjMove_GetAngle(id)`
- `id`（real）移動オブジェクトID
- 処理　現在の進行方向（度）を取得する。
- 戻り値　real 進行方向（度）。対象が無効なら0。
- 注意　移動パターンがない場合は0。XY方式では atan2 から度に換算する。
- 使用例　`ObjMove_GetAngle(id)`

<a id="stgFunction-ObjMove_GetSpeed"></a>

## ObjMove_GetSpeed

- 書式　`ObjMove_GetSpeed(id)`
- `id`（real）移動オブジェクトID
- 処理　現在の速度（px/フレーム）を取得する。
- 戻り値　real 速度（px/フレーム）。対象が無効なら0。
- 注意　移動パターンがない場合は0。XY方式では速度ベクトルの長さを返す。
- 使用例　`ObjMove_GetSpeed(id)`

<a id="stgFunction-ObjMove_GetX"></a>

## ObjMove_GetX

- 書式　`ObjMove_GetX(id)`
- `id`（real）移動オブジェクトID
- 処理　現在のX座標（px）を取得する。
- 戻り値　real X座標（px）。対象が無効なら0。
- 注意　0は正当な値でもある。
- 使用例　`ObjMove_GetX(id)`

<a id="stgFunction-ObjMove_GetY"></a>

## ObjMove_GetY

- 書式　`ObjMove_GetY(id)`
- `id`（real）移動オブジェクトID
- 処理　現在のY座標（px）を取得する。
- 戻り値　real Y座標（px）。対象が無効なら0。
- 注意　0は正当な値でもある。
- 使用例　`ObjMove_GetY(id)`

<a id="stgFunction-ObjMove_SetAcceleration"></a>

## ObjMove_SetAcceleration

- 書式　`ObjMove_SetAcceleration(id, accel)`
- `id`（real）移動オブジェクトID
- `accel`（real）加速度（px/フレーム²）
- 処理　移動前に速度に加える加速度を設定する。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。角度方式以外の移動パターンは新しい角度方式に置き換わる。

<a id="stgFunction-ObjMove_SetAngle"></a>

## ObjMove_SetAngle

- 書式　`ObjMove_SetAngle(id, angle)`
- `id`（real）移動オブジェクトID
- `angle`（real）進行方向（度。右が0、下が90）
- 処理　進行方向を設定する。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。角度方式以外の移動パターンは新しい角度方式に置き換わる。

<a id="stgFunction-ObjMove_SetAngularVelocity"></a>

## ObjMove_SetAngularVelocity

- 書式　`ObjMove_SetAngularVelocity(id, omega)`
- `id`（real）移動オブジェクトID
- `omega`（real）角速度（度/フレーム）
- 処理　移動前に進行方向に加える角速度を設定する。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。角度方式以外の移動パターンは新しい角度方式に置き換わる。

<a id="stgFunction-ObjMove_SetDestAtFrame"></a>

## ObjMove_SetDestAtFrame

- 書式　`ObjMove_SetDestAtFrame(id, x, y, frames)`
- `id`（real）移動オブジェクトID
- `x`（real）ステージ内のX座標（px）
- `y`（real）ステージ内のY座標（px）
- `frames`（real）到達までのフレーム数（整数）
- 処理　目標までの距離を指定フレーム数で割り、等速直線移動に切り替える。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。0以下は速度0。整数に変換できない場合は変更しない。
- 使用例　`ObjMove_SetDestAtFrame(id, 192, 80, 60)`

<a id="stgFunction-ObjMove_SetDestAtSpeed"></a>

## ObjMove_SetDestAtSpeed

- 書式　`ObjMove_SetDestAtSpeed(id, x, y, speed)`
- `id`（real）移動オブジェクトID
- `x`（real）ステージ内のX座標（px）
- `y`（real）ステージ内のY座標（px）
- `speed`（real）速度（px/フレーム）
- 処理　目標への直線移動に切り替え、距離を速度で割った整数フレーム数で止める。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。移動後に停止を判定し、目標位置には補正しない。速度0なら動かない。
- 使用例　`ObjMove_SetDestAtSpeed(id, 192, 80, 3)`

<a id="stgFunction-ObjMove_SetDestAtWeight"></a>

## ObjMove_SetDestAtWeight

- 書式　`ObjMove_SetDestAtWeight(id, x, y, weight, limit)`
- `id`（real）移動オブジェクトID
- `x`（real）ステージ内のX座標（px）
- `y`（real）ステージ内のY座標（px）
- `weight`（real）残距離を割る重み
- `limit`（real）速度上限（px/フレーム）
- 処理　開始時の方向に、残距離を重みで割って上限を適用した速度で移動する。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。重み0なら上限速度。残距離が1px未満なら停止する。
- 使用例　`ObjMove_SetDestAtWeight(id, 192, 80, 10, 5)`

<a id="stgFunction-ObjMove_SetMaxSpeed"></a>

## ObjMove_SetMaxSpeed

- 書式　`ObjMove_SetMaxSpeed(id, limit)`
- `id`（real）移動オブジェクトID
- `limit`（real）正加速時の上限、負加速時の下限（px/フレーム）
- 処理　加速中の速度制限を設定する。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。角度方式以外の移動パターンは新しい角度方式に置き換わる。

<a id="stgFunction-ObjMove_SetPosition"></a>

## ObjMove_SetPosition

- 書式　`ObjMove_SetPosition(id, x, y)`
- `id`（real）移動オブジェクトID
- `x`（real）ステージ内のX座標（px）
- `y`（real）ステージ内のY座標（px）
- 処理　位置を設定する。描画オブジェクトなら描画座標も同期する。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。
- 使用例　`ObjMove_SetPosition(id, x, y)`

<a id="stgFunction-ObjMove_SetSpeed"></a>

## ObjMove_SetSpeed

- 書式　`ObjMove_SetSpeed(id, speed)`
- `id`（real）移動オブジェクトID
- `speed`（real）速度（px/フレーム）
- 処理　移動速度を設定する。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。角度方式以外の移動パターンは新しい角度方式に置き換わる。

<a id="stgFunction-ObjMove_SetX"></a>

## ObjMove_SetX

- 書式　`ObjMove_SetX(id, x)`
- `id`（real）移動オブジェクトID
- `x`（real）ステージ内のX座標（px）
- 処理　X座標を設定する。描画オブジェクトなら描画座標も同期する。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。
- 使用例　`ObjMove_SetX(id, x)`

<a id="stgFunction-ObjMove_SetY"></a>

## ObjMove_SetY

- 書式　`ObjMove_SetY(id, y)`
- `id`（real）移動オブジェクトID
- `y`（real）ステージ内のY座標（px）
- 処理　Y座標を設定する。描画オブジェクトなら描画座標も同期する。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。
- 使用例　`ObjMove_SetY(id, y)`

<a id="stgFunction-ObjPlayer_AddIntersectionCircleA1"></a>

## ObjPlayer_AddIntersectionCircleA1

- 書式　`ObjPlayer_AddIntersectionCircleA1(id, x, y, hit, graze)`
- `id`（real）自機オブジェクトID
- `x`（real）自機基準のX位置（px、整数）
- `y`（real）自機基準のY位置（px、整数）
- `hit`（real）被弾半径（px）
- `graze`（real）グレイズの追加幅（px）
- 処理　被弾円と、被弾半径に追加幅を足したグレイズ円を登録する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 使用例　`ObjPlayer_AddIntersectionCircleA1(id, 0, 0, 2, 12)`

<a id="stgFunction-ObjPlayer_AddIntersectionCircleA2"></a>

## ObjPlayer_AddIntersectionCircleA2

- 書式　`ObjPlayer_AddIntersectionCircleA2(id, x, y, graze)`
- `id`（real）自機オブジェクトID
- `x`（real）自機基準のX位置（px、整数）
- `y`（real）自機基準のY位置（px、整数）
- `graze`（real）グレイズ半径（px）
- 処理　相対位置にグレイズ円だけを登録する。被弾円は追加しない。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 使用例　`ObjPlayer_AddIntersectionCircleA2(id, 0, 0, 14)`

<a id="stgFunction-ObjPlayer_ClearIntersection"></a>

## ObjPlayer_ClearIntersection

- 書式　`ObjPlayer_ClearIntersection(id)`
- `id`（real）自機オブジェクトID
- 処理　自機の相対当たり判定をすべて取り除く。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。

<a id="stgFunction-ObjShot_AddShotA1"></a>

## ObjShot_AddShotA1

- 書式　`ObjShot_AddShotA1(parent, child, frame)`
- `parent`（real）親弾ID
- `child`（real）子弾ID
- `frame`（real）親の予約リスト内の発射フレーム番号（整数）
- 処理　子弾を一時的に無効化し、指定フレームに親位置と子の座標を加算して発射する。
- 戻り値　返却なし
- 注意　フレーム番号は予約リストの先頭が基準。固定レーザーではレーザー角を基準にし、子の進行方向にも発射角を加える。
- 使用例　`ObjShot_AddShotA1(parent, child, 30)`

<a id="stgFunction-ObjShot_AddShotA2"></a>

## ObjShot_AddShotA2

- 書式　`ObjShot_AddShotA2(parent, child, frame, radius, angle)`
- `parent`（real）親弾ID
- `child`（real）子弾ID
- `frame`（real）親の予約リスト内の発射フレーム番号（整数）
- `radius`（real）配置半径（px、整数）
- `angle`（real）基準方向からの角度（度、整数）
- 処理　子弾を一時的に無効化し、指定フレームに親位置と子の座標を加算して発射する。親の移動方向に指定角を加えた方向へ半径分ずらす。
- 戻り値　返却なし
- 注意　フレーム番号は予約リストの先頭が基準。固定レーザーではレーザー角を基準にし、子の進行方向にも発射角を加える。
- 使用例　`ObjShot_AddShotA2(parent, child, 30, 16, 90)`

<a id="stgFunction-ObjShot_Create"></a>

## ObjShot_Create

- 書式　`ObjShot_Create(kind)`
- `kind`（real）弾の種類（整数）
- 処理　メインスレッドで弾を作成し、非アクティブな状態で保持する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　OBJ_SHOT、OBJ_LOOSE_LASER、OBJ_STRAIGHT_LASER、OBJ_CURVE_LASER 以外は−1。設定後に ObjShot_Regist を呼ぶ。
- 使用例　`ObjShot_Create(OBJ_SHOT)`

<a id="stgFunction-ObjShot_FadeDelete"></a>

## ObjShot_FadeDelete

- 書式　`ObjShot_FadeDelete(id)`
- `id`（real）弾またはレーザーのID
- 処理　フェードアウトによる削除を開始する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。即時削除とは異なる。

<a id="stgFunction-ObjShot_GetDamage"></a>

## ObjShot_GetDamage

- 書式　`ObjShot_GetDamage(id)`
- `id`（real）弾またはレーザーのID
- 処理　攻撃力を取得する。
- 戻り値　real 攻撃力。
- 注意　対象が無効なら値なし。符号付き32ビット整数に制限し小数部を落とす。

<a id="stgFunction-ObjShot_GetDelay"></a>

## ObjShot_GetDelay

- 書式　`ObjShot_GetDelay(id)`
- `id`（real）弾またはレーザーのID
- 処理　遅延の残りフレーム数を取得する。
- 戻り値　real 遅延の残りフレーム数。
- 注意　対象が無効なら値なし。

<a id="stgFunction-ObjShot_GetImageID"></a>

## ObjShot_GetImageID

- 書式　`ObjShot_GetImageID(id)`
- `id`（real）弾またはレーザーのID
- 処理　弾画像IDを取得する。
- 戻り値　real 弾画像ID。
- 注意　対象が無効なら値なし。

<a id="stgFunction-ObjShot_GetPenetration"></a>

## ObjShot_GetPenetration

- 書式　`ObjShot_GetPenetration(id)`
- `id`（real）弾またはレーザーのID
- 処理　貫通力（耐久値）を取得する。
- 戻り値　real 貫通力（耐久値）。
- 注意　対象が無効なら値なし。符号付き32ビット整数に制限し小数部を落とす。

<a id="stgFunction-ObjShot_IsSpellResist"></a>

## ObjShot_IsSpellResist

- 書式　`ObjShot_IsSpellResist(id)`
- `id`（real）弾またはレーザーのID
- 処理　耐久値がスペル耐性用の値と等しいか調べる。
- 戻り値　boolean 16777216ならtrue、異なればfalse。
- 注意　対象が無効なら値なし。

<a id="stgFunction-ObjShot_Regist"></a>

## ObjShot_Regist

- 書式　`ObjShot_Regist(id)`
- `id`（real）弾またはレーザーのID
- 処理　弾管理に登録して有効化する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。自機スクリプトで自機が発射禁止なら登録しない。
- 使用例　`ObjShot_Regist(id)`

<a id="stgFunction-ObjShot_SetAutoDelete"></a>

## ObjShot_SetAutoDelete

- 書式　`ObjShot_SetAutoDelete(id, enabled)`
- `id`（real）弾またはレーザーのID
- `enabled`（boolean）有効ならtrue
- 処理　範囲外での自動削除を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。

<a id="stgFunction-ObjShot_SetDamage"></a>

## ObjShot_SetDamage

- 書式　`ObjShot_SetDamage(id, damage)`
- `id`（real）弾またはレーザーのID
- `damage`（real）攻撃力
- 処理　衝突時に与えるダメージを設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。

<a id="stgFunction-ObjShot_SetDelay"></a>

## ObjShot_SetDelay

- 書式　`ObjShot_SetDelay(id, delay)`
- `id`（real）弾またはレーザーのID
- `delay`（real）遅延フレーム数（32ビット整数）
- 処理　弾の遅延フレーム数を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。

<a id="stgFunction-ObjShot_SetDeleteFrame"></a>

## ObjShot_SetDeleteFrame

- 書式　`ObjShot_SetDeleteFrame(id, frames)`
- `id`（real）弾またはレーザーのID
- `frames`（real）削除までのフレーム数（整数）
- 処理　自動削除の残り時間を設定する。通常弾では遅延中は減らず、0以下の状態で削除判定を受けると消える。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。

<a id="stgFunction-ObjShot_SetEraseShot"></a>

## ObjShot_SetEraseShot

- 書式　`ObjShot_SetEraseShot(id, enabled)`
- `id`（real）弾またはレーザーのID
- `enabled`（boolean）有効ならtrue
- 処理　他の弾を消す機能を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。

<a id="stgFunction-ObjShot_SetGraphic"></a>

## ObjShot_SetGraphic

- 書式　`ObjShot_SetGraphic(id, graphic)`
- `id`（real）弾またはレーザーのID
- `graphic`（real）弾画像ID（32ビット整数）
- 処理　弾の表示に使う画像IDを変更する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。

<a id="stgFunction-ObjShot_SetIntersectionCircleA1"></a>

## ObjShot_SetIntersectionCircleA1

- 書式　`ObjShot_SetIntersectionCircleA1(id, radius)`
- `id`（real）弾またはレーザーのID
- `radius`（real）半径（px、整数）
- 処理　独自の当たり判定に切り替え、弾の現在位置を中心とする円の判定を登録する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。遅延が残っている間は登録しない。

<a id="stgFunction-ObjShot_SetIntersectionCircleA2"></a>

## ObjShot_SetIntersectionCircleA2

- 書式　`ObjShot_SetIntersectionCircleA2(id, x, y, radius)`
- `id`（real）弾またはレーザーのID
- `x`（real）中心X（px、整数）
- `y`（real）中心Y（px、整数）
- `radius`（real）半径（px、整数）
- 処理　独自の当たり判定に切り替え、指定した中心の円の判定を登録する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。遅延が残っている間は登録しない。
- 使用例　`ObjShot_SetIntersectionCircleA2(id, 192, 224, 8)`

<a id="stgFunction-ObjShot_SetIntersectionEnable"></a>

## ObjShot_SetIntersectionEnable

- 書式　`ObjShot_SetIntersectionEnable(id, enabled)`
- `id`（real）弾またはレーザーのID
- `enabled`（boolean）有効ならtrue
- 処理　当たり判定を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。

<a id="stgFunction-ObjShot_SetIntersectionLine"></a>

## ObjShot_SetIntersectionLine

- 書式　`ObjShot_SetIntersectionLine(id, x1, y1, x2, y2, width)`
- `id`（real）弾またはレーザーのID
- `x1`（real）始点X（px、整数）
- `y1`（real）始点Y（px、整数）
- `x2`（real）終点X（px、整数）
- `y2`（real）終点Y（px、整数）
- `width`（real）判定幅（px、整数）
- 処理　独自の当たり判定に切り替え、指定した線分の判定を登録する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。遅延が残っている間は登録しない。
- 使用例　`ObjShot_SetIntersectionLine(id, 80, 100, 180, 100, 6)`

<a id="stgFunction-ObjShot_SetItemChange"></a>

## ObjShot_SetItemChange

- 書式　`ObjShot_SetItemChange(id, enabled)`
- `id`（real）弾またはレーザーのID
- `enabled`（boolean）有効ならtrue
- 処理　アイテムへの変換を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。

<a id="stgFunction-ObjShot_SetPenetration"></a>

## ObjShot_SetPenetration

- 書式　`ObjShot_SetPenetration(id, life)`
- `id`（real）弾またはレーザーのID
- `life`（real）貫通力
- 処理　弾の耐久値を設定する。スペル耐性の設定と同じ値を書き換える。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。

<a id="stgFunction-ObjShot_SetSourceBlendType"></a>

## ObjShot_SetSourceBlendType

- 書式　`ObjShot_SetSourceBlendType(id, blend)`
- `id`（real）弾またはレーザーのID
- `blend`（real）光源の合成方式を示す整数
- 処理　弾の光源描画用ブレンド方式を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。

<a id="stgFunction-ObjShot_SetSpellFactor"></a>

## ObjShot_SetSpellFactor

- 書式　`ObjShot_SetSpellFactor(id, enabled)`
- `id`（real）弾またはレーザーのID
- `enabled`（boolean）有効ならtrue
- 処理　敵へのダメージ計算でスペルとして扱う設定を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。

<a id="stgFunction-ObjShot_SetSpellResist"></a>

## ObjShot_SetSpellResist

- 書式　`ObjShot_SetSpellResist(id, enabled)`
- `id`（real）弾またはレーザーのID
- `enabled`（boolean）耐性を付けるならtrue
- 処理　有効時は耐久値を16777216にする。無効時は5以上の耐久値を5にする。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。以前の貫通力は復元しない。

<a id="stgFunction-ObjShot_ToItem"></a>

## ObjShot_ToItem

- 書式　`ObjShot_ToItem(id)`
- `id`（real）弾またはレーザーのID
- 処理　アイテム変換が有効なら変換と削除イベントの送信処理を行い、弾を削除する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。変換が無効でも弾は削除される。

<a id="stgFunction-ObjStLaser_GetAngle"></a>

## ObjStLaser_GetAngle

- 書式　`ObjStLaser_GetAngle(id)`
- `id`（real）固定レーザーID
- 処理　固定レーザーの照射角を取得する。
- 戻り値　real 照射角（度）。対象無効なら0。
- 注意　移動方向は ObjMove_GetAngle で取得する。

<a id="stgFunction-ObjStLaser_SetAngle"></a>

## ObjStLaser_SetAngle

- 書式　`ObjStLaser_SetAngle(id, angle)`
- `id`（real）固定レーザーID
- `angle`（real）照射角（度）
- 処理　固定レーザーの照射角を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。移動方向とは独立している。

<a id="stgFunction-ObjStLaser_SetSource"></a>

## ObjStLaser_SetSource

- 書式　`ObjStLaser_SetSource(id, enabled)`
- `id`（real）固定レーザーID
- `enabled`（boolean）表示時はtrue
- 処理　固定レーザーの発射元の光源表示を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。

<a id="stgFunction-ReloadEnemyShotData"></a>

## ReloadEnemyShotData

- 書式　`ReloadEnemyShotData(path)`
- `path`（string）読み込むファイルのパス
- 処理　パスを正規化して敵弾の定義を再読み込みする。
- 戻り値　boolean 読み込み処理の成否。
- 注意　同じファイルを強制的に読み直すには ReloadEnemyShotData を使う。

<a id="stgFunction-ReloadItemData"></a>

## ReloadItemData

- 書式　`ReloadItemData(path)`
- `path`（string）読み込むファイルのパス
- 処理　パスを正規化してアイテムの定義を再読み込みする。
- 戻り値　boolean 読み込み処理の成否。
- 注意　同じファイルを強制的に読み直すには ReloadItemData を使う。

<a id="stgFunction-SaveCommonDataAreaToReplayFile"></a>

## SaveCommonDataAreaToReplayFile

- 書式　`SaveCommonDataAreaToReplayFile(area)`
- `area`（string）共通データの領域名
- 処理　指定領域のデータをステージのリプレイ情報に登録する。
- 戻り値　boolean 登録時true、領域不在ならfalse。
- 注意　再生中はエラー。即時にディスクへ書き込む処理は行わない。
- 使用例　`SaveCommonDataAreaToReplayFile("run")`

<a id="stgFunction-SetDefaultBonusItemEnable"></a>

## SetDefaultBonusItemEnable

- 書式　`SetDefaultBonusItemEnable(enabled)`
- `enabled`（boolean）有効ならtrue
- 処理　標準ボーナスアイテムの使用を切り替える。
- 戻り値　返却なし
- 注意　アイテム管理全体の設定。

<a id="stgFunction-SetForbidPlayerShot"></a>

## SetForbidPlayerShot

- 書式　`SetForbidPlayerShot(forbid)`
- `forbid`（boolean）禁止するならtrue
- 処理　自機のショット発射禁止フラグを設定する。
- 戻り値　返却なし
- 注意　自機がないときは何もしない。falseでこの禁止を解除する。
- 使用例　`SetForbidPlayerShot(true)`

<a id="stgFunction-SetForbidPlayerSpell"></a>

## SetForbidPlayerSpell

- 書式　`SetForbidPlayerSpell(forbid)`
- `forbid`（boolean）禁止するならtrue
- 処理　自機のスペル発動禁止フラグを設定する。
- 戻り値　返却なし
- 注意　自機がないときは何もしない。falseでこの禁止を解除する。
- 使用例　`SetForbidPlayerSpell(false)`

<a id="stgFunction-SetItemRenderPriorityI"></a>

## SetItemRenderPriorityI

- 書式　`SetItemRenderPriorityI(priority)`
- `priority`（real）描画優先度（0始まりの整数）
- 処理　アイテムの描画優先度を指定する。
- 戻り値　返却なし
- 注意　負数または描画区分数以上は無視する。

<a id="stgFunction-SetPlayerAutoItemCollectLine"></a>

## SetPlayerAutoItemCollectLine

- 書式　`SetPlayerAutoItemCollectLine(y)`
- `y`（real）一括回収ラインのY座標（px、整数）
- 処理　自機のY座標が指定値以下のときに上部回収を有効にする。
- 戻り値　返却なし
- 注意　自機がない場合や整数変換に失敗した場合は変更しない。負数でラインによる回収を無効にする。
- 使用例　`SetPlayerAutoItemCollectLine(100)`

<a id="stgFunction-SetPlayerClip"></a>

## SetPlayerClip

- 書式　`SetPlayerClip(left, top, right, bottom)`
- `left`（real）左端（px、整数）
- `top`（real）上端（px、整数）
- `right`（real）右端（px、整数）
- `bottom`（real）下端（px、整数）
- 処理　自機の移動可能範囲を設定する。
- 戻り値　返却なし
- 注意　自機がない場合や整数変換に失敗した場合は変更しない。右端と下端には座標を渡す。
- 使用例　`SetPlayerClip(8, 8, 376, 440)`

<a id="stgFunction-SetPlayerDownStateFrame"></a>

## SetPlayerDownStateFrame

- 書式　`SetPlayerDownStateFrame(frames)`
- `frames`（real）撃墜状態の設定フレーム数（整数）
- 処理　自機の撃墜状態の設定フレーム数を上書きする。
- 戻り値　返却なし
- 注意　自機がない場合や整数変換に失敗した場合は変更しない。

<a id="stgFunction-SetPlayerInvincibilityFrame"></a>

## SetPlayerInvincibilityFrame

- 書式　`SetPlayerInvincibilityFrame(frames)`
- `frames`（real）無敵時間の残りフレーム数（整数）
- 処理　自機の無敵時間の残りフレーム数を上書きする。
- 戻り値　返却なし
- 注意　自機がない場合や整数変換に失敗した場合は変更しない。
- 使用例　`SetPlayerInvincibilityFrame(120)`

<a id="stgFunction-SetPlayerLife"></a>

## SetPlayerLife

- 書式　`SetPlayerLife(amount)`
- `amount`（real）残機数
- 処理　自機の残機数を上書きする。
- 戻り値　返却なし
- 注意　自機がないときは何もしない。

<a id="stgFunction-SetPlayerPower"></a>

## SetPlayerPower

- 書式　`SetPlayerPower(amount)`
- `amount`（real）パワー
- 処理　自機のパワーを上書きする。
- 戻り値　返却なし
- 注意　自機がないときは何もしない。

<a id="stgFunction-SetPlayerRebirthFrame"></a>

## SetPlayerRebirthFrame

- 書式　`SetPlayerRebirthFrame(frames)`
- `frames`（real）喰らいボムの受付フレーム数（整数）
- 処理　自機の喰らいボムの受付フレーム数を上書きする。初期値も同時に変更する。
- 戻り値　返却なし
- 注意　自機がない場合や整数変換に失敗した場合は変更しない。
- 使用例　`SetPlayerRebirthFrame(12)`

<a id="stgFunction-SetPlayerRebirthLossFrame"></a>

## SetPlayerRebirthLossFrame

- 書式　`SetPlayerRebirthLossFrame(frames)`
- `frames`（real）減少フレーム数（整数）
- 処理　被弾中のスペル成功時に喰らいボム受付時間から引く量を設定する。
- 戻り値　返却なし
- 注意　自機がない場合や整数変換に失敗した場合は変更しない。減算結果は0以上になる。

<a id="stgFunction-SetPlayerSpeed"></a>

## SetPlayerSpeed

- 書式　`SetPlayerSpeed(fast, slow)`
- `fast`（real）高速時の速度（px/フレーム）
- `slow`（real）低速時の速度（px/フレーム）
- 処理　自機の高速・低速移動の速度を設定する。
- 戻り値　返却なし
- 注意　自機がないときは何もしない。
- 使用例　`SetPlayerSpeed(5, 2)`

<a id="stgFunction-SetPlayerSpell"></a>

## SetPlayerSpell

- 書式　`SetPlayerSpell(amount)`
- `amount`（real）残りスペル数
- 処理　自機の残りスペル数を上書きする。
- 戻り値　返却なし
- 注意　自機がないときは何もしない。

<a id="stgFunction-SetShotAutoDeleteClip"></a>

## SetShotAutoDeleteClip

- 書式　`SetShotAutoDeleteClip(left, top, right, bottom)`
- `left`（real）左の余白（px、整数）
- `top`（real）上の余白（px、整数）
- `right`（real）右の余白（px、整数）
- `bottom`（real）下の余白（px、整数）
- 処理　ステージ枠を基準に弾の自動削除範囲を設定する。左と上は符号を反転し、右と下は幅と高さに加算する。
- 戻り値　返却なし
- 注意　整数変換できなければ何もしない。左と上には−2147483648を指定できない。
- 使用例　`SetShotAutoDeleteClip(32, 32, 32, 32)`

<a id="stgFunction-SetShotIntersectionCircle"></a>

## SetShotIntersectionCircle

- 書式　`SetShotIntersectionCircle(x, y, radius)`
- `x`（real）中心X（px、整数）
- `y`（real）中心Y（px、整数）
- `radius`（real）半径（px、整数）
- 処理　個別の弾に結び付けず、円の当たり判定を登録する。
- 戻り値　返却なし
- 注意　整数変換できなければ何もしない。自機スクリプトでは自機弾、それ以外では敵弾になる。

<a id="stgFunction-SetShotIntersectionLine"></a>

## SetShotIntersectionLine

- 書式　`SetShotIntersectionLine(x1, y1, x2, y2, width)`
- `x1`（real）始点X（px、整数）
- `y1`（real）始点Y（px、整数）
- `x2`（real）終点X（px、整数）
- `y2`（real）終点Y（px、整数）
- `width`（real）判定幅（px、整数）
- 処理　個別の弾に結び付けず、線分の当たり判定を登録する。
- 戻り値　返却なし
- 注意　整数変換できなければ何もしない。自機スクリプトでは自機弾、それ以外では敵弾になる。

<a id="stgFunction-SetShotRenderPriorityI"></a>

## SetShotRenderPriorityI

- 書式　`SetShotRenderPriorityI(priority)`
- `priority`（real）描画優先度（0始まりの整数）
- 処理　弾の描画優先度を指定する。
- 戻り値　返却なし
- 注意　負数または描画区分数以上は無視する。

<a id="stgFunction-SetStgFrame"></a>

## SetStgFrame

- 書式　`SetStgFrame(left, top, right, bottom, minPriority, maxPriority)`
- `left`（real）左端（px、整数）
- `top`（real）上端（px、整数）
- `right`（real）右端（px、整数）
- `bottom`（real）下端（px、整数）
- `minPriority`（real）描画優先度の下限（整数）
- `maxPriority`（real）描画優先度の上限（整数）
- 処理　ステージ描画矩形とその適用優先度の範囲を更新する。
- 戻り値　返却なし
- 注意　整数変換できなければ何もしない。幅や高さの差が符号付き32ビットに収まらない場合も無視する。
- 使用例　`SetStgFrame(32, 16, 416, 464, 20, 80)`

<a id="stgFunction-StartItemScript"></a>

## StartItemScript

- 書式　`StartItemScript(path)`
- `path`（string）読み込むファイルのパス
- 処理　アイテムスクリプトを読み込んで開始し、IDを管理側に記録する。
- 戻り値　返却なし
- 注意　既に開始済みならエラー。

<a id="stgFunction-StartShotScript"></a>

## StartShotScript

- 書式　`StartShotScript(path)`
- `path`（string）読み込むファイルのパス
- 処理　弾スクリプトを読み込んで開始し、IDを管理側に記録する。
- 戻り値　返却なし
- 注意　既に開始済みならエラー。

<a id="stgFunction-StartSlow"></a>

## StartSlow

- 書式　`StartSlow(target, fps)`
- `target`（任意）対象指定（現実装では無視）
- `fps`（real）目標FPS（整数、1～60に制限）
- 処理　全体に擬似スローを設定する。自機スクリプトとそれ以外で設定を別々に保持する。
- 戻り値　返却なし
- 注意　整数変換できなければ何もしない。同じ側から再指定すると上書きする。

<a id="stgFunction-StopSlow"></a>

## StopSlow

- 書式　`StopSlow(target)`
- `target`（任意）対象指定（現実装では無視）
- 処理　呼び出し元の側に登録した全体の擬似スローを解除する。
- 戻り値　返却なし
- 注意　もう一方の側の設定は解除しない。
