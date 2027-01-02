# ゲーム制御（50件）

[関数索引](functions.md)

<a id="stgControlFunction-AddArchiveFile"></a>

## AddArchiveFile

- 書式　`AddArchiveFile(path)`
- `path`（string）読み込むファイルのパス
- 処理　アーカイブを開きファイル管理に追加する。
- 戻り値　boolean 登録成功または同じパスが登録済みならtrue、開けなければfalse。
- 注意　別の登録済みアーカイブと収録キーが重複するとエラー。

<a id="stgControlFunction-AddGraze"></a>

## AddGraze

- 書式　`AddGraze(amount)`
- `amount`（real）増減量（整数）
- 処理　現在のステージのグレイズ数に加算する。負値なら減算する。
- 戻り値　返却なし
- 注意　ステージ情報がなければ何もしない。増減量と加算結果は符号付き64ビット整数の範囲に制限される。
- 使用例　`AddGraze(1)`

<a id="stgControlFunction-AddPoint"></a>

## AddPoint

- 書式　`AddPoint(amount)`
- `amount`（real）増減量（整数）
- 処理　現在のステージのポイントに加算する。負値なら減算する。
- 戻り値　返却なし
- 注意　ステージ情報がなければ何もしない。増減量と加算結果は符号付き64ビット整数の範囲に制限される。
- 使用例　`AddPoint(1)`

<a id="stgControlFunction-AddReplayTargetVirtualKey"></a>

## AddReplayTargetVirtualKey

- 書式　`AddReplayTargetVirtualKey(id)`
- `id`（real）仮想キーID（整数）
- 処理　仮想キーをリプレイ記録対象に追加する。実行中のキー記録管理にも反映する。
- 戻り値　返却なし
- 注意　IDの整数変換失敗はエラー。キー割当そのものは AddVirtualKey で行う。

<a id="stgControlFunction-AddScore"></a>

## AddScore

- 書式　`AddScore(amount)`
- `amount`（real）増減量（整数）
- 処理　現在のステージのスコアに加算する。負値なら減算する。
- 戻り値　返却なし
- 注意　ステージ情報がなければ何もしない。増減量と加算結果は符号付き64ビット整数の範囲に制限される。
- 使用例　`AddScore(1)`

<a id="stgControlFunction-AddVirtualKey"></a>

## AddVirtualKey

- 書式　`AddVirtualKey(id, key, button)`
- `id`（real）仮想キーID（整数）
- `key`（real）キーボードのキーコード（整数）
- `button`（real）パッドのボタン番号（整数）
- 処理　現在選択中のパッドとキーボードを仮想キーに割り当てる。
- 戻り値　返却なし
- 注意　IDの整数変換失敗はエラー。ほかの2値の変換失敗なら登録しない。

<a id="stgControlFunction-ClearInvalidRenderPriority"></a>

## ClearInvalidRenderPriority

- 書式　`ClearInvalidRenderPriority()`
- 処理　描画の除外範囲を解除する。
- 戻り値　返却なし
- 注意　開始と終了の両方を−1に戻す。

<a id="stgControlFunction-GetCurrentFps"></a>

## GetCurrentFps

- 書式　`GetCurrentFps()`
- 処理　FPS制御部から現在の更新頻度を読む。
- 戻り値　real 更新回数（フレーム/秒）。
- 注意　リプレイ記録値は GetReplayFps で取得する。
- 使用例　`GetCurrentFps()`

<a id="stgControlFunction-GetFreePlayerScriptCount"></a>

## GetFreePlayerScriptCount

- 書式　`GetFreePlayerScriptCount()`
- 処理　自由選択用の自機スクリプト一覧を数える。
- 戻り値　real 現在の登録件数。
- 注意　一覧を更新するには GetLoadFreePlayerScriptList を使う。

<a id="stgControlFunction-GetFreePlayerScriptInfo"></a>

## GetFreePlayerScriptInfo

- 書式　`GetFreePlayerScriptInfo(index, info)`
- `index`（real）一覧内の0始まりの添字
- `info`（real）取得項目の整数定数
- 処理　自由選択用の一覧から自機スクリプト情報を取得する。
- 戻り値　string INFO_SCRIPT_PATH はパス、INFO_SCRIPT_ID は識別子、INFO_SCRIPT_TITLE は題名、INFO_SCRIPT_TEXT は説明、INFO_SCRIPT_IMAGE は画像パス、INFO_SCRIPT_REPLAY_NAME はリプレイ名。
- 注意　添字範囲外や項目の整数変換失敗はエラー。未知の項目は値なし。
- 使用例　`GetFreePlayerScriptInfo(0, INFO_SCRIPT_TITLE)`

