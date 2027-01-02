# 世代4の追加登録

`#ScriptVersion[4]` を使います。修飾名は組み込み専用です。大文字と小文字を区別し、`::` を含めて記述します。定数には括弧を付けません。利用できるスクリプトの種類は登録先によります。

## 従来の名前との対応

従来の名前は世代3、4の両方で使えます。同じ引数と戻り値です。定数は同じ値です。従来の名前の詳細は[関数索引](functions.md)と[定数索引](constants.md)を参照してください。

| 世代4 | 従来の名前 | 表 |
|---|---|---|
| `Math::Pi` | `pi` | `operations` |
| `Item::Point` | `ITEM_POINT` | `stgFunction` |
| `Math::Cos(angle)` | `cos(angle)` | `commonFunction` |
| `Math::Sin(angle)` | `sin(angle)` | `commonFunction` |
| `Item::CreateA1(kind, x, y, score)` | `CreateItemA1(kind, x, y, score)` | `stgFunction` |
| `Shot::CreateA1(x, y, speed, angle, graphic, delay)` | `CreateShotA1(x, y, speed, angle, graphic, delay)` | `stgFunction` |
| `Player::GetSpellManageObject()` | `GetSpellManageObject()` | `stgPlayerFunction` |

## 新しい関数と定数

| 書式 | 引数の型（左から） | 戻り値・説明 |
|---|---|---|
| `Random::Real(min, max)` | real, real | real 有限の binary64 で min &lt; max のとき [min, max) の実数。1語消費。 メインスレッド専用。型・範囲が不正なら実行時エラー、消費なし。 |
| `Random::Int(min, max)` | real, real | real 整数の -2147483648 ≤ min &lt; max ≤ 2147483648 で [min, max) の一様整数。棄却分を含め1語以上消費。 メインスレッド専用。型・範囲が不正なら実行時エラー、消費なし。 |
| `Move::SetVelocity(id, speed, angle)` | real, real, real | 返却なし |
| `Render::SetTransform(id, x, y, z, sx, sy, sz)` | real, real, real, real, real, real, real | 返却なし |
| `System::GetPlayMode()` | なし | string 通し run、練習 practice-single / practice-multi、other、unknown、独自の custom/ 名。再生中かどうかとは独立。同じパッケージ内の遷移・リトライで保持。セッション終了時に破棄し、通常リトライを含む新規開始時に初期化。 |
| `System::SetPlayMode(name)` | string | boolean 制御元の初期化中、初回攻撃開始前に標準名または custom/ 以下の空でない名前を指定。不正・権限外・確定後は false で不変。同じパッケージ内のリトライでは再指定不可。 |
| `Attack::EnableEndEvent()` | なし | 返却なし。所有元で一度だけの同期通知 Attack::End を事前登録。重複登録可。 |
| `Attack::GetEndReason()` | なし | string 所有元で defeat / timeout / abort。未確定・対象外は unknown。 |
| `Attack::GetEndDestination()` | なし | string 実際の予定から next-attack / next-stage / result / exit。未確定・対象外は unknown。 |
| `Attack::IsLastAttack()` | なし | real 定義された攻撃列の末尾なら 1、それ以外は 0、未確定・対象外は -1。 |
| `Attack::HasNextAttack()` | なし | real 今回の遷移に次の攻撃があれば 1、なければ 0、未確定・対象外は -1。 |
| `Attack::End` | なし | 攻撃終了の定数 |
| `Task::SetSpawnGroup(name)` | string | boolean 現在の実行文脈から起動する子 task の所属を指定。空文字で親の所属（ルートは未所属）の継承へ戻す。閉鎖中の名前も指定可。文字列以外は false。 |
| `Task::StopGroup(name)` | string | boolean 同じ VM の指定グループを閉じ、全メンバーを安全点で停止。未知名と再停止も可。空文字・文字列以外は false。 |
| `Task::GetGroupCount(name)` | string | real 同じ VM の未解放 task 数。実行中・休止中・停止処理中を含む。未知名は 0、空文字・文字列以外は -1。 |
| `Task::EnableGroup(name)` | string | boolean 全メンバー解放後に新規起動を再許可。終了通知中に停止したグループは当該攻撃の後始末まで不可。空文字・文字列以外は false。 |
| `Attack::WaitForEffect(group, frames)` | string, real | boolean 所有元の Attack::End 内で、一度だけ演出グループの完了を待つよう登録。空名・閉鎖中・整数1〜3600以外・強制終了時は false。通知フレームとポーズを数えず、期限で残る対象を停止。 |

### 乱数

`Random::Real(min, max)` と `Random::Int(min, max)` は下限を含み上限を含まない区間です。メインスレッドで使います。型違い、非有限値、等値、逆順、範囲外は実行時エラーで、この関数は乱数を消費しません。引数式の副作用は別です。

- `Real` は有限な real 値の `min < max` を渡します。32ビットの乱数を1語使います。上下端が隣り合う場合は下端だけが返ります。
- `Int` は整数値の `−2147483648 ≤ min < max ≤ 2147483648` を渡します。符号付き32ビットの範囲の整数を real で返します。`Random::Int(1, 7)` は1から6です。偏りを避けるため再抽選することがあります。幅1でも1語使います。
- 従来の `rand` は両端を含む場合があります。各関数が同じ乱数列を使うため、置換すると後の結果も変わり得ます。

### 移動と描画

引数は real で、左から一度ずつ評価します。無効な ID、削除済み、対象外の種類は変更されません。副作用を伴う引数を一括して置き換えないでください。

- `Move::SetVelocity(id, speed, angle)` は `ObjMove_SetSpeed` → `ObjMove_SetAngle` の順です。速度は px/論理フレーム、角度は右0度・下90度です。移動方式の変更を伴うことがあります。
- `Render::SetTransform(id, x, y, z, sx, sy, sz)` は `ObjRender_SetPosition` → `ObjRender_SetScaleXYZ` の順です。2D は px、3D は空間座標、倍率1が等倍です。回転角と描画優先度を保ちます。移動と描画を兼ねるオブジェクトでは移動 X/Y、ルーズレーザーでは終端位置の更新も引き継ぎます。

### プレイモード・攻撃終了・タスク

[終了通知の受け方と、発射を止めて演出を待つ手順](attack-effects-v4.md)を参照してください。
