# 自機（12 件）

Reforge 1.0.1 · 配布用ソース `66d4b383903ef7f3587757765e9a820696f4aad7` · 静的調査（実機未検証）

[関数索引に戻る](functions.md)

<a id="stgPlayerFunction-CallSpell"></a>

## CallSpell

- 書式　`CallSpell()`
- 引数なし
- 処理　自機が発動条件を満たすとスペル管理オブジェクトを作成し EV_REQUEST_SPELL を要求する。
- 戻り値　返却なし
- 使用例　`CallSpell()`
- 注意　自機がないときは何もしない。イベントはbooleanを返す必要があり、falseなら発動を取り消す。
- 根拠　[登録 stgPlayerFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScript.cpp#L1314) / [実装 `StgStagePlayerScript::Func_CallSpell`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScriptPlayer.cpp#L432)

<a id="stgPlayerFunction-CreatePlayerShotA1"></a>

## CreatePlayerShotA1

- 書式　`CreatePlayerShotA1(x, y, speed, angle, damage, life, graphic)`
- 引数
  - `x`（real） ステージ内のX座標（px）
  - `y`（real） ステージ内のY座標（px）
  - `speed`（real） 速度（px/フレーム）
  - `angle`（real） 進行方向（度。右が0、下が90）
  - `damage`（real） 攻撃力
  - `life`（real） 弾の耐久値
  - `graphic`（real） 弾画像ID（32ビット整数）
- 処理　自機の通常弾を生成し、攻撃力と耐久値を設定する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 使用例　`CreatePlayerShotA1(192, 400, 8, 270, 5, 1, graphic)`
- 注意　画像IDの変換後、自機が存在し発射不可なら値を返さない。
- 根拠　[登録 stgPlayerFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScript.cpp#L1313) / [実装 `StgStagePlayerScript::Func_CreatePlayerShotA1`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScriptPlayer.cpp#L399)

<a id="stgPlayerFunction-GetSpellManageObject"></a>

## GetSpellManageObject

- 書式　`GetSpellManageObject()`
- 引数なし
- 処理　自機のスペル管理オブジェクトを探す。
- 戻り値　real 管理オブジェクトID。自機または管理対象がなければ−1。
- 注意　個々の攻撃判定のIDとは区別する。
- 根拠　[登録 stgPlayerFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScript.cpp#L1317) / [実装 `StgStagePlayerScript::Func_GetSpellManageObject`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScriptPlayer.cpp#L452)

<a id="stgPlayerFunction-LoadPlayerShotData"></a>

## LoadPlayerShotData

- 書式　`LoadPlayerShotData(path)`
- 引数
  - `path`（string） 読み込むファイルのパス
- 処理　パスを正規化して自機弾の定義を読み込む。
- 戻り値　boolean 読み込み処理の成否。
- 注意　同じファイルを強制的に読み直すには ReloadPlayerShotData を使う。
- 根拠　[登録 stgPlayerFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScript.cpp#L1315) / [実装 `StgStagePlayerScript::Func_LoadPlayerShotData`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScriptPlayer.cpp#L444)

<a id="stgPlayerFunction-ObjSpell_Create"></a>

## ObjSpell_Create

- 書式　`ObjSpell_Create()`
- 引数なし
- 処理　メインスレッドで自機スペルの攻撃オブジェクトを非アクティブな状態で作成する。
- 戻り値　real 作成したID。失敗時は−1。
- 使用例　`ObjSpell_Create()`
- 注意　有効化には ObjSpell_Regist を使う。
- 根拠　[登録 stgPlayerFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScript.cpp#L1320) / [実装 `StgStagePlayerScript::Func_ObjSpell_Create`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScriptPlayer.cpp#L471)

<a id="stgPlayerFunction-ObjSpell_Regist"></a>

## ObjSpell_Regist

- 書式　`ObjSpell_Regist(id)`
- 引数
  - `id`（real） 自機スペル攻撃オブジェクトID
- 処理　自機スペル攻撃オブジェクトを有効化する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 stgPlayerFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScript.cpp#L1321) / [実装 `StgStagePlayerScript::Func_ObjSpell_Regist`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScriptPlayer.cpp#L494)

<a id="stgPlayerFunction-ObjSpell_SetDamage"></a>

## ObjSpell_SetDamage

- 書式　`ObjSpell_SetDamage(id, damage)`
- 引数
  - `id`（real） 自機スペル攻撃オブジェクトID
  - `damage`（real） 攻撃力
- 処理　自機スペルの攻撃力を設定する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 stgPlayerFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScript.cpp#L1322) / [実装 `StgStagePlayerScript::Func_ObjSpell_SetDamage`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScriptPlayer.cpp#L505)

<a id="stgPlayerFunction-ObjSpell_SetEraseShot"></a>

## ObjSpell_SetEraseShot

- 書式　`ObjSpell_SetEraseShot(id, enabled)`
- 引数
  - `id`（real） 自機スペル攻撃オブジェクトID
  - `enabled`（boolean） 弾を消すならtrue
- 処理　自機スペルの弾消しの有効状態を設定する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 stgPlayerFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScript.cpp#L1324) / [実装 `StgStagePlayerScript::Func_ObjSpell_SetEraseShot`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScriptPlayer.cpp#L525)

<a id="stgPlayerFunction-ObjSpell_SetIntersectionCircle"></a>

## ObjSpell_SetIntersectionCircle

- 書式　`ObjSpell_SetIntersectionCircle(id, x, y, radius)`
- 引数
  - `id`（real） 自機スペル攻撃オブジェクトID
  - `x`（real） 中心X（px、整数）
  - `y`（real） 中心Y（px、整数）
  - `radius`（real） 半径（px、整数）
- 処理　自機スペルの当たり判定として円を登録する。
- 戻り値　返却なし
- 使用例　`ObjSpell_SetIntersectionCircle(id, 192, 224, 64)`
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 根拠　[登録 stgPlayerFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScript.cpp#L1325) / [実装 `StgStagePlayerScript::Func_ObjSpell_SetIntersectionCircle`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScriptPlayer.cpp#L535)

<a id="stgPlayerFunction-ObjSpell_SetIntersectionLine"></a>

## ObjSpell_SetIntersectionLine

- 書式　`ObjSpell_SetIntersectionLine(id, x1, y1, x2, y2, width)`
- 引数
  - `id`（real） 自機スペル攻撃オブジェクトID
  - `x1`（real） 始点X（px、整数）
  - `y1`（real） 始点Y（px、整数）
  - `x2`（real） 終点X（px、整数）
  - `y2`（real） 終点Y（px、整数）
  - `width`（real） 判定幅（px、整数）
- 処理　自機スペルの当たり判定として線分を登録する。
- 戻り値　返却なし
- 使用例　`ObjSpell_SetIntersectionLine(id, 80, 100, 180, 100, 6)`
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。
- 根拠　[登録 stgPlayerFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScript.cpp#L1326) / [実装 `StgStagePlayerScript::Func_ObjSpell_SetIntersectionLine`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScriptPlayer.cpp#L550)

<a id="stgPlayerFunction-ObjSpell_SetPenetration"></a>

## ObjSpell_SetPenetration

- 書式　`ObjSpell_SetPenetration(id, life)`
- 引数
  - `id`（real） 自機スペル攻撃オブジェクトID
  - `life`（real） 耐久値
- 処理　自機スペルの貫通力を設定する。
- 戻り値　返却なし
- 注意　対象がない場合や種類が違う場合は何もしない。
- 根拠　[登録 stgPlayerFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScript.cpp#L1323) / [実装 `StgStagePlayerScript::Func_ObjSpell_SetPenetration`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScriptPlayer.cpp#L515)

<a id="stgPlayerFunction-ReloadPlayerShotData"></a>

## ReloadPlayerShotData

- 書式　`ReloadPlayerShotData(path)`
- 引数
  - `path`（string） 読み込むファイルのパス
- 処理　パスを正規化して自機弾の定義を再読み込みする。
- 戻り値　boolean 読み込み処理の成否。
- 注意　同じファイルを強制的に読み直すには ReloadPlayerShotData を使う。
- 根拠　[登録 stgPlayerFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScript.cpp#L1316) / [実装 `StgStagePlayerScript::Func_ReloadPlayerShotData`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/TouhouDanmakufu/Common/StgStageScriptPlayer.cpp#L448)
