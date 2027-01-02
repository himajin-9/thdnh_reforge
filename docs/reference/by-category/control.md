# ゲーム制御・システム関連

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`AddArchiveFile`](#stgControlFunction-AddArchiveFile)
- [`AddGraze`](#stgControlFunction-AddGraze)
- [`AddPoint`](#stgControlFunction-AddPoint)
- [`AddScore`](#stgControlFunction-AddScore)
- [`GetFreePlayerScriptCount`](#stgControlFunction-GetFreePlayerScriptCount)
- [`GetFreePlayerScriptInfo`](#stgControlFunction-GetFreePlayerScriptInfo)
- [`GetGraze`](#stgControlFunction-GetGraze)
- [`GetLoadFreePlayerScriptList`](#stgControlFunction-GetLoadFreePlayerScriptList)
- [`GetPlayerID`](#stgControlFunction-GetPlayerID)
- [`GetPlayerReplayName`](#stgControlFunction-GetPlayerReplayName)
- [`GetPoint`](#stgControlFunction-GetPoint)
- [`GetReplayInfo`](#stgControlFunction-GetReplayInfo)
- [`GetReplayUserData`](#stgControlFunction-GetReplayUserData)
- [`GetScore`](#stgControlFunction-GetScore)
- [`GetStageTimeF`](#stgControlFunction-GetStageTimeF)
- [`GetStgFrameHeight`](#stgControlFunction-GetStgFrameHeight)
- [`GetStgFrameLeft`](#stgControlFunction-GetStgFrameLeft)
- [`GetStgFrameTop`](#stgControlFunction-GetStgFrameTop)
- [`GetStgFrameWidth`](#stgControlFunction-GetStgFrameWidth)
- [`GetValidReplayIndices`](#stgControlFunction-GetValidReplayIndices)
- [`IsReplay`](#stgControlFunction-IsReplay)
- [`IsReplayUserDataExists`](#stgControlFunction-IsReplayUserDataExists)
- [`IsValidReplayIndex`](#stgControlFunction-IsValidReplayIndex)
- [`LoadReplayList`](#stgControlFunction-LoadReplayList)
- [`SaveReplay`](#stgControlFunction-SaveReplay)
- [`SetReplayInfo`](#stgControlFunction-SetReplayInfo)
- [`SetReplayUserData`](#stgControlFunction-SetReplayUserData)

<a id="stgControlFunction-AddArchiveFile"></a>

## AddArchiveFile（引数：1）

- 書式　`AddArchiveFile(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　アーカイブを開きファイル管理に追加する。
- 戻り値　boolean 登録成功または同じパスが登録済みならtrue、開けなければfalse。
- 注意　別の登録済みアーカイブと収録キーが重複するとエラー。
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-AddArchiveFile)

---

<a id="stgControlFunction-AddGraze"></a>

## AddGraze（引数：1）

- 書式　`AddGraze(amount)`

**引数**

1. `amount`（real）増減量（整数）

- 処理　現在のステージのグレイズ数に加算する。負値なら減算する。
- 戻り値　返却なし
- 注意　ステージ情報がなければ何もしない。増減量と加算結果は符号付き64ビット整数の範囲に制限される。
- 使用例　`AddGraze(1)`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-AddGraze)

---

<a id="stgControlFunction-AddPoint"></a>

## AddPoint（引数：1）

- 書式　`AddPoint(amount)`

**引数**

1. `amount`（real）増減量（整数）

- 処理　現在のステージのポイントに加算する。負値なら減算する。
- 戻り値　返却なし
- 注意　ステージ情報がなければ何もしない。増減量と加算結果は符号付き64ビット整数の範囲に制限される。
- 使用例　`AddPoint(1)`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-AddPoint)

---

<a id="stgControlFunction-AddScore"></a>

## AddScore（引数：1）

- 書式　`AddScore(amount)`

**引数**

1. `amount`（real）増減量（整数）

- 処理　現在のステージのスコアに加算する。負値なら減算する。
- 戻り値　返却なし
- 注意　ステージ情報がなければ何もしない。増減量と加算結果は符号付き64ビット整数の範囲に制限される。
- 使用例　`AddScore(1)`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-AddScore)

---

<a id="stgControlFunction-GetFreePlayerScriptCount"></a>

## GetFreePlayerScriptCount（引数：0）

- 書式　`GetFreePlayerScriptCount()`

**引数：** なし


- 処理　自由選択用の自機スクリプト一覧を数える。
- 戻り値　real 現在の登録件数。
- 注意　一覧を更新するには GetLoadFreePlayerScriptList を使う。
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetFreePlayerScriptCount)

---

<a id="stgControlFunction-GetFreePlayerScriptInfo"></a>

## GetFreePlayerScriptInfo（引数：2）

- 書式　`GetFreePlayerScriptInfo(index, info)`

**引数**

1. `index`（real）一覧内の0始まりの添字
2. `info`（real）取得項目の整数定数

- 処理　自由選択用の一覧から自機スクリプト情報を取得する。
- 戻り値　string INFO_SCRIPT_PATH はパス、INFO_SCRIPT_ID は識別子、INFO_SCRIPT_TITLE は題名、INFO_SCRIPT_TEXT は説明、INFO_SCRIPT_IMAGE は画像パス、INFO_SCRIPT_REPLAY_NAME はリプレイ名。
- 注意　添字範囲外や項目の整数変換失敗はエラー。未知の項目は値なし。
- 使用例　`GetFreePlayerScriptInfo(0, INFO_SCRIPT_TITLE)`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetFreePlayerScriptInfo)

---

<a id="stgControlFunction-GetGraze"></a>

## GetGraze（引数：0）

- 書式　`GetGraze()`

**引数：** なし


- 処理　現在のステージのグレイズ数を読み出す。
- 戻り値　real グレイズ数。ステージ情報がなければ0。
- 注意　累積値はスクリプト数値の精度で返る。
- 使用例　`GetGraze()`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetGraze)

---

<a id="stgControlFunction-GetLoadFreePlayerScriptList"></a>

## GetLoadFreePlayerScriptList（引数：0）

- 書式　`GetLoadFreePlayerScriptList()`

**引数：** なし


- 処理　自機スクリプトのルートを検索し自由選択用の一覧を更新する。
- 戻り値　real 読み込んだ件数。
- 注意　一覧そのものは返さない。各項目は GetFreePlayerScriptInfo で読む。
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetLoadFreePlayerScriptList)

---

<a id="stgControlFunction-GetPlayerID"></a>

## GetPlayerID（引数：0）

- 書式　`GetPlayerID()`

**引数：** なし


- 処理　現在のステージの自機スクリプト情報を参照する。
- 戻り値　string 自機の識別子。情報がなければ空文字列。
- 注意　自機オブジェクトの数値IDとは別。
- 使用例　`GetPlayerID()`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetPlayerID)

---

<a id="stgControlFunction-GetPlayerReplayName"></a>

## GetPlayerReplayName（引数：0）

- 書式　`GetPlayerReplayName()`

**引数：** なし


- 処理　現在のステージの自機スクリプト情報を参照する。
- 戻り値　string 自機のリプレイ用の名前。情報がなければ空文字列。
- 注意　自機オブジェクトの数値IDとは別。
- 使用例　`GetPlayerReplayName()`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetPlayerReplayName)

---

<a id="stgControlFunction-GetPoint"></a>

## GetPoint（引数：0）

- 書式　`GetPoint()`

**引数：** なし


- 処理　現在のステージのポイントを読み出す。
- 戻り値　real ポイント。ステージ情報がなければ0。
- 注意　累積値はスクリプト数値の精度で返る。
- 使用例　`GetPoint()`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetPoint)

---

<a id="stgControlFunction-GetReplayInfo"></a>

## GetReplayInfo（引数：2）

- 書式　`GetReplayInfo(index, info)`

**引数**

1. `index`（real）リプレイ番号（0は REPLAY_INDEX_ACTIVE）
2. `info`（real）取得項目の整数定数

- 処理　指定リプレイの情報を参照する。
- 戻り値　REPLAY_FILE_PATH、REPLAY_DATE_TIME、REPLAY_USER_NAME、REPLAY_PLAYER_NAME、REPLAY_COMMENT は順にパス、日時（年/月/日 時:分）、ユーザー名、自機名、コメントのstring。REPLAY_TOTAL_SCORE と REPLAY_FPS_AVERAGE は総得点と平均FPSのreal。REPLAY_STAGE_INDEX_LIST、REPLAY_STAGE_START_SCORE_LIST、REPLAY_STAGE_LAST_SCORE_LIST は各面の番号、開始得点、終了得点のreal配列。
- 注意　対象不在や項目の整数変換失敗はエラー。未知の項目は値なし。
- 使用例　`GetReplayInfo(1, REPLAY_TOTAL_SCORE)`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetReplayInfo)

---

<a id="stgControlFunction-GetReplayUserData"></a>

## GetReplayUserData（引数：2）

- 書式　`GetReplayUserData(index, key)`

**引数**

1. `index`（real）リプレイ番号（0は REPLAY_INDEX_ACTIVE）
2. `key`（string）ユーザーデータのキー

- 処理　指定リプレイのキーを検索する。
- 戻り値　任意 保存された値。キーがなければ値なし。
- 注意　リプレイ自体がなければエラー。
- 使用例　`GetReplayUserData(1, "route")`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetReplayUserData)

---

<a id="stgControlFunction-GetScore"></a>

## GetScore（引数：0）

- 書式　`GetScore()`

**引数：** なし


- 処理　現在のステージのスコアを読み出す。
- 戻り値　real スコア。ステージ情報がなければ0。
- 注意　累積値はスクリプト数値の精度で返る。
- 使用例　`GetScore()`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetScore)

---

<a id="stgControlFunction-GetStageTimeF"></a>

## GetStageTimeF（引数：0）

- 書式　`GetStageTimeF()`

**引数：** なし


- 処理　ステージの現在のフレーム番号を取得する。
- 戻り値　real 現在のフレーム番号。
- 注意　ステージ情報がなければ0。
- 使用例　`GetStageTimeF()`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetStageTimeF)

---

<a id="stgControlFunction-GetStgFrameHeight"></a>

## GetStgFrameHeight（引数：0）

- 書式　`GetStgFrameHeight()`

**引数：** なし


- 処理　ステージ描画矩形の高さ（下端−上端）を調べる。
- 戻り値　real 高さ（下端−上端）（px）。
- 注意　ステージ情報がなければ0。
- 使用例　`GetStgFrameHeight()`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetStgFrameHeight)

---

<a id="stgControlFunction-GetStgFrameLeft"></a>

## GetStgFrameLeft（引数：0）

- 書式　`GetStgFrameLeft()`

**引数：** なし


- 処理　ステージ描画矩形の左端を調べる。
- 戻り値　real 左端（px）。
- 注意　ステージ情報がなければ0。
- 使用例　`GetStgFrameLeft()`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetStgFrameLeft)

---

<a id="stgControlFunction-GetStgFrameTop"></a>

## GetStgFrameTop（引数：0）

- 書式　`GetStgFrameTop()`

**引数：** なし


- 処理　ステージ描画矩形の上端を調べる。
- 戻り値　real 上端（px）。
- 注意　ステージ情報がなければ0。
- 使用例　`GetStgFrameTop()`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetStgFrameTop)

---

<a id="stgControlFunction-GetStgFrameWidth"></a>

## GetStgFrameWidth（引数：0）

- 書式　`GetStgFrameWidth()`

**引数：** なし


- 処理　ステージ描画矩形の幅（右端−左端）を調べる。
- 戻り値　real 幅（右端−左端）（px）。
- 注意　ステージ情報がなければ0。
- 使用例　`GetStgFrameWidth()`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetStgFrameWidth)

---

<a id="stgControlFunction-GetValidReplayIndices"></a>

## GetValidReplayIndices（引数：0）

- 書式　`GetValidReplayIndices()`

**引数：** なし


- 処理　リプレイ一覧から利用できる番号を列挙する。
- 戻り値　real配列 登録済みの番号。
- 注意　番号が連続するとは限らない。
- 使用例　`GetValidReplayIndices()`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetValidReplayIndices)

---

<a id="stgControlFunction-IsReplay"></a>

## IsReplay（引数：0）

- 書式　`IsReplay()`

**引数：** なし


- 処理　現在のステージがリプレイ再生中か調べる。
- 戻り値　boolean 再生中ならtrue。
- 注意　ステージ情報がなければfalse。
- 使用例　`IsReplay()`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-IsReplay)

---

<a id="stgControlFunction-IsReplayUserDataExists"></a>

## IsReplayUserDataExists（引数：2）

- 書式　`IsReplayUserDataExists(index, key)`

**引数**

1. `index`（real）リプレイ番号（0は REPLAY_INDEX_ACTIVE）
2. `key`（string）ユーザーデータのキー

- 処理　指定リプレイにキーがあるか調べる。
- 戻り値　boolean キーがあればtrue。
- 注意　リプレイ自体がなければエラー。
- 使用例　`IsReplayUserDataExists(1, "route")`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-IsReplayUserDataExists)

---

<a id="stgControlFunction-IsValidReplayIndex"></a>

## IsValidReplayIndex（引数：1）

- 書式　`IsValidReplayIndex(index)`

**引数**

1. `index`（real）一覧のリプレイ番号

- 処理　指定番号の情報がリプレイ一覧に登録済みか確認する。
- 戻り値　boolean 登録済みならtrue。
- 注意　現在の保存対象を特別扱いしない。
- 使用例　`IsValidReplayIndex(1)`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-IsValidReplayIndex)

---

<a id="stgControlFunction-LoadReplayList"></a>

## LoadReplayList（引数：0）

- 書式　`LoadReplayList()`

**引数：** なし


- 処理　メインスクリプトのパスを基にリプレイ一覧を読み込む。
- 戻り値　返却なし
- 注意　有効な番号は GetValidReplayIndices で取得する。
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-LoadReplayList)

---

<a id="stgControlFunction-SaveReplay"></a>

## SaveReplay（引数：2）

- 書式　`SaveReplay(index, name)`

**引数**

1. `index`（real）保存先の正の整数番号
2. `name`（string）記録するユーザー名

- 処理　現在のリプレイをメインスクリプトの保存先に番号付きのファイルとして書き出す。
- 戻り値　boolean 保存処理の成否。
- 注意　保存対象がない場合や番号が整数化後に0以下の場合はエラー。既存の番号への保存に注意。
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-SaveReplay)

---

<a id="stgControlFunction-SetReplayInfo"></a>

## SetReplayInfo（引数：2）

- 書式　`SetReplayInfo(info, text)`

**引数**

1. `info`（real）REPLAY_COMMENT
2. `text`（string）コメント

- 処理　保存対象リプレイのコメントを更新する。
- 戻り値　返却なし
- 注意　保存対象がなければエラー。ほかの項目は変更しない。
- 使用例　`SetReplayInfo(REPLAY_COMMENT, "練習")`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-SetReplayInfo)

---

<a id="stgControlFunction-SetReplayUserData"></a>

## SetReplayUserData（引数：2）

- 書式　`SetReplayUserData(key, item)`

**引数**

1. `key`（string）ユーザーデータのキー
2. `item`（任意）保存する値

- 処理　保存対象のリプレイにキーと値を登録する。
- 戻り値　返却なし
- 注意　保存対象がなければエラー。ファイルへの保存は SaveReplay で行う。
- 使用例　`SetReplayUserData("route", 2)`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-SetReplayUserData)

---