<a id="stgControlFunction-GetGraze"></a>

## GetGraze

- 書式　`GetGraze()`
- 処理　現在のステージのグレイズ数を読み出す。
- 戻り値　real グレイズ数。ステージ情報がなければ0。
- 注意　累積値はスクリプト数値の精度で返る。
- 使用例　`GetGraze()`

<a id="stgControlFunction-GetLoadFreePlayerScriptList"></a>

## GetLoadFreePlayerScriptList

- 書式　`GetLoadFreePlayerScriptList()`
- 処理　自機スクリプトのルートを検索し自由選択用の一覧を更新する。
- 戻り値　real 読み込んだ件数。
- 注意　一覧そのものは返さない。各項目は GetFreePlayerScriptInfo で読む。

<a id="stgControlFunction-GetMainPackageScriptPath"></a>

## GetMainPackageScriptPath

- 書式　`GetMainPackageScriptPath()`
- 処理　パッケージのメインスクリプト情報を参照する。
- 戻り値　string メインファイルのパス。パッケージ制御部がなければ空文字列。
- 注意　ステージ側のパスには GetMainStgScriptPath を使う。

<a id="stgControlFunction-GetPackageTime"></a>

## GetPackageTime

- 書式　`GetPackageTime()`
- 処理　パッケージの経過時間（ミリ秒）を取得する。
- 戻り値　real 経過時間（ミリ秒）。
- 注意　パッケージ情報がなければ0。
- 使用例　`GetPackageTime()`

<a id="stgControlFunction-GetPlayerID"></a>

## GetPlayerID

- 書式　`GetPlayerID()`
- 処理　現在のステージの自機スクリプト情報を参照する。
- 戻り値　string 自機の識別子。情報がなければ空文字列。
- 注意　自機オブジェクトの数値IDとは別。
- 使用例　`GetPlayerID()`

<a id="stgControlFunction-GetPlayerReplayName"></a>

## GetPlayerReplayName

- 書式　`GetPlayerReplayName()`
- 処理　現在のステージの自機スクリプト情報を参照する。
- 戻り値　string 自機のリプレイ用の名前。情報がなければ空文字列。
- 注意　自機オブジェクトの数値IDとは別。
- 使用例　`GetPlayerReplayName()`

<a id="stgControlFunction-GetPoint"></a>

## GetPoint

- 書式　`GetPoint()`
- 処理　現在のステージのポイントを読み出す。
- 戻り値　real ポイント。ステージ情報がなければ0。
- 注意　累積値はスクリプト数値の精度で返る。
- 使用例　`GetPoint()`

<a id="stgControlFunction-GetReplayInfo"></a>

## GetReplayInfo

- 書式　`GetReplayInfo(index, info)`
- `index`（real）リプレイ番号（0は REPLAY_INDEX_ACTIVE）
- `info`（real）取得項目の整数定数
- 処理　指定リプレイの情報を参照する。
- 戻り値　REPLAY_FILE_PATH、REPLAY_DATE_TIME、REPLAY_USER_NAME、REPLAY_PLAYER_NAME、REPLAY_COMMENT は順にパス、日時（年/月/日 時:分）、ユーザー名、自機名、コメントのstring。REPLAY_TOTAL_SCORE と REPLAY_FPS_AVERAGE は総得点と平均FPSのreal。REPLAY_STAGE_INDEX_LIST、REPLAY_STAGE_START_SCORE_LIST、REPLAY_STAGE_LAST_SCORE_LIST は各面の番号、開始得点、終了得点のreal配列。
- 注意　対象不在や項目の整数変換失敗はエラー。未知の項目は値なし。
- 使用例　`GetReplayInfo(1, REPLAY_TOTAL_SCORE)`

<a id="stgControlFunction-GetReplayUserData"></a>

## GetReplayUserData

- 書式　`GetReplayUserData(index, key)`
- `index`（real）リプレイ番号（0は REPLAY_INDEX_ACTIVE）
- `key`（string）ユーザーデータのキー
- 処理　指定リプレイのキーを検索する。
- 戻り値　任意 保存された値。キーがなければ値なし。
- 注意　リプレイ自体がなければエラー。
- 使用例　`GetReplayUserData(1, "route")`

<a id="stgControlFunction-GetReservedRenderTargetName"></a>

## GetReservedRenderTargetName

- 書式　`GetReservedRenderTargetName(index)`
- `index`（real）予約先の番号（整数）
- 処理　予約描画先に使う名前を番号から組み立てる。
- 戻り値　string `__RESERVED_RENDER_TARGET__` に十進の番号を付けた名前。
- 注意　整数変換失敗はエラー。生成した名前の描画先が存在するかは検査しない。
- 使用例　`GetReservedRenderTargetName(0)`

