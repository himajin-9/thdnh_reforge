# ゲームオブジェクト操作

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`ObjCol_GetIntersectedCount`](#stgFunction-ObjCol_GetIntersectedCount)
- [`ObjCol_GetListOfIntersectedEnemyID`](#stgFunction-ObjCol_GetListOfIntersectedEnemyID)
- [`ObjCol_IsIntersected`](#stgFunction-ObjCol_IsIntersected)
- [`ObjCrLaser_SetTipDecrement`](#stgFunction-ObjCrLaser_SetTipDecrement)
- [`ObjEnemyBossScene_Add`](#stgFunction-ObjEnemyBossScene_Add)
- [`ObjEnemyBossScene_Create`](#stgFunction-ObjEnemyBossScene_Create)
- [`ObjEnemyBossScene_GetInfo`](#stgFunction-ObjEnemyBossScene_GetInfo)
- [`ObjEnemyBossScene_LoadInThread`](#stgFunction-ObjEnemyBossScene_LoadInThread)
- [`ObjEnemyBossScene_Regist`](#stgFunction-ObjEnemyBossScene_Regist)
- [`ObjEnemyBossScene_SetSpellTimer`](#stgFunction-ObjEnemyBossScene_SetSpellTimer)
- [`ObjEnemyBossScene_StartSpell`](#stgFunction-ObjEnemyBossScene_StartSpell)
- [`ObjEnemy_AddIntersectionCircleA`](#stgFunction-ObjEnemy_AddIntersectionCircleA)
- [`ObjEnemy_AddLife`](#stgFunction-ObjEnemy_AddLife)
- [`ObjEnemy_Create`](#stgFunction-ObjEnemy_Create)
- [`ObjEnemy_GetInfo`](#stgFunction-ObjEnemy_GetInfo)
- [`ObjEnemy_Regist`](#stgFunction-ObjEnemy_Regist)
- [`ObjEnemy_SetDamageRate`](#stgFunction-ObjEnemy_SetDamageRate)
- [`ObjEnemy_SetIntersectionCircleToPlayer`](#stgFunction-ObjEnemy_SetIntersectionCircleToPlayer)
- [`ObjEnemy_SetIntersectionCircleToShot`](#stgFunction-ObjEnemy_SetIntersectionCircleToShot)
- [`ObjEnemy_SetLife`](#stgFunction-ObjEnemy_SetLife)
- [`ObjItem_Create`](#stgFunction-ObjItem_Create)
- [`ObjItem_GetInfo`](#stgFunction-ObjItem_GetInfo)
- [`ObjItem_Regist`](#stgFunction-ObjItem_Regist)
- [`ObjItem_SetAutoCollectEnable`](#stgFunction-ObjItem_SetAutoCollectEnable)
- [`ObjItem_SetDefinedMovePatternA1`](#stgFunction-ObjItem_SetDefinedMovePatternA1)
- [`ObjItem_SetItemID`](#stgFunction-ObjItem_SetItemID)
- [`ObjItem_SetRenderScoreEnable`](#stgFunction-ObjItem_SetRenderScoreEnable)
- [`ObjLaser_GetIntersectionWidth`](#stgFunction-ObjLaser_GetIntersectionWidth)
- [`ObjLaser_GetLength`](#stgFunction-ObjLaser_GetLength)
- [`ObjLaser_GetRenderWidth`](#stgFunction-ObjLaser_GetRenderWidth)
- [`ObjLaser_SetGrazeInvalidFrame`](#stgFunction-ObjLaser_SetGrazeInvalidFrame)
- [`ObjLaser_SetIntersectionWidth`](#stgFunction-ObjLaser_SetIntersectionWidth)
- [`ObjLaser_SetInvalidLength`](#stgFunction-ObjLaser_SetInvalidLength)
- [`ObjLaser_SetItemDistance`](#stgFunction-ObjLaser_SetItemDistance)
- [`ObjLaser_SetLength`](#stgFunction-ObjLaser_SetLength)
- [`ObjLaser_SetRenderWidth`](#stgFunction-ObjLaser_SetRenderWidth)
- [`ObjMove_AddPatternA1`](#stgFunction-ObjMove_AddPatternA1)
- [`ObjMove_AddPatternA2`](#stgFunction-ObjMove_AddPatternA2)
- [`ObjMove_AddPatternA3`](#stgFunction-ObjMove_AddPatternA3)
- [`ObjMove_AddPatternA4`](#stgFunction-ObjMove_AddPatternA4)
- [`ObjMove_AddPatternB1`](#stgFunction-ObjMove_AddPatternB1)
- [`ObjMove_AddPatternB2`](#stgFunction-ObjMove_AddPatternB2)
- [`ObjMove_AddPatternB3`](#stgFunction-ObjMove_AddPatternB3)
- [`ObjMove_GetAngle`](#stgFunction-ObjMove_GetAngle)
- [`ObjMove_GetSpeed`](#stgFunction-ObjMove_GetSpeed)
- [`ObjMove_GetX`](#stgFunction-ObjMove_GetX)
- [`ObjMove_GetY`](#stgFunction-ObjMove_GetY)
- [`ObjMove_SetAcceleration`](#stgFunction-ObjMove_SetAcceleration)
- [`ObjMove_SetAngle`](#stgFunction-ObjMove_SetAngle)
- [`ObjMove_SetAngularVelocity`](#stgFunction-ObjMove_SetAngularVelocity)
- [`ObjMove_SetDestAtFrame`](#stgFunction-ObjMove_SetDestAtFrame)
- [`ObjMove_SetDestAtSpeed`](#stgFunction-ObjMove_SetDestAtSpeed)
- [`ObjMove_SetDestAtWeight`](#stgFunction-ObjMove_SetDestAtWeight)
- [`ObjMove_SetMaxSpeed`](#stgFunction-ObjMove_SetMaxSpeed)
- [`ObjMove_SetPosition`](#stgFunction-ObjMove_SetPosition)
- [`ObjMove_SetSpeed`](#stgFunction-ObjMove_SetSpeed)
- [`ObjMove_SetX`](#stgFunction-ObjMove_SetX)
- [`ObjMove_SetY`](#stgFunction-ObjMove_SetY)
- [`ObjPlayer_AddIntersectionCircleA1`](#stgFunction-ObjPlayer_AddIntersectionCircleA1)
- [`ObjPlayer_AddIntersectionCircleA2`](#stgFunction-ObjPlayer_AddIntersectionCircleA2)
- [`ObjPlayer_ClearIntersection`](#stgFunction-ObjPlayer_ClearIntersection)
- [`ObjShot_AddShotA1`](#stgFunction-ObjShot_AddShotA1)
- [`ObjShot_AddShotA2`](#stgFunction-ObjShot_AddShotA2)
- [`ObjShot_Create`](#stgFunction-ObjShot_Create)
- [`ObjShot_FadeDelete`](#stgFunction-ObjShot_FadeDelete)
- [`ObjShot_GetDamage`](#stgFunction-ObjShot_GetDamage)
- [`ObjShot_GetDelay`](#stgFunction-ObjShot_GetDelay)
- [`ObjShot_GetImageID`](#stgFunction-ObjShot_GetImageID)
- [`ObjShot_GetPenetration`](#stgFunction-ObjShot_GetPenetration)
- [`ObjShot_IsSpellResist`](#stgFunction-ObjShot_IsSpellResist)
- [`ObjShot_Regist`](#stgFunction-ObjShot_Regist)
- [`ObjShot_SetAutoDelete`](#stgFunction-ObjShot_SetAutoDelete)
- [`ObjShot_SetDamage`](#stgFunction-ObjShot_SetDamage)
- [`ObjShot_SetDelay`](#stgFunction-ObjShot_SetDelay)
- [`ObjShot_SetDeleteFrame`](#stgFunction-ObjShot_SetDeleteFrame)
- [`ObjShot_SetEraseShot`](#stgFunction-ObjShot_SetEraseShot)
- [`ObjShot_SetGraphic`](#stgFunction-ObjShot_SetGraphic)
- [`ObjShot_SetIntersectionCircleA1`](#stgFunction-ObjShot_SetIntersectionCircleA1)
- [`ObjShot_SetIntersectionCircleA2`](#stgFunction-ObjShot_SetIntersectionCircleA2)
- [`ObjShot_SetIntersectionEnable`](#stgFunction-ObjShot_SetIntersectionEnable)
- [`ObjShot_SetIntersectionLine`](#stgFunction-ObjShot_SetIntersectionLine)
- [`ObjShot_SetItemChange`](#stgFunction-ObjShot_SetItemChange)
- [`ObjShot_SetPenetration`](#stgFunction-ObjShot_SetPenetration)
- [`ObjShot_SetSourceBlendType`](#stgFunction-ObjShot_SetSourceBlendType)
- [`ObjShot_SetSpellFactor`](#stgFunction-ObjShot_SetSpellFactor)
- [`ObjShot_SetSpellResist`](#stgFunction-ObjShot_SetSpellResist)
- [`ObjShot_ToItem`](#stgFunction-ObjShot_ToItem)
- [`ObjStLaser_GetAngle`](#stgFunction-ObjStLaser_GetAngle)
- [`ObjStLaser_SetAngle`](#stgFunction-ObjStLaser_SetAngle)
- [`ObjStLaser_SetSource`](#stgFunction-ObjStLaser_SetSource)
- [`ObjSpell_Create`](#stgPlayerFunction-ObjSpell_Create)
- [`ObjSpell_Regist`](#stgPlayerFunction-ObjSpell_Regist)
- [`ObjSpell_SetDamage`](#stgPlayerFunction-ObjSpell_SetDamage)
- [`ObjSpell_SetEraseShot`](#stgPlayerFunction-ObjSpell_SetEraseShot)
- [`ObjSpell_SetIntersectionCircle`](#stgPlayerFunction-ObjSpell_SetIntersectionCircle)
- [`ObjSpell_SetIntersectionLine`](#stgPlayerFunction-ObjSpell_SetIntersectionLine)
- [`ObjSpell_SetPenetration`](#stgPlayerFunction-ObjSpell_SetPenetration)

<a id="stgFunction-ObjCol_GetIntersectedCount"></a>

## ObjCol_GetIntersectedCount（引数：1）

- 書式　`ObjCol_GetIntersectedCount(id)`

**引数**

1. `id`（real）衝突判定を持つオブジェクトID

- 処理　衝突相手の記録リストの要素数を調べる。
- 戻り値　real 件数。対象無効なら0。
- 注意　敵以外の相手も含む。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjCol_GetIntersectedCount)

---

<a id="stgFunction-ObjCol_GetListOfIntersectedEnemyID"></a>

## ObjCol_GetListOfIntersectedEnemyID（引数：1）

- 書式　`ObjCol_GetListOfIntersectedEnemyID(id)`

**引数**

1. `id`（real）衝突判定を持つオブジェクトID

- 処理　記録された衝突相手を現在も参照可能な敵に絞り込む。
- 戻り値　real配列 敵ID一覧。有効な対象で該当なしなら空配列。
- 注意　対象自体が無効なら値なし。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjCol_GetListOfIntersectedEnemyID)

---

<a id="stgFunction-ObjCol_IsIntersected"></a>

## ObjCol_IsIntersected（引数：1）

- 書式　`ObjCol_IsIntersected(id)`

**引数**

1. `id`（real）衝突判定を持つオブジェクトID

- 処理　対象の衝突フラグを調べる。
- 戻り値　boolean 衝突していればtrue。対象が無効なら値なし。
- 注意　新たに衝突判定を計算する処理はない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjCol_IsIntersected)

---

<a id="stgFunction-ObjCrLaser_SetTipDecrement"></a>

## ObjCrLaser_SetTipDecrement（引数：2）

- 書式　`ObjCrLaser_SetTipDecrement(id, ratio)`

**引数**

1. `id`（real）曲線レーザーID
2. `ratio`（real）端の減衰率（0～1）

- 処理　端の透明度に使う減衰率を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。範囲外は0～1に制限する。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjCrLaser_SetTipDecrement)

---

<a id="stgFunction-ObjEnemy_AddIntersectionCircleA"></a>

## ObjEnemy_AddIntersectionCircleA（引数：4）

- 書式　`ObjEnemy_AddIntersectionCircleA(id, x, y, radius)`

**引数**

1. `id`（real）敵オブジェクトID
2. `x`（real）中心X（px、整数）
3. `y`（real）中心Y（px、整数）
4. `radius`（real）判定半径（px）

- 処理　敵に追従する相対位置の円を追加する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。中心座標は敵からの相対値。
- 使用例　`ObjEnemy_AddIntersectionCircleA(id, 0, 0, 12)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjEnemy_AddIntersectionCircleA)

---

<a id="stgFunction-ObjEnemy_AddLife"></a>

## ObjEnemy_AddLife（引数：2）

- 書式　`ObjEnemy_AddLife(id, delta)`

**引数**

1. `id`（real）敵オブジェクトID
2. `delta`（real）体力の増減量

- 処理　体力に増減量を加算し、負の結果を0に戻す。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。減らすには負の値を渡す。
- 使用例　`ObjEnemy_AddLife(id, -10)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjEnemy_AddLife)

---

<a id="stgFunction-ObjEnemy_Create"></a>

## ObjEnemy_Create（引数：1）

- 書式　`ObjEnemy_Create(kind)`

**引数**

1. `kind`（real）OBJ_ENEMY または OBJ_ENEMY_BOSS

- 処理　通常敵は非アクティブな状態で作成する。ボスは進行中のシーンから次の敵IDを取得する。
- 戻り値　real 敵ID。未対応の種類や通常敵の登録失敗なら−1。
- 注意　ボスシーン未作成やボスの割当数超過はエラー。
- 使用例　`ObjEnemy_Create(OBJ_ENEMY)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjEnemy_Create)

---

<a id="stgFunction-ObjEnemy_GetInfo"></a>

## ObjEnemy_GetInfo（引数：2）

- 書式　`ObjEnemy_GetInfo(id, info)`

**引数**

1. `id`（real）敵オブジェクトID
2. `info`（real）取得項目の整数定数

- 処理　敵の状態を調べる。
- 戻り値　real INFO_LIFE は体力、INFO_DAMAGE_RATE_SHOT と INFO_DAMAGE_RATE_SPELL は被ダメージ率（%）、INFO_SHOT_HIT_COUNT は自機弾の命中数。
- 注意　対象不在なら既知項目は0。未知の項目は値なし。項目の整数変換失敗はエラー。
- 使用例　`ObjEnemy_GetInfo(id, INFO_LIFE)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjEnemy_GetInfo)

---

<a id="stgFunction-ObjEnemy_Regist"></a>

## ObjEnemy_Regist（引数：1）

- 書式　`ObjEnemy_Regist(id)`

**引数**

1. `id`（real）敵オブジェクトID

- 処理　敵を管理リストに追加して有効化する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjEnemy_Regist)

---

<a id="stgFunction-ObjEnemy_SetDamageRate"></a>

## ObjEnemy_SetDamageRate（引数：3）

- 書式　`ObjEnemy_SetDamageRate(id, shot, spell)`

**引数**

1. `id`（real）敵オブジェクトID
2. `shot`（real）通常弾の被ダメージ率（%）
3. `spell`（real）スペルの被ダメージ率（%）

- 処理　ダメージに掛ける割合を種類別に設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。100が等倍。スペル扱いの弾には第3引数を使う。
- 使用例　`ObjEnemy_SetDamageRate(id, 100, 50)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjEnemy_SetDamageRate)

---

<a id="stgFunction-ObjEnemy_SetIntersectionCircleToPlayer"></a>

## ObjEnemy_SetIntersectionCircleToPlayer（引数：4）

- 書式　`ObjEnemy_SetIntersectionCircleToPlayer(id, x, y, radius)`

**引数**

1. `id`（real）敵オブジェクトID
2. `x`（real）中心X（px、整数）
3. `y`（real）中心Y（px、整数）
4. `radius`（real）判定半径（px）

- 処理　自機との接触判定に使う円を登録する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。中心座標はステージ内の位置。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjEnemy_SetIntersectionCircleToPlayer)

---

<a id="stgFunction-ObjEnemy_SetIntersectionCircleToShot"></a>

## ObjEnemy_SetIntersectionCircleToShot（引数：4）

- 書式　`ObjEnemy_SetIntersectionCircleToShot(id, x, y, radius)`

**引数**

1. `id`（real）敵オブジェクトID
2. `x`（real）中心X（px、整数）
3. `y`（real）中心Y（px、整数）
4. `radius`（real）判定半径（px）

- 処理　弾との衝突判定に使う円を登録する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。中心座標はステージ内の位置。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjEnemy_SetIntersectionCircleToShot)

---

<a id="stgFunction-ObjEnemy_SetLife"></a>

## ObjEnemy_SetLife（引数：2）

- 書式　`ObjEnemy_SetLife(id, life)`

**引数**

1. `id`（real）敵オブジェクトID
2. `life`（real）体力

- 処理　体力を指定値で上書きする。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。加算とは異なり0への下限制限は行わない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjEnemy_SetLife)

---

<a id="stgFunction-ObjEnemyBossScene_Add"></a>

## ObjEnemyBossScene_Add（引数：3）

- 書式　`ObjEnemyBossScene_Add(id, step, path)`

**引数**

1. `id`（real）ボスシーンID
2. `step`（real）段階番号（0～65535）
3. `path`（string）読み込むファイルのパス

- 処理　パスを正規化し、ボスシーンの指定段階にスクリプト情報を追加する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。非負の番号は小数部を切り捨てる。範囲外なら追加しない。
- 使用例　`ObjEnemyBossScene_Add(id, 0, "boss.txt")`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjEnemyBossScene_Add)

---

<a id="stgFunction-ObjEnemyBossScene_Create"></a>

## ObjEnemyBossScene_Create（引数：0）

- 書式　`ObjEnemyBossScene_Create()`

**引数：** なし


- 処理　メインスレッドで非アクティブなボスシーンを作成する。
- 戻り値　real ボスシーンID。失敗なら−1。
- 注意　登録には ObjEnemyBossScene_Regist を使う。
- 使用例　`ObjEnemyBossScene_Create()`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjEnemyBossScene_Create)

---

<a id="stgFunction-ObjEnemyBossScene_GetInfo"></a>

## ObjEnemyBossScene_GetInfo（引数：2）

- 書式　`ObjEnemyBossScene_GetInfo(id, info)`

**引数**

1. `id`（real）ボスシーンID
2. `info`（real）取得項目の整数定数

- 処理　ボスシーンと進行中の段階を参照する。INFO_TIMER は残り秒数（整数、負のタイマーは99）、INFO_TIMERF と INFO_ORGTIMERF は残りと初期フレーム数。INFO_SPELL_SCORE は現得点。INFO_REMAIN_STEP_COUNT は現在より後の段階数。INFO_ACTIVE_STEP_LIFE_COUNT、INFO_ACTIVE_STEP_TOTAL_MAX_LIFE、INFO_ACTIVE_STEP_TOTAL_LIFE は現在段階の体力区分数、最大体力合計、残り体力合計。INFO_CURRENT_LIFE と INFO_CURRENT_LIFE_MAX は現在区分の残りと最大体力。INFO_PLAYER_SHOOTDOWN_COUNT と INFO_PLAYER_SPELL_COUNT は被撃墜数とスペル使用数。
- 戻り値　上記はreal。INFO_IS_SPELL、INFO_IS_LAST_SPELL、INFO_IS_DURABLE_SPELL は各スペル種別、INFO_IS_LAST_STEP は後続段階なしで現在段階の総体力が0かを返すboolean。INFO_ACTIVE_STEP_LIFE_RATE_LIST は最大体力の累積比率のreal配列。
- 注意　シーン無効なら型ごとに0、false、空配列。未知の項目は値なし。項目の整数変換失敗はエラー。
- 使用例　`ObjEnemyBossScene_GetInfo(id, INFO_TIMERF)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjEnemyBossScene_GetInfo)

---

<a id="stgFunction-ObjEnemyBossScene_LoadInThread"></a>

## ObjEnemyBossScene_LoadInThread（引数：1）

- 書式　`ObjEnemyBossScene_LoadInThread(id)`

**引数**

1. `id`（real）ボスシーンID

- 処理　シーンに登録した全スクリプトを別スレッドで読み込むよう要求する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。この呼び出しは読込完了を保証しない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjEnemyBossScene_LoadInThread)

---

<a id="stgFunction-ObjEnemyBossScene_Regist"></a>

## ObjEnemyBossScene_Regist（引数：1）

- 書式　`ObjEnemyBossScene_Regist(id)`

**引数**

1. `id`（real）ボスシーンID

- 処理　敵管理側にボスシーンを登録し、有効化する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjEnemyBossScene_Regist)

---

<a id="stgFunction-ObjEnemyBossScene_SetSpellTimer"></a>

## ObjEnemyBossScene_SetSpellTimer（引数：2）

- 書式　`ObjEnemyBossScene_SetSpellTimer(id, frames)`

**引数**

1. `id`（real）ボスシーンID
2. `frames`（real）残りフレーム数（60で1秒）

- 処理　進行中のスペルタイマーを更新する。
- 戻り値　返却なし
- 注意　進行中のデータがなければ何もしない。負数またはNaNは−1で計時停止。非負値は最大2147483647に制限し小数部を落とす。
- 使用例　`ObjEnemyBossScene_SetSpellTimer(id, 1800)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjEnemyBossScene_SetSpellTimer)

---

<a id="stgFunction-ObjEnemyBossScene_StartSpell"></a>

## ObjEnemyBossScene_StartSpell（引数：1）

- 書式　`ObjEnemyBossScene_StartSpell(id)`

**引数**

1. `id`（real）ボスシーンID

- 処理　進行中のデータをスペル扱いにし、EV_START_BOSS_SPELL を一括通知する。
- 戻り値　返却なし
- 注意　進行中のデータがなければ何もしない。
- 使用例　`ObjEnemyBossScene_StartSpell(id)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjEnemyBossScene_StartSpell)

---

<a id="stgFunction-ObjItem_Create"></a>

## ObjItem_Create（引数：1）

- 書式　`ObjItem_Create(kind)`

**引数**

1. `kind`（real）アイテム種別（整数）

- 処理　メインスレッドでユーザーアイテムを非アクティブな状態で生成する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　ITEM_USER 以外は−1。設定後に ObjItem_Regist を使う。
- 使用例　`ObjItem_Create(ITEM_USER)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjItem_Create)

---

<a id="stgFunction-ObjItem_GetInfo"></a>

## ObjItem_GetInfo（引数：2）

- 書式　`ObjItem_GetInfo(id, info)`

**引数**

1. `id`（real）アイテムID
2. `info`（real）INFO_ITEM_SCORE

- 処理　アイテムに設定された得点を取得する。
- 戻り値　real 得点。存在しない対象の得点は0。
- 注意　取得項目が整数変換できなければエラー。未定義の整数なら値なし。
- 使用例　`ObjItem_GetInfo(id, INFO_ITEM_SCORE)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjItem_GetInfo)

---

<a id="stgFunction-ObjItem_Regist"></a>

## ObjItem_Regist（引数：1）

- 書式　`ObjItem_Regist(id)`

**引数**

1. `id`（real）アイテムID

- 処理　アイテム管理に登録し有効化する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjItem_Regist)

---

<a id="stgFunction-ObjItem_SetAutoCollectEnable"></a>

## ObjItem_SetAutoCollectEnable（引数：2）

- 書式　`ObjItem_SetAutoCollectEnable(id, enabled)`

**引数**

1. `id`（real）アイテムID
2. `enabled`（boolean）有効ならtrue

- 処理　自機への自動移動を許可するか設定する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjItem_SetAutoCollectEnable)

---

<a id="stgFunction-ObjItem_SetDefinedMovePatternA1"></a>

## ObjItem_SetDefinedMovePatternA1（引数：2）

- 書式　`ObjItem_SetDefinedMovePatternA1(id, kind)`

**引数**

1. `id`（real）アイテムID
2. `kind`（real）定義済みのアイテム移動方式（整数）

- 処理　現在の移動を指定したアイテム用移動パターンで置き換える。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjItem_SetDefinedMovePatternA1)

---

<a id="stgFunction-ObjItem_SetItemID"></a>

## ObjItem_SetItemID（引数：2）

- 書式　`ObjItem_SetItemID(id, image)`

**引数**

1. `id`（real）アイテムID
2. `image`（real）ユーザーアイテムの画像ID（整数）

- 処理　ユーザーアイテムの画像IDを変更する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。ユーザーアイテム以外には作用しない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjItem_SetItemID)

---

<a id="stgFunction-ObjItem_SetRenderScoreEnable"></a>

## ObjItem_SetRenderScoreEnable（引数：2）

- 書式　`ObjItem_SetRenderScoreEnable(id, enabled)`

**引数**

1. `id`（real）アイテムID
2. `enabled`（boolean）有効ならtrue

- 処理　取得時の得点表示を許可するか設定する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjItem_SetRenderScoreEnable)

---

<a id="stgFunction-ObjLaser_GetIntersectionWidth"></a>

## ObjLaser_GetIntersectionWidth（引数：1）

- 書式　`ObjLaser_GetIntersectionWidth(id)`

**引数**

1. `id`（real）レーザーID

- 処理　当たり判定幅の内部値を取得する。
- 戻り値　real 当たり判定幅（px）。対象無効なら0。
- 注意　SetIntersectionWidth で12を指定した場合は内部値6を返す。
- 使用例　`ObjLaser_GetIntersectionWidth(id)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjLaser_GetIntersectionWidth)

---

<a id="stgFunction-ObjLaser_GetLength"></a>

## ObjLaser_GetLength（引数：1）

- 書式　`ObjLaser_GetLength(id)`

**引数**

1. `id`（real）レーザーID

- 処理　レーザーの長さの内部値を取得する。
- 戻り値　real レーザーの長さ（px）。対象無効なら0。
- 注意　0は有効な値の場合もある。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjLaser_GetLength)

---

<a id="stgFunction-ObjLaser_GetRenderWidth"></a>

## ObjLaser_GetRenderWidth（引数：1）

- 書式　`ObjLaser_GetRenderWidth(id)`

**引数**

1. `id`（real）レーザーID

- 処理　描画幅の内部値を取得する。
- 戻り値　real 描画幅（px）。対象無効なら0。
- 注意　0は有効な値の場合もある。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjLaser_GetRenderWidth)

---

<a id="stgFunction-ObjLaser_SetGrazeInvalidFrame"></a>

## ObjLaser_SetGrazeInvalidFrame（引数：2）

- 書式　`ObjLaser_SetGrazeInvalidFrame(id, frames)`

**引数**

1. `id`（real）レーザーID
2. `frames`（real）再グレイズまでのフレーム数（整数）

- 処理　グレイズ後の判定を無効にする期間を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjLaser_SetGrazeInvalidFrame)

---

<a id="stgFunction-ObjLaser_SetIntersectionWidth"></a>

## ObjLaser_SetIntersectionWidth（引数：2）

- 書式　`ObjLaser_SetIntersectionWidth(id, width)`

**引数**

1. `id`（real）レーザーID
2. `width`（real）判定幅（px、整数）

- 処理　当たり判定幅を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。2で割り小数部を切り捨てて保持する。
- 使用例　`ObjLaser_SetIntersectionWidth(id, 12)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjLaser_SetIntersectionWidth)

---

<a id="stgFunction-ObjLaser_SetInvalidLength"></a>

## ObjLaser_SetInvalidLength（引数：3）

- 書式　`ObjLaser_SetInvalidLength(id, start, end)`

**引数**

1. `id`（real）レーザーID
2. `start`（real）始端の無効長（px、整数）
3. `end`（real）終端の無効長（px、整数）

- 処理　両端で当たり判定を除外する長さを設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjLaser_SetInvalidLength)

---

<a id="stgFunction-ObjLaser_SetItemDistance"></a>

## ObjLaser_SetItemDistance（引数：2）

- 書式　`ObjLaser_SetItemDistance(id, distance)`

**引数**

1. `id`（real）レーザーID
2. `distance`（real）アイテム配置間隔（px）

- 処理　アイテム変換時の配置間隔を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。長さに対して間隔が小さすぎる場合は変換処理が抑制される。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjLaser_SetItemDistance)

---

<a id="stgFunction-ObjLaser_SetLength"></a>

## ObjLaser_SetLength（引数：2）

- 書式　`ObjLaser_SetLength(id, length)`

**引数**

1. `id`（real）レーザーID
2. `length`（real）長さ（px、整数）

- 処理　レーザーの長さを設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。未設定の両端の無効長は長さの10分の1に初期化する。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjLaser_SetLength)

---

<a id="stgFunction-ObjLaser_SetRenderWidth"></a>

## ObjLaser_SetRenderWidth（引数：2）

- 書式　`ObjLaser_SetRenderWidth(id, width)`

**引数**

1. `id`（real）レーザーID
2. `width`（real）描画幅（px、整数）

- 処理　描画幅を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。判定幅が未設定なら描画幅の4分の1を内部値にする。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjLaser_SetRenderWidth)

---

<a id="stgFunction-ObjMove_AddPatternA1"></a>

## ObjMove_AddPatternA1（引数：4）

- 書式　`ObjMove_AddPatternA1(id, frames, speed, angle)`

**引数**

1. `id`（real）移動オブジェクトID
2. `frames`（real）現在からの待ちフレーム数（0以上の整数）
3. `speed`（real）速度（px/フレーム）
4. `angle`（real）進行方向（度。右が0、下が90）

- 処理　角度方式の移動を予約する。0なら即時に切り替え、同じ時点の予約は後の指定で置き換える。
- 戻り値　返却なし
- 注意　対象無効・整数変換失敗時は予約しない。速度と方向に−16777216を指定すると切替時の値を引き継ぐ。
- 使用例　`ObjMove_AddPatternA1(id, frames, speed, angle)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_AddPatternA1)

---

<a id="stgFunction-ObjMove_AddPatternA2"></a>

## ObjMove_AddPatternA2（引数：7）

- 書式　`ObjMove_AddPatternA2(id, frames, speed, angle, accel, omega, limit)`

**引数**

1. `id`（real）移動オブジェクトID
2. `frames`（real）現在からの待ちフレーム数（0以上の整数）
3. `speed`（real）速度（px/フレーム）
4. `angle`（real）進行方向（度。右が0、下が90）
5. `accel`（real）加速度（px/フレーム²）
6. `omega`（real）角速度（度/フレーム）
7. `limit`（real）正加速時の上限、負加速時の下限（px/フレーム）

- 処理　角度方式の移動を予約する。0なら即時に切り替え、同じ時点の予約は後の指定で置き換える。
- 戻り値　返却なし
- 注意　対象無効・整数変換失敗時は予約しない。速度と方向に−16777216を指定すると切替時の値を引き継ぐ。
- 使用例　`ObjMove_AddPatternA2(id, frames, speed, angle, accel, omega, limit)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_AddPatternA2)

---

<a id="stgFunction-ObjMove_AddPatternA3"></a>

## ObjMove_AddPatternA3（引数：8）

- 書式　`ObjMove_AddPatternA3(id, frames, speed, angle, accel, omega, limit, graphic)`

**引数**

1. `id`（real）移動オブジェクトID
2. `frames`（real）現在からの待ちフレーム数（0以上の整数）
3. `speed`（real）速度（px/フレーム）
4. `angle`（real）進行方向（度。右が0、下が90）
5. `accel`（real）加速度（px/フレーム²）
6. `omega`（real）角速度（度/フレーム）
7. `limit`（real）正加速時の上限、負加速時の下限（px/フレーム）
8. `graphic`（real）弾画像ID（32ビット整数）

- 処理　角度方式の移動を予約する。0なら即時に切り替え、同じ時点の予約は後の指定で置き換える。
- 戻り値　返却なし
- 注意　対象無効・整数変換失敗時は予約しない。速度と方向に−16777216を指定すると切替時の値を引き継ぐ。
- 使用例　`ObjMove_AddPatternA3(id, frames, speed, angle, accel, omega, limit, graphic)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_AddPatternA3)

---

<a id="stgFunction-ObjMove_AddPatternA4"></a>

## ObjMove_AddPatternA4（引数：9）

- 書式　`ObjMove_AddPatternA4(id, frames, speed, angle, accel, omega, limit, relative, graphic)`

**引数**

1. `id`（real）移動オブジェクトID
2. `frames`（real）現在からの待ちフレーム数（0以上の整数）
3. `speed`（real）速度（px/フレーム）
4. `angle`（real）進行方向（度。右が0、下が90）
5. `accel`（real）加速度（px/フレーム²）
6. `omega`（real）角速度（度/フレーム）
7. `limit`（real）正加速時の上限、負加速時の下限（px/フレーム）
8. `relative`（real）基準となる移動オブジェクトID
9. `graphic`（real）弾画像ID（32ビット整数）

- 処理　角度方式の移動を予約する。0なら即時に切り替え、同じ時点の予約は後の指定で置き換える。最初の移動時に基準対象があれば、その方向を指定角に加算する。
- 戻り値　返却なし
- 注意　対象無効・整数変換失敗時は予約しない。速度と方向に−16777216を指定すると切替時の値を引き継ぐ。
- 使用例　`ObjMove_AddPatternA4(id, frames, speed, angle, accel, omega, limit, relative, graphic)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_AddPatternA4)

---

<a id="stgFunction-ObjMove_AddPatternB1"></a>

## ObjMove_AddPatternB1（引数：4）

- 書式　`ObjMove_AddPatternB1(id, frames, vx, vy)`

**引数**

1. `id`（real）移動オブジェクトID
2. `frames`（real）現在からの待ちフレーム数（0以上の整数）
3. `vx`（real）X方向の速度（px/フレーム）
4. `vy`（real）Y方向の速度（px/フレーム）

- 処理　XY方式の移動を予約する。0なら即時に切り替え、同じ時点の予約は後の指定で置き換える。
- 戻り値　返却なし
- 注意　対象無効・整数変換失敗時は予約しない。各軸の速度に−16777216を指定すると切替時の値を引き継ぐ。
- 使用例　`ObjMove_AddPatternB1(id, frames, vx, vy)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_AddPatternB1)

---

<a id="stgFunction-ObjMove_AddPatternB2"></a>

## ObjMove_AddPatternB2（引数：8）

- 書式　`ObjMove_AddPatternB2(id, frames, vx, vy, ax, ay, limitX, limitY)`

**引数**

1. `id`（real）移動オブジェクトID
2. `frames`（real）現在からの待ちフレーム数（0以上の整数）
3. `vx`（real）X方向の速度（px/フレーム）
4. `vy`（real）Y方向の速度（px/フレーム）
5. `ax`（real）X方向の加速度（px/フレーム²）
6. `ay`（real）Y方向の加速度（px/フレーム²）
7. `limitX`（real）X速度の制限値（px/フレーム）
8. `limitY`（real）Y速度の制限値（px/フレーム）

- 処理　XY方式の移動を予約する。0なら即時に切り替え、同じ時点の予約は後の指定で置き換える。
- 戻り値　返却なし
- 注意　対象無効・整数変換失敗時は予約しない。各軸の速度に−16777216を指定すると切替時の値を引き継ぐ。
- 使用例　`ObjMove_AddPatternB2(id, frames, vx, vy, ax, ay, limitX, limitY)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_AddPatternB2)

---

<a id="stgFunction-ObjMove_AddPatternB3"></a>

## ObjMove_AddPatternB3（引数：9）

- 書式　`ObjMove_AddPatternB3(id, frames, vx, vy, ax, ay, limitX, limitY, graphic)`

**引数**

1. `id`（real）移動オブジェクトID
2. `frames`（real）現在からの待ちフレーム数（0以上の整数）
3. `vx`（real）X方向の速度（px/フレーム）
4. `vy`（real）Y方向の速度（px/フレーム）
5. `ax`（real）X方向の加速度（px/フレーム²）
6. `ay`（real）Y方向の加速度（px/フレーム²）
7. `limitX`（real）X速度の制限値（px/フレーム）
8. `limitY`（real）Y速度の制限値（px/フレーム）
9. `graphic`（real）弾画像ID（32ビット整数）

- 処理　XY方式の移動を予約する。0なら即時に切り替え、同じ時点の予約は後の指定で置き換える。
- 戻り値　返却なし
- 注意　対象無効・整数変換失敗時は予約しない。各軸の速度に−16777216を指定すると切替時の値を引き継ぐ。
- 使用例　`ObjMove_AddPatternB3(id, frames, vx, vy, ax, ay, limitX, limitY, graphic)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_AddPatternB3)

---

<a id="stgFunction-ObjMove_GetAngle"></a>

## ObjMove_GetAngle（引数：1）

- 書式　`ObjMove_GetAngle(id)`

**引数**

1. `id`（real）移動オブジェクトID

- 処理　現在の進行方向（度）を取得する。
- 戻り値　real 進行方向（度）。対象が無効なら0。
- 注意　移動パターンがない場合は0。XY方式では atan2 から度に換算する。
- 使用例　`ObjMove_GetAngle(id)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_GetAngle)

---

<a id="stgFunction-ObjMove_GetSpeed"></a>

## ObjMove_GetSpeed（引数：1）

- 書式　`ObjMove_GetSpeed(id)`

**引数**

1. `id`（real）移動オブジェクトID

- 処理　現在の速度（px/フレーム）を取得する。
- 戻り値　real 速度（px/フレーム）。対象が無効なら0。
- 注意　移動パターンがない場合は0。XY方式では速度ベクトルの長さを返す。
- 使用例　`ObjMove_GetSpeed(id)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_GetSpeed)

---

<a id="stgFunction-ObjMove_GetX"></a>

## ObjMove_GetX（引数：1）

- 書式　`ObjMove_GetX(id)`

**引数**

1. `id`（real）移動オブジェクトID

- 処理　現在のX座標（px）を取得する。
- 戻り値　real X座標（px）。対象が無効なら0。
- 注意　0は正当な値でもある。
- 使用例　`ObjMove_GetX(id)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_GetX)

---

<a id="stgFunction-ObjMove_GetY"></a>

## ObjMove_GetY（引数：1）

- 書式　`ObjMove_GetY(id)`

**引数**

1. `id`（real）移動オブジェクトID

- 処理　現在のY座標（px）を取得する。
- 戻り値　real Y座標（px）。対象が無効なら0。
- 注意　0は正当な値でもある。
- 使用例　`ObjMove_GetY(id)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_GetY)

---

<a id="stgFunction-ObjMove_SetAcceleration"></a>

## ObjMove_SetAcceleration（引数：2）

- 書式　`ObjMove_SetAcceleration(id, accel)`

**引数**

1. `id`（real）移動オブジェクトID
2. `accel`（real）加速度（px/フレーム²）

- 処理　移動前に速度に加える加速度を設定する。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。角度方式以外の移動パターンは新しい角度方式に置き換わる。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_SetAcceleration)

---

<a id="stgFunction-ObjMove_SetAngle"></a>

## ObjMove_SetAngle（引数：2）

- 書式　`ObjMove_SetAngle(id, angle)`

**引数**

1. `id`（real）移動オブジェクトID
2. `angle`（real）進行方向（度。右が0、下が90）

- 処理　進行方向を設定する。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。角度方式以外の移動パターンは新しい角度方式に置き換わる。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_SetAngle)

---

<a id="stgFunction-ObjMove_SetAngularVelocity"></a>

## ObjMove_SetAngularVelocity（引数：2）

- 書式　`ObjMove_SetAngularVelocity(id, omega)`

**引数**

1. `id`（real）移動オブジェクトID
2. `omega`（real）角速度（度/フレーム）

- 処理　移動前に進行方向に加える角速度を設定する。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。角度方式以外の移動パターンは新しい角度方式に置き換わる。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_SetAngularVelocity)

---

<a id="stgFunction-ObjMove_SetDestAtFrame"></a>

## ObjMove_SetDestAtFrame（引数：4）

- 書式　`ObjMove_SetDestAtFrame(id, x, y, frames)`

**引数**

1. `id`（real）移動オブジェクトID
2. `x`（real）ステージ内のX座標（px）
3. `y`（real）ステージ内のY座標（px）
4. `frames`（real）到達までのフレーム数（整数）

- 処理　目標までの距離を指定フレーム数で割り、等速直線移動に切り替える。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。0以下は速度0。整数に変換できない場合は変更しない。
- 使用例　`ObjMove_SetDestAtFrame(id, 192, 80, 60)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_SetDestAtFrame)

---

<a id="stgFunction-ObjMove_SetDestAtSpeed"></a>

## ObjMove_SetDestAtSpeed（引数：4）

- 書式　`ObjMove_SetDestAtSpeed(id, x, y, speed)`

**引数**

1. `id`（real）移動オブジェクトID
2. `x`（real）ステージ内のX座標（px）
3. `y`（real）ステージ内のY座標（px）
4. `speed`（real）速度（px/フレーム）

- 処理　目標への直線移動に切り替え、距離を速度で割った整数フレーム数で止める。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。移動後に停止を判定し、目標位置には補正しない。速度0なら動かない。
- 使用例　`ObjMove_SetDestAtSpeed(id, 192, 80, 3)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_SetDestAtSpeed)

---

<a id="stgFunction-ObjMove_SetDestAtWeight"></a>

## ObjMove_SetDestAtWeight（引数：5）

- 書式　`ObjMove_SetDestAtWeight(id, x, y, weight, limit)`

**引数**

1. `id`（real）移動オブジェクトID
2. `x`（real）ステージ内のX座標（px）
3. `y`（real）ステージ内のY座標（px）
4. `weight`（real）残距離を割る重み
5. `limit`（real）速度上限（px/フレーム）

- 処理　開始時の方向に、残距離を重みで割って上限を適用した速度で移動する。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。重み0なら上限速度。残距離が1px未満なら停止する。
- 使用例　`ObjMove_SetDestAtWeight(id, 192, 80, 10, 5)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_SetDestAtWeight)

---

<a id="stgFunction-ObjMove_SetMaxSpeed"></a>

## ObjMove_SetMaxSpeed（引数：2）

- 書式　`ObjMove_SetMaxSpeed(id, limit)`

**引数**

1. `id`（real）移動オブジェクトID
2. `limit`（real）正加速時の上限、負加速時の下限（px/フレーム）

- 処理　加速中の速度制限を設定する。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。角度方式以外の移動パターンは新しい角度方式に置き換わる。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_SetMaxSpeed)

---

<a id="stgFunction-ObjMove_SetPosition"></a>

## ObjMove_SetPosition（引数：3）

- 書式　`ObjMove_SetPosition(id, x, y)`

**引数**

1. `id`（real）移動オブジェクトID
2. `x`（real）ステージ内のX座標（px）
3. `y`（real）ステージ内のY座標（px）

- 処理　位置を設定する。描画オブジェクトなら描画座標も同期する。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。
- 使用例　`ObjMove_SetPosition(id, x, y)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_SetPosition)

---

<a id="stgFunction-ObjMove_SetSpeed"></a>

## ObjMove_SetSpeed（引数：2）

- 書式　`ObjMove_SetSpeed(id, speed)`

**引数**

1. `id`（real）移動オブジェクトID
2. `speed`（real）速度（px/フレーム）

- 処理　移動速度を設定する。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。角度方式以外の移動パターンは新しい角度方式に置き換わる。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_SetSpeed)

---

<a id="stgFunction-ObjMove_SetX"></a>

## ObjMove_SetX（引数：2）

- 書式　`ObjMove_SetX(id, x)`

**引数**

1. `id`（real）移動オブジェクトID
2. `x`（real）ステージ内のX座標（px）

- 処理　X座標を設定する。描画オブジェクトなら描画座標も同期する。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。
- 使用例　`ObjMove_SetX(id, x)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_SetX)

---

<a id="stgFunction-ObjMove_SetY"></a>

## ObjMove_SetY（引数：2）

- 書式　`ObjMove_SetY(id, y)`

**引数**

1. `id`（real）移動オブジェクトID
2. `y`（real）ステージ内のY座標（px）

- 処理　Y座標を設定する。描画オブジェクトなら描画座標も同期する。
- 戻り値　返却なし
- 注意　移動対象が無効なら何もしない。
- 使用例　`ObjMove_SetY(id, y)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjMove_SetY)

---

<a id="stgFunction-ObjPlayer_AddIntersectionCircleA1"></a>

## ObjPlayer_AddIntersectionCircleA1（引数：5）

- 書式　`ObjPlayer_AddIntersectionCircleA1(id, x, y, hit, graze)`

**引数**

1. `id`（real）自機オブジェクトID
2. `x`（real）自機基準のX位置（px、整数）
3. `y`（real）自機基準のY位置（px、整数）
4. `hit`（real）被弾半径（px）
5. `graze`（real）グレイズの追加幅（px）

- 処理　被弾円と、被弾半径に追加幅を足したグレイズ円を登録する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 使用例　`ObjPlayer_AddIntersectionCircleA1(id, 0, 0, 2, 12)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjPlayer_AddIntersectionCircleA1)

---

<a id="stgFunction-ObjPlayer_AddIntersectionCircleA2"></a>

## ObjPlayer_AddIntersectionCircleA2（引数：4）

- 書式　`ObjPlayer_AddIntersectionCircleA2(id, x, y, graze)`

**引数**

1. `id`（real）自機オブジェクトID
2. `x`（real）自機基準のX位置（px、整数）
3. `y`（real）自機基準のY位置（px、整数）
4. `graze`（real）グレイズ半径（px）

- 処理　相対位置にグレイズ円だけを登録する。被弾円は追加しない。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 使用例　`ObjPlayer_AddIntersectionCircleA2(id, 0, 0, 14)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjPlayer_AddIntersectionCircleA2)

---

<a id="stgFunction-ObjPlayer_ClearIntersection"></a>

## ObjPlayer_ClearIntersection（引数：1）

- 書式　`ObjPlayer_ClearIntersection(id)`

**引数**

1. `id`（real）自機オブジェクトID

- 処理　自機の相対当たり判定をすべて取り除く。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjPlayer_ClearIntersection)

---

<a id="stgFunction-ObjShot_AddShotA1"></a>

## ObjShot_AddShotA1（引数：3）

- 書式　`ObjShot_AddShotA1(parent, child, frame)`

**引数**

1. `parent`（real）親弾ID
2. `child`（real）子弾ID
3. `frame`（real）親の予約リスト内の発射フレーム番号（整数）

- 処理　子弾を一時的に無効化し、指定フレームに親位置と子の座標を加算して発射する。
- 戻り値　返却なし
- 注意　フレーム番号は予約リストの先頭が基準。固定レーザーではレーザー角を基準にし、子の進行方向にも発射角を加える。
- 使用例　`ObjShot_AddShotA1(parent, child, 30)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_AddShotA1)

---

<a id="stgFunction-ObjShot_AddShotA2"></a>

## ObjShot_AddShotA2（引数：5）

- 書式　`ObjShot_AddShotA2(parent, child, frame, radius, angle)`

**引数**

1. `parent`（real）親弾ID
2. `child`（real）子弾ID
3. `frame`（real）親の予約リスト内の発射フレーム番号（整数）
4. `radius`（real）配置半径（px、整数）
5. `angle`（real）基準方向からの角度（度、整数）

- 処理　子弾を一時的に無効化し、指定フレームに親位置と子の座標を加算して発射する。親の移動方向に指定角を加えた方向へ半径分ずらす。
- 戻り値　返却なし
- 注意　フレーム番号は予約リストの先頭が基準。固定レーザーではレーザー角を基準にし、子の進行方向にも発射角を加える。
- 使用例　`ObjShot_AddShotA2(parent, child, 30, 16, 90)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_AddShotA2)

---

<a id="stgFunction-ObjShot_Create"></a>

## ObjShot_Create（引数：1）

- 書式　`ObjShot_Create(kind)`

**引数**

1. `kind`（real）弾の種類（整数）

- 処理　メインスレッドで弾を作成し、非アクティブな状態で保持する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　OBJ_SHOT、OBJ_LOOSE_LASER、OBJ_STRAIGHT_LASER、OBJ_CURVE_LASER 以外は−1。設定後に ObjShot_Regist を呼ぶ。
- 使用例　`ObjShot_Create(OBJ_SHOT)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_Create)

---

<a id="stgFunction-ObjShot_FadeDelete"></a>

## ObjShot_FadeDelete（引数：1）

- 書式　`ObjShot_FadeDelete(id)`

**引数**

1. `id`（real）弾またはレーザーのID

- 処理　フェードアウトによる削除を開始する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。即時削除とは異なる。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_FadeDelete)

---

<a id="stgFunction-ObjShot_GetDamage"></a>

## ObjShot_GetDamage（引数：1）

- 書式　`ObjShot_GetDamage(id)`

**引数**

1. `id`（real）弾またはレーザーのID

- 処理　攻撃力を取得する。
- 戻り値　real 攻撃力。
- 注意　対象が無効なら値なし。符号付き32ビット整数に制限し小数部を落とす。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_GetDamage)

---

<a id="stgFunction-ObjShot_GetDelay"></a>

## ObjShot_GetDelay（引数：1）

- 書式　`ObjShot_GetDelay(id)`

**引数**

1. `id`（real）弾またはレーザーのID

- 処理　遅延の残りフレーム数を取得する。
- 戻り値　real 遅延の残りフレーム数。
- 注意　対象が無効なら値なし。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_GetDelay)

---

<a id="stgFunction-ObjShot_GetImageID"></a>

## ObjShot_GetImageID（引数：1）

- 書式　`ObjShot_GetImageID(id)`

**引数**

1. `id`（real）弾またはレーザーのID

- 処理　弾画像IDを取得する。
- 戻り値　real 弾画像ID。
- 注意　対象が無効なら値なし。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_GetImageID)

---

<a id="stgFunction-ObjShot_GetPenetration"></a>

## ObjShot_GetPenetration（引数：1）

- 書式　`ObjShot_GetPenetration(id)`

**引数**

1. `id`（real）弾またはレーザーのID

- 処理　貫通力（耐久値）を取得する。
- 戻り値　real 貫通力（耐久値）。
- 注意　対象が無効なら値なし。符号付き32ビット整数に制限し小数部を落とす。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_GetPenetration)

---

<a id="stgFunction-ObjShot_IsSpellResist"></a>

## ObjShot_IsSpellResist（引数：1）

- 書式　`ObjShot_IsSpellResist(id)`

**引数**

1. `id`（real）弾またはレーザーのID

- 処理　耐久値がスペル耐性用の値と等しいか調べる。
- 戻り値　boolean 16777216ならtrue、異なればfalse。
- 注意　対象が無効なら値なし。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_IsSpellResist)

---

<a id="stgFunction-ObjShot_Regist"></a>

## ObjShot_Regist（引数：1）

- 書式　`ObjShot_Regist(id)`

**引数**

1. `id`（real）弾またはレーザーのID

- 処理　弾管理に登録して有効化する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。自機スクリプトで自機が発射禁止なら登録しない。
- 使用例　`ObjShot_Regist(id)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_Regist)

---

<a id="stgFunction-ObjShot_SetAutoDelete"></a>

## ObjShot_SetAutoDelete（引数：2）

- 書式　`ObjShot_SetAutoDelete(id, enabled)`

**引数**

1. `id`（real）弾またはレーザーのID
2. `enabled`（boolean）有効ならtrue

- 処理　範囲外での自動削除を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_SetAutoDelete)

---

<a id="stgFunction-ObjShot_SetDamage"></a>

## ObjShot_SetDamage（引数：2）

- 書式　`ObjShot_SetDamage(id, damage)`

**引数**

1. `id`（real）弾またはレーザーのID
2. `damage`（real）攻撃力

- 処理　衝突時に与えるダメージを設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_SetDamage)

---

<a id="stgFunction-ObjShot_SetDelay"></a>

## ObjShot_SetDelay（引数：2）

- 書式　`ObjShot_SetDelay(id, delay)`

**引数**

1. `id`（real）弾またはレーザーのID
2. `delay`（real）遅延フレーム数（32ビット整数）

- 処理　弾の遅延フレーム数を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_SetDelay)

---

<a id="stgFunction-ObjShot_SetDeleteFrame"></a>

## ObjShot_SetDeleteFrame（引数：2）

- 書式　`ObjShot_SetDeleteFrame(id, frames)`

**引数**

1. `id`（real）弾またはレーザーのID
2. `frames`（real）削除までのフレーム数（整数）

- 処理　自動削除の残り時間を設定する。通常弾では遅延中は減らず、0以下の状態で削除判定を受けると消える。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_SetDeleteFrame)

---

<a id="stgFunction-ObjShot_SetEraseShot"></a>

## ObjShot_SetEraseShot（引数：2）

- 書式　`ObjShot_SetEraseShot(id, enabled)`

**引数**

1. `id`（real）弾またはレーザーのID
2. `enabled`（boolean）有効ならtrue

- 処理　他の弾を消す機能を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_SetEraseShot)

---

<a id="stgFunction-ObjShot_SetGraphic"></a>

## ObjShot_SetGraphic（引数：2）

- 書式　`ObjShot_SetGraphic(id, graphic)`

**引数**

1. `id`（real）弾またはレーザーのID
2. `graphic`（real）弾画像ID（32ビット整数）

- 処理　弾の表示に使う画像IDを変更する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_SetGraphic)

---

<a id="stgFunction-ObjShot_SetIntersectionCircleA1"></a>

## ObjShot_SetIntersectionCircleA1（引数：2）

- 書式　`ObjShot_SetIntersectionCircleA1(id, radius)`

**引数**

1. `id`（real）弾またはレーザーのID
2. `radius`（real）半径（px、整数）

- 処理　独自の当たり判定に切り替え、弾の現在位置を中心とする円の判定を登録する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。遅延が残っている間は登録しない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_SetIntersectionCircleA1)

---

<a id="stgFunction-ObjShot_SetIntersectionCircleA2"></a>

## ObjShot_SetIntersectionCircleA2（引数：4）

- 書式　`ObjShot_SetIntersectionCircleA2(id, x, y, radius)`

**引数**

1. `id`（real）弾またはレーザーのID
2. `x`（real）中心X（px、整数）
3. `y`（real）中心Y（px、整数）
4. `radius`（real）半径（px、整数）

- 処理　独自の当たり判定に切り替え、指定した中心の円の判定を登録する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。遅延が残っている間は登録しない。
- 使用例　`ObjShot_SetIntersectionCircleA2(id, 192, 224, 8)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_SetIntersectionCircleA2)

---

<a id="stgFunction-ObjShot_SetIntersectionEnable"></a>

## ObjShot_SetIntersectionEnable（引数：2）

- 書式　`ObjShot_SetIntersectionEnable(id, enabled)`

**引数**

1. `id`（real）弾またはレーザーのID
2. `enabled`（boolean）有効ならtrue

- 処理　当たり判定を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_SetIntersectionEnable)

---

<a id="stgFunction-ObjShot_SetIntersectionLine"></a>

## ObjShot_SetIntersectionLine（引数：6）

- 書式　`ObjShot_SetIntersectionLine(id, x1, y1, x2, y2, width)`

**引数**

1. `id`（real）弾またはレーザーのID
2. `x1`（real）始点X（px、整数）
3. `y1`（real）始点Y（px、整数）
4. `x2`（real）終点X（px、整数）
5. `y2`（real）終点Y（px、整数）
6. `width`（real）判定幅（px、整数）

- 処理　独自の当たり判定に切り替え、指定した線分の判定を登録する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。遅延が残っている間は登録しない。
- 使用例　`ObjShot_SetIntersectionLine(id, 80, 100, 180, 100, 6)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_SetIntersectionLine)

---

<a id="stgFunction-ObjShot_SetItemChange"></a>

## ObjShot_SetItemChange（引数：2）

- 書式　`ObjShot_SetItemChange(id, enabled)`

**引数**

1. `id`（real）弾またはレーザーのID
2. `enabled`（boolean）有効ならtrue

- 処理　アイテムへの変換を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_SetItemChange)

---

<a id="stgFunction-ObjShot_SetPenetration"></a>

## ObjShot_SetPenetration（引数：2）

- 書式　`ObjShot_SetPenetration(id, life)`

**引数**

1. `id`（real）弾またはレーザーのID
2. `life`（real）貫通力

- 処理　弾の耐久値を設定する。スペル耐性の設定と同じ値を書き換える。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_SetPenetration)

---

<a id="stgFunction-ObjShot_SetSourceBlendType"></a>

## ObjShot_SetSourceBlendType（引数：2）

- 書式　`ObjShot_SetSourceBlendType(id, blend)`

**引数**

1. `id`（real）弾またはレーザーのID
2. `blend`（real）光源の合成方式を示す整数

- 処理　弾の光源描画用ブレンド方式を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_SetSourceBlendType)

---

<a id="stgFunction-ObjShot_SetSpellFactor"></a>

## ObjShot_SetSpellFactor（引数：2）

- 書式　`ObjShot_SetSpellFactor(id, enabled)`

**引数**

1. `id`（real）弾またはレーザーのID
2. `enabled`（boolean）有効ならtrue

- 処理　敵へのダメージ計算でスペルとして扱う設定を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_SetSpellFactor)

---

<a id="stgFunction-ObjShot_SetSpellResist"></a>

## ObjShot_SetSpellResist（引数：2）

- 書式　`ObjShot_SetSpellResist(id, enabled)`

**引数**

1. `id`（real）弾またはレーザーのID
2. `enabled`（boolean）耐性を付けるならtrue

- 処理　有効時は耐久値を16777216にする。無効時は5以上の耐久値を5にする。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。以前の貫通力は復元しない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_SetSpellResist)

---

<a id="stgFunction-ObjShot_ToItem"></a>

## ObjShot_ToItem（引数：1）

- 書式　`ObjShot_ToItem(id)`

**引数**

1. `id`（real）弾またはレーザーのID

- 処理　アイテム変換が有効なら変換と削除イベントの送信処理を行い、弾を削除する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。変換が無効でも弾は削除される。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjShot_ToItem)

---

<a id="stgPlayerFunction-ObjSpell_Create"></a>

## ObjSpell_Create（引数：0）

- 書式　`ObjSpell_Create()`

**引数：** なし


- 処理　メインスレッドで自機スペルの攻撃オブジェクトを非アクティブな状態で作成する。
- 戻り値　real 作成したID。失敗時は−1。
- 注意　有効化には ObjSpell_Regist を使う。
- 使用例　`ObjSpell_Create()`
- 対応元　[stgPlayerFunction](../stgPlayerFunction.md#stgPlayerFunction-ObjSpell_Create)

---

<a id="stgPlayerFunction-ObjSpell_Regist"></a>

## ObjSpell_Regist（引数：1）

- 書式　`ObjSpell_Regist(id)`

**引数**

1. `id`（real）自機スペル攻撃オブジェクトID

- 処理　自機スペル攻撃オブジェクトを有効化する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[stgPlayerFunction](../stgPlayerFunction.md#stgPlayerFunction-ObjSpell_Regist)

---

<a id="stgPlayerFunction-ObjSpell_SetDamage"></a>

## ObjSpell_SetDamage（引数：2）

- 書式　`ObjSpell_SetDamage(id, damage)`

**引数**

1. `id`（real）自機スペル攻撃オブジェクトID
2. `damage`（real）攻撃力

- 処理　自機スペルの攻撃力を設定する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[stgPlayerFunction](../stgPlayerFunction.md#stgPlayerFunction-ObjSpell_SetDamage)

---

<a id="stgPlayerFunction-ObjSpell_SetEraseShot"></a>

## ObjSpell_SetEraseShot（引数：2）

- 書式　`ObjSpell_SetEraseShot(id, enabled)`

**引数**

1. `id`（real）自機スペル攻撃オブジェクトID
2. `enabled`（boolean）弾を消すならtrue

- 処理　自機スペルの弾消しの有効状態を設定する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[stgPlayerFunction](../stgPlayerFunction.md#stgPlayerFunction-ObjSpell_SetEraseShot)

---

<a id="stgPlayerFunction-ObjSpell_SetIntersectionCircle"></a>

## ObjSpell_SetIntersectionCircle（引数：4）

- 書式　`ObjSpell_SetIntersectionCircle(id, x, y, radius)`

**引数**

1. `id`（real）自機スペル攻撃オブジェクトID
2. `x`（real）中心X（px、整数）
3. `y`（real）中心Y（px、整数）
4. `radius`（real）半径（px、整数）

- 処理　自機スペルの当たり判定として円を登録する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 使用例　`ObjSpell_SetIntersectionCircle(id, 192, 224, 64)`
- 対応元　[stgPlayerFunction](../stgPlayerFunction.md#stgPlayerFunction-ObjSpell_SetIntersectionCircle)

---

<a id="stgPlayerFunction-ObjSpell_SetIntersectionLine"></a>

## ObjSpell_SetIntersectionLine（引数：6）

- 書式　`ObjSpell_SetIntersectionLine(id, x1, y1, x2, y2, width)`

**引数**

1. `id`（real）自機スペル攻撃オブジェクトID
2. `x1`（real）始点X（px、整数）
3. `y1`（real）始点Y（px、整数）
4. `x2`（real）終点X（px、整数）
5. `y2`（real）終点Y（px、整数）
6. `width`（real）判定幅（px、整数）

- 処理　自機スペルの当たり判定として線分を登録する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 使用例　`ObjSpell_SetIntersectionLine(id, 80, 100, 180, 100, 6)`
- 対応元　[stgPlayerFunction](../stgPlayerFunction.md#stgPlayerFunction-ObjSpell_SetIntersectionLine)

---

<a id="stgPlayerFunction-ObjSpell_SetPenetration"></a>

## ObjSpell_SetPenetration（引数：2）

- 書式　`ObjSpell_SetPenetration(id, life)`

**引数**

1. `id`（real）自機スペル攻撃オブジェクトID
2. `life`（real）耐久値

- 処理　自機スペルの貫通力を設定する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[stgPlayerFunction](../stgPlayerFunction.md#stgPlayerFunction-ObjSpell_SetPenetration)

---

<a id="stgFunction-ObjStLaser_GetAngle"></a>

## ObjStLaser_GetAngle（引数：1）

- 書式　`ObjStLaser_GetAngle(id)`

**引数**

1. `id`（real）固定レーザーID

- 処理　固定レーザーの照射角を取得する。
- 戻り値　real 照射角（度）。対象無効なら0。
- 注意　移動方向は ObjMove_GetAngle で取得する。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjStLaser_GetAngle)

---

<a id="stgFunction-ObjStLaser_SetAngle"></a>

## ObjStLaser_SetAngle（引数：2）

- 書式　`ObjStLaser_SetAngle(id, angle)`

**引数**

1. `id`（real）固定レーザーID
2. `angle`（real）照射角（度）

- 処理　固定レーザーの照射角を設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。移動方向とは独立している。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjStLaser_SetAngle)

---

<a id="stgFunction-ObjStLaser_SetSource"></a>

## ObjStLaser_SetSource（引数：2）

- 書式　`ObjStLaser_SetSource(id, enabled)`

**引数**

1. `id`（real）固定レーザーID
2. `enabled`（boolean）表示時はtrue

- 処理　固定レーザーの発射元の光源表示を切り替える。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-ObjStLaser_SetSource)

---

