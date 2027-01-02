# 第4世代専用API

[機能別索引](README.md) · [元の世代4リファレンス](../generation4.md) · [攻撃終了と演出](../attack-effects-v4.md)

`#ScriptVersion[4]` のみ。旧名に対応する別名5件、新規関数16件、定数3件を掲載。世代3・4に共通する従来の関数は機能別索引を参照してください。

## 関数一覧

- [`Math::Cos`](#math-cos)
- [`Math::Sin`](#math-sin)
- [`Item::CreateA1`](#item-createa1)
- [`Shot::CreateA1`](#shot-createa1)
- [`Player::GetSpellManageObject`](#player-getspellmanageobject)
- [`Random::Real`](#random-real)
- [`Random::Int`](#random-int)
- [`Move::SetVelocity`](#move-setvelocity)
- [`Render::SetTransform`](#render-settransform)
- [`System::GetPlayMode`](#system-getplaymode)
- [`System::SetPlayMode`](#system-setplaymode)
- [`Attack::EnableEndEvent`](#attack-enableendevent)
- [`Attack::GetEndReason`](#attack-getendreason)
- [`Attack::GetEndDestination`](#attack-getenddestination)
- [`Attack::IsLastAttack`](#attack-islastattack)
- [`Attack::HasNextAttack`](#attack-hasnextattack)
- [`Task::SetSpawnGroup`](#task-setspawngroup)
- [`Task::StopGroup`](#task-stopgroup)
- [`Task::GetGroupCount`](#task-getgroupcount)
- [`Task::EnableGroup`](#task-enablegroup)
- [`Attack::WaitForEffect`](#attack-waitforeffect)

---

<a id="math-cos"></a>

## Math::Cos（引数：1）

- 書式　`Math::Cos(angle)`

**引数**

1. `angle`（real）角度（度）

- 処理　ラジアンに変換して余弦を求める。
- 戻り値　real −1～1
- 注意　浮動小数点の誤差を含む。
- 使用例　`Math::Cos(180) → 約−1`
- 従来名　[`cos`](../commonFunction.md#commonFunction-cos)（同じ処理・引数・戻り値）

---

<a id="math-sin"></a>

## Math::Sin（引数：1）

- 書式　`Math::Sin(angle)`

**引数**

1. `angle`（real）角度（度）

- 処理　ラジアンに変換して正弦を求める。
- 戻り値　real −1～1
- 注意　浮動小数点の誤差を含む。
- 使用例　`Math::Sin(90) → 約1`
- 従来名　[`sin`](../commonFunction.md#commonFunction-sin)（同じ処理・引数・戻り値）

---

<a id="item-createa1"></a>

## Item::CreateA1（引数：4）

- 書式　`Item::CreateA1(kind, x, y, score)`

**引数**

1. `kind`（real）アイテム種別（整数）
2. `x`（real）中心X（px、整数）
3. `y`（real）中心Y（px、整数）
4. `score`（real）得点（符号付き64ビット整数に制限）

- 処理　指定種別のアイテムを生成して得点を設定し、生成位置の128px上を移動目標にする。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　未対応の種別なら−1。Y座標が−2147483520未満なら−1。
- 使用例　`Item::CreateA1(ITEM_POINT, 192, 120, 100)`
- 従来名　[`CreateItemA1`](../stgFunction.md#stgFunction-CreateItemA1)（同じ処理・引数・戻り値）

---

<a id="shot-createa1"></a>

## Shot::CreateA1（引数：6）

- 書式　`Shot::CreateA1(x, y, speed, angle, graphic, delay)`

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
- 使用例　`Shot::CreateA1(192, 64, 3, 90, graphic, 0)`
- 従来名　[`CreateShotA1`](../stgFunction.md#stgFunction-CreateShotA1)（同じ処理・引数・戻り値）

---

<a id="player-getspellmanageobject"></a>

## Player::GetSpellManageObject（引数：0）

- 書式　`Player::GetSpellManageObject()`

- 処理　自機のスペル管理オブジェクトを探す。
- 戻り値　real 管理オブジェクトID。自機または管理対象がなければ−1。
- 注意　個々の攻撃判定のIDとは区別する。
- 従来名　[`GetSpellManageObject`](../stgPlayerFunction.md#stgPlayerFunction-GetSpellManageObject)（同じ処理・引数・戻り値）

---

<a id="random-real"></a>

## Random::Real（引数：2）

- 書式　`Random::Real(min, max)`

**引数**

1. `min`（real）下限（含む、有限値）
2. `max`（real）上限（含まない、有限値）

- 処理　指定した半開区間の実数乱数を生成する。32ビット乱数を1語消費する。
- 戻り値　real：min 以上 max 未満。隣接する上下端なら下端のみ。
- 注意　メインスレッド専用。min < max。型・範囲が不正なら実行時エラーとなり乱数を消費しない。

---

<a id="random-int"></a>

## Random::Int（引数：2）

- 書式　`Random::Int(min, max)`

**引数**

1. `min`（real）下限（含む、整数値）
2. `max`（real）上限（含まない、整数値）

- 処理　指定した半開区間の一様な整数乱数を生成する。幅1でも1語以上消費する。
- 戻り値　real：整数値。min 以上 max 未満。
- 注意　メインスレッド専用。−2147483648 ≤ min < max ≤ 2147483648。不正な型・範囲は実行時エラーで乱数消費なし。

---

<a id="move-setvelocity"></a>

## Move::SetVelocity（引数：3）

- 書式　`Move::SetVelocity(id, speed, angle)`

**引数**

1. `id`（real）対象オブジェクトID
2. `speed`（real）速度（px/論理フレーム）
3. `angle`（real）角度（度、右0・下90）

- 処理　ObjMove_SetSpeed → ObjMove_SetAngle の順で設定する。
- 戻り値　なし。
- 注意　引数は左から一度ずつ評価。無効ID、削除済み、対象外は変更なし。移動方式が変わる場合がある。

---

<a id="render-settransform"></a>

## Render::SetTransform（引数：7）

- 書式　`Render::SetTransform(id, x, y, z, sx, sy, sz)`

**引数**

1. `id`（real）対象オブジェクトID
2. `x`（real）X座標
3. `y`（real）Y座標
4. `z`（real）Z座標
5. `sx`（real）X倍率
6. `sy`（real）Y倍率
7. `sz`（real）Z倍率

- 処理　ObjRender_SetPosition → ObjRender_SetScaleXYZ の順で設定する。回転と描画優先度は保持。
- 戻り値　なし。
- 注意　2Dはpx、3Dは空間座標、倍率1が等倍。無効ID、削除済み、対象外は変更なし。移動X/Yとルーズレーザー終端の更新も引き継ぐ。

---

<a id="system-getplaymode"></a>

## System::GetPlayMode（引数：0）

- 書式　`System::GetPlayMode()`

**引数**

なし。

- 処理　現在のプレイモードを取得する。リプレイ状態とは独立。
- 戻り値　string：run、practice-single、practice-multi、other、unknown、custom/ 名。
- 注意　同一パッケージの遷移・リトライで保持。セッション終了で破棄、新規開始で初期化。

---

<a id="system-setplaymode"></a>

## System::SetPlayMode（引数：1）

- 書式　`System::SetPlayMode(name)`

**引数**

1. `name`（string）標準名または custom/ 以下の空でない名前

- 処理　制御元の初期化中、初回攻撃開始前にプレイモードを指定する。
- 戻り値　boolean：成功時 true、不正・権限外・確定後は false（変更なし）。
- 注意　同じパッケージ内のリトライでは再指定不可。

---

<a id="attack-enableendevent"></a>

## Attack::EnableEndEvent（引数：0）

- 書式　`Attack::EnableEndEvent()`

**引数**

なし。

- 処理　所有元で一度だけの同期通知 Attack::End を事前登録する。
- 戻り値　なし。
- 注意　重複登録可。

---

<a id="attack-getendreason"></a>

## Attack::GetEndReason（引数：0）

- 書式　`Attack::GetEndReason()`

**引数**

なし。

- 処理　攻撃終了理由を取得する。
- 戻り値　string：defeat / timeout / abort。未確定・対象外は unknown。
- 注意　所有元で使用。

---

<a id="attack-getenddestination"></a>

## Attack::GetEndDestination（引数：0）

- 書式　`Attack::GetEndDestination()`

**引数**

なし。

- 処理　実際の予定に基づく攻撃終了後の遷移先を取得する。
- 戻り値　string：next-attack / next-stage / result / exit。未確定・対象外は unknown。

---

<a id="attack-islastattack"></a>

## Attack::IsLastAttack（引数：0）

- 書式　`Attack::IsLastAttack()`

**引数**

なし。

- 処理　定義された攻撃列の末尾かを調べる。
- 戻り値　real：末尾なら1、その他0、未確定・対象外は−1。

---

<a id="attack-hasnextattack"></a>

## Attack::HasNextAttack（引数：0）

- 書式　`Attack::HasNextAttack()`

**引数**

なし。

- 処理　今回の遷移に次の攻撃があるかを調べる。
- 戻り値　real：あれば1、なければ0、未確定・対象外は−1。

---

<a id="task-setspawngroup"></a>

## Task::SetSpawnGroup（引数：1）

- 書式　`Task::SetSpawnGroup(name)`

**引数**

1. `name`（string）グループ名（空文字は継承に戻す）

- 処理　現在の実行文脈から起動する子taskの所属を指定する。閉鎖中の名前も指定可。
- 戻り値　boolean：文字列以外は false。
- 注意　空文字は親の所属を継承（ルートは未所属）。

---

<a id="task-stopgroup"></a>

## Task::StopGroup（引数：1）

- 書式　`Task::StopGroup(name)`

**引数**

1. `name`（string）グループ名

- 処理　同じVMの指定グループを閉じ、全メンバーを安全点で停止する。未知名・再停止も可。
- 戻り値　boolean：空文字・文字列以外は false。

---

<a id="task-getgroupcount"></a>

## Task::GetGroupCount（引数：1）

- 書式　`Task::GetGroupCount(name)`

**引数**

1. `name`（string）グループ名

- 処理　同じVMの未解放taskを数える。実行中・休止中・停止処理中を含む。
- 戻り値　real：未解放task数。未知名0、空文字・文字列以外は−1。

---

<a id="task-enablegroup"></a>

## Task::EnableGroup（引数：1）

- 書式　`Task::EnableGroup(name)`

**引数**

1. `name`（string）グループ名

- 処理　全メンバー解放後に新規起動を再許可する。
- 戻り値　boolean：空文字・文字列以外は false。
- 注意　終了通知中に停止したグループは当該攻撃の後始末まで再許可不可。

---

<a id="attack-waitforeffect"></a>

## Attack::WaitForEffect（引数：2）

- 書式　`Attack::WaitForEffect(group, frames)`

**引数**

1. `group`（string）演出グループ名
2. `frames`（real）待機上限フレーム数（整数1〜3600）

- 処理　所有元の Attack::End 内で一度だけ演出グループの完了待ちを登録する。期限で残る対象を停止。
- 戻り値　boolean：空名・閉鎖中・範囲外・強制終了時は false。
- 注意　通知フレームとポーズは待機時間に数えない。

## 定数

| 定数名 | 内容 |
|---|---|
| `Math::Pi` | 従来の `pi` と同じ値 |
| `Item::Point` | 従来の `ITEM_POINT` と同じ値 |
| `Attack::End` | 攻撃終了通知用の定数 |

[定数索引](../constants.md)