<a id="stgControlFunction-GetScore"></a>

## GetScore

- 書式　`GetScore()`
- 処理　現在のステージのスコアを読み出す。
- 戻り値　real スコア。ステージ情報がなければ0。
- 注意　累積値はスクリプト数値の精度で返る。
- 使用例　`GetScore()`

<a id="stgControlFunction-GetScriptInfoA1"></a>

## GetScriptInfoA1

- 書式　`GetScriptInfoA1(path, info)`
- `path`（string）読み込むファイルのパス
- `info`（real）取得項目の整数定数
- 処理　パスに対応する情報を取得し、既に読み取ったパスならキャッシュを使う。
- 戻り値　string INFO_SCRIPT_PATH はパス、INFO_SCRIPT_ID は識別子、INFO_SCRIPT_TITLE は題名、INFO_SCRIPT_TEXT は説明、INFO_SCRIPT_IMAGE は画像パス、INFO_SCRIPT_REPLAY_NAME はリプレイ名。INFO_SCRIPT_TYPE はrealの種別番号。
- 注意　読取不能や項目の整数変換失敗はエラー。未知の項目は値なし。
- 使用例　`GetScriptInfoA1(path, INFO_SCRIPT_TITLE)`

<a id="stgControlFunction-GetScriptPathList"></a>

## GetScriptPathList

- 書式　`GetScriptPathList(path, kind)`
- `path`（string）検索先を含むパス
- `kind`（real）スクリプト種別または TYPE_SCRIPT_ALL
- 処理　ディレクトリ部分のファイルを調べ、認識した対象スクリプトの情報をキャッシュする。
- 戻り値　string配列 正規化したパス一覧。種別の整数変換失敗時は空配列。
- 注意　除外拡張子やスクリプト情報を読めないファイルは飛ばす。

<a id="stgControlFunction-GetStageTime"></a>

## GetStageTime

- 書式　`GetStageTime()`
- 処理　ステージの経過時間（ミリ秒）を取得する。
- 戻り値　real 経過時間（ミリ秒）。
- 注意　ステージ情報がなければ0。
- 使用例　`GetStageTime()`

<a id="stgControlFunction-GetStageTimeF"></a>

## GetStageTimeF

- 書式　`GetStageTimeF()`
- 処理　ステージの現在のフレーム番号を取得する。
- 戻り値　real 現在のフレーム番号。
- 注意　ステージ情報がなければ0。
- 使用例　`GetStageTimeF()`

<a id="stgControlFunction-GetStgFrameHeight"></a>

## GetStgFrameHeight

- 書式　`GetStgFrameHeight()`
- 処理　ステージ描画矩形の高さ（下端−上端）を調べる。
- 戻り値　real 高さ（下端−上端）（px）。
- 注意　ステージ情報がなければ0。
- 使用例　`GetStgFrameHeight()`

<a id="stgControlFunction-GetStgFrameLeft"></a>

## GetStgFrameLeft

- 書式　`GetStgFrameLeft()`
- 処理　ステージ描画矩形の左端を調べる。
- 戻り値　real 左端（px）。
- 注意　ステージ情報がなければ0。
- 使用例　`GetStgFrameLeft()`

<a id="stgControlFunction-GetStgFrameTop"></a>

## GetStgFrameTop

- 書式　`GetStgFrameTop()`
- 処理　ステージ描画矩形の上端を調べる。
- 戻り値　real 上端（px）。
- 注意　ステージ情報がなければ0。
- 使用例　`GetStgFrameTop()`

<a id="stgControlFunction-GetStgFrameWidth"></a>

## GetStgFrameWidth

- 書式　`GetStgFrameWidth()`
- 処理　ステージ描画矩形の幅（右端−左端）を調べる。
- 戻り値　real 幅（右端−左端）（px）。
- 注意　ステージ情報がなければ0。
- 使用例　`GetStgFrameWidth()`

<a id="stgControlFunction-GetValidReplayIndices"></a>

## GetValidReplayIndices

- 書式　`GetValidReplayIndices()`
- 処理　リプレイ一覧から利用できる番号を列挙する。
- 戻り値　real配列 登録済みの番号。
- 注意　番号が連続するとは限らない。
- 使用例　`GetValidReplayIndices()`

<a id="stgControlFunction-IsReplay"></a>

## IsReplay

- 書式　`IsReplay()`
- 処理　現在のステージがリプレイ再生中か調べる。
- 戻り値　boolean 再生中ならtrue。
- 注意　ステージ情報がなければfalse。
- 使用例　`IsReplay()`

<a id="stgControlFunction-IsReplayUserDataExists"></a>

## IsReplayUserDataExists

- 書式　`IsReplayUserDataExists(index, key)`
- `index`（real）リプレイ番号（0は REPLAY_INDEX_ACTIVE）
- `key`（string）ユーザーデータのキー
- 処理　指定リプレイにキーがあるか調べる。
- 戻り値　boolean キーがあればtrue。
- 注意　リプレイ自体がなければエラー。
- 使用例　`IsReplayUserDataExists(1, "route")`

<a id="stgControlFunction-IsValidReplayIndex"></a>

## IsValidReplayIndex

- 書式　`IsValidReplayIndex(index)`
- `index`（real）一覧のリプレイ番号
- 処理　指定番号の情報がリプレイ一覧に登録済みか確認する。
- 戻り値　boolean 登録済みならtrue。
- 注意　現在の保存対象を特別扱いしない。
- 使用例　`IsValidReplayIndex(1)`

<a id="stgControlFunction-LoadCommonDataAreaA1"></a>

## LoadCommonDataAreaA1

- 書式　`LoadCommonDataAreaA1(area)`
- `area`（string）共通データの領域名
- 処理　メインスクリプトと領域名に対応する標準パスから共通データを読み込んで指定領域を置き換える。
- 戻り値　boolean 読込成功ならtrue。読込や復元の失敗ならfalse。
- 注意　復元完了までは既存領域を置き換えない。
- 使用例　`LoadCommonDataAreaA1("settings")`

<a id="stgControlFunction-LoadCommonDataAreaA2"></a>

## LoadCommonDataAreaA2

- 書式　`LoadCommonDataAreaA2(area, path)`
- `area`（string）共通データの領域名
- `path`（string）読み込むファイルのパス
- 処理　指定したファイルから共通データを読み込んで指定領域を置き換える。
- 戻り値　boolean 読込成功ならtrue。読込や復元の失敗ならfalse。
- 注意　復元完了までは既存領域を置き換えない。

<a id="stgControlFunction-LoadReplayList"></a>

## LoadReplayList

- 書式　`LoadReplayList()`
- 処理　メインスクリプトのパスを基にリプレイ一覧を読み込む。
- 戻り値　返却なし
- 注意　有効な番号は GetValidReplayIndices で取得する。

<a id="stgControlFunction-RenderToTextureA1"></a>

## RenderToTextureA1

- 書式　`RenderToTextureA1(name, low, high, clear)`
- `name`（string）描画先テクスチャ名
- `low`（real）開始描画優先度（整数）
- `high`（real）終了描画優先度（整数）
- `clear`（boolean）先に消去するならtrue
- 処理　指定優先度範囲のスクリプトオブジェクトをテクスチャへ描画する。
- 戻り値　返却なし
- 注意　描画先を取得できなければ描画しない。区分数をNとして開始は0～N+1、終了は−1～Nに制限する。
- 使用例　`RenderToTextureA1("buffer", 20, 40, true)`

<a id="stgControlFunction-RenderToTextureB1"></a>

## RenderToTextureB1

- 書式　`RenderToTextureB1(name, id, clear)`
- `name`（string）描画先テクスチャ名
- `id`（real）描画オブジェクトID
- `clear`（boolean）先に消去するならtrue
- 処理　指定した描画オブジェクトをテクスチャへ描画する。
- 戻り値　返却なし
- 注意　描画先を取得できなければ描画しない。対象が無効な場合も描画しない。
- 使用例　`RenderToTextureB1("buffer", id, false)`

<a id="stgControlFunction-SaveCommonDataAreaA1"></a>

## SaveCommonDataAreaA1

- 書式　`SaveCommonDataAreaA1(area)`
- `area`（string）共通データの領域名
- 処理　共通データの指定領域をメインスクリプトと領域名に対応する標準パスに保存する。
- 戻り値　boolean 保存に成功すればtrue。領域がないか保存失敗ならfalse。
- 注意　保存結果を確認してから処理を続ける。
- 使用例　`SaveCommonDataAreaA1("settings")`

<a id="stgControlFunction-SaveCommonDataAreaA2"></a>

## SaveCommonDataAreaA2

- 書式　`SaveCommonDataAreaA2(area, path)`
- `area`（string）共通データの領域名
- `path`（string）保存先ファイルのパス
- 処理　共通データの指定領域を指定したファイルに保存する。
- 戻り値　boolean 保存に成功すればtrue。領域がないか保存失敗ならfalse。
- 注意　保存結果を確認してから処理を続ける。

<a id="stgControlFunction-SaveReplay"></a>

## SaveReplay

- 書式　`SaveReplay(index, name)`
- `index`（real）保存先の正の整数番号
- `name`（string）記録するユーザー名
- 処理　現在のリプレイをメインスクリプトの保存先に番号付きのファイルとして書き出す。
- 戻り値　boolean 保存処理の成否。
- 注意　保存対象がない場合や番号が整数化後に0以下の場合はエラー。既存の番号への保存に注意。

<a id="stgControlFunction-SaveSnapShotA1"></a>

## SaveSnapShotA1

- 書式　`SaveSnapShotA1(path)`
- `path`（string）書き出し先のパス
- 処理　優先度0～100のオブジェクトを描画し、画面全体をBMP形式で保存する。
- 戻り値　返却なし
- 注意　拡張子で画像形式は変わらない。成功の戻り値はない。
- 使用例　`SaveSnapShotA1("screen.bmp")`

<a id="stgControlFunction-SaveSnapShotA2"></a>

## SaveSnapShotA2

- 書式　`SaveSnapShotA2(path, left, top, right, bottom)`
- `path`（string）書き出し先のパス
- `left`（real）左端（px、整数）
- `top`（real）上端（px、整数）
- `right`（real）右端（px、整数）
- `bottom`（real）下端（px、整数）
- 処理　優先度0～100のオブジェクトを描画し、指定矩形をBMP形式で保存する。
- 戻り値　返却なし
- 注意　拡張子で画像形式は変わらない。成功の戻り値はない。
- 使用例　`SaveSnapShotA2("frame.bmp", 0, 0, 192, 224)`

<a id="stgControlFunction-SetEndSceneScriptPath"></a>

## SetEndSceneScriptPath

- 書式　`SetEndSceneScriptPath(path)`
- `path`（string）読み込むファイルのパス
- 処理　終了画面で使うスクリプトのパスをシステム情報に設定する。
- 戻り値　返却なし
- 注意　設定時にスクリプトの読込や実行は行わない。

<a id="stgControlFunction-SetInvalidRenderPriorityA1"></a>

## SetInvalidRenderPriorityA1

- 書式　`SetInvalidRenderPriorityA1(low, high)`
- `low`（real）開始描画優先度（整数）
- `high`（real）終了描画優先度（整数）
- 処理　通常描画から除外する優先度の範囲を設定する。
- 戻り値　返却なし
- 注意　整数変換できなければ何もしない。描画区分数をNとして開始は−1～N+1、終了は−1～Nに制限する。

<a id="stgControlFunction-SetPauseScriptPath"></a>

## SetPauseScriptPath

- 書式　`SetPauseScriptPath(path)`
- `path`（string）読み込むファイルのパス
- 処理　ポーズ画面で使うスクリプトのパスをシステム情報に設定する。
- 戻り値　返却なし
- 注意　設定時にスクリプトの読込や実行は行わない。

<a id="stgControlFunction-SetReplayInfo"></a>

## SetReplayInfo

- 書式　`SetReplayInfo(info, text)`
- `info`（real）REPLAY_COMMENT
- `text`（string）コメント
- 処理　保存対象リプレイのコメントを更新する。
- 戻り値　返却なし
- 注意　保存対象がなければエラー。ほかの項目は変更しない。
- 使用例　`SetReplayInfo(REPLAY_COMMENT, "練習")`

<a id="stgControlFunction-SetReplaySaveSceneScriptPath"></a>

## SetReplaySaveSceneScriptPath

- 書式　`SetReplaySaveSceneScriptPath(path)`
- `path`（string）読み込むファイルのパス
- 処理　リプレイ保存画面で使うスクリプトのパスをシステム情報に設定する。
- 戻り値　返却なし
- 注意　設定時にスクリプトの読込や実行は行わない。

<a id="stgControlFunction-SetReplayUserData"></a>

## SetReplayUserData

- 書式　`SetReplayUserData(key, item)`
- `key`（string）ユーザーデータのキー
- `item`（任意）保存する値
- 処理　保存対象のリプレイにキーと値を登録する。
- 戻り値　返却なし
- 注意　保存対象がなければエラー。ファイルへの保存は SaveReplay で行う。
- 使用例　`SetReplayUserData("route", 2)`

<a id="stgControlFunction-SetSkipModeKey"></a>

## SetSkipModeKey

- 書式　`SetSkipModeKey(key)`
- `key`（real）高速実行に使うキーコード（整数）
- 処理　FPS制御部の高速実行キーを変更する。
- 戻り値　返却なし
- 注意　整数変換失敗はエラー。初期値は左Ctrl。
