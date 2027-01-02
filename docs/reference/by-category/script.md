# スクリプト操作・イベント

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`CloseScript`](#commonFunction-CloseScript)
- [`GetEventArgument`](#commonFunction-GetEventArgument)
- [`GetEventType`](#commonFunction-GetEventType)
- [`GetOwnScriptID`](#commonFunction-GetOwnScriptID)
- [`GetScriptArgument`](#commonFunction-GetScriptArgument)
- [`GetScriptArgumentCount`](#commonFunction-GetScriptArgumentCount)
- [`GetScriptResult`](#commonFunction-GetScriptResult)
- [`IsCloseScript`](#commonFunction-IsCloseScript)
- [`LoadScript`](#commonFunction-LoadScript)
- [`LoadScriptInThread`](#commonFunction-LoadScriptInThread)
- [`NotifyEvent`](#commonFunction-NotifyEvent)
- [`NotifyEventAll`](#commonFunction-NotifyEventAll)
- [`SetAutoDeleteObject`](#commonFunction-SetAutoDeleteObject)
- [`SetScriptArgument`](#commonFunction-SetScriptArgument)
- [`SetScriptResult`](#commonFunction-SetScriptResult)
- [`StartScript`](#commonFunction-StartScript)
- [`EndScript`](#eventFunction-EndScript)
- [`GetEventValue`](#eventFunction-GetEventValue)
- [`GetTarget`](#eventFunction-GetTarget)
- [`IsSkip`](#eventFunction-IsSkip)
- [`SetEventValue`](#eventFunction-SetEventValue)
- [`CloseStgScene`](#stgFunction-CloseStgScene)
- [`GetScriptInfoA1`](#stgControlFunction-GetScriptInfoA1)

<a id="commonFunction-CloseScript"></a>

## CloseScript（引数：1）

- 書式　`CloseScript(id)`

**引数**

1. `id`（real）実行中のスクリプトID

- 処理　実行一覧で該当するスクリプトを終了処理に渡す。
- 戻り値　返却なし
- 注意　該当しなければ何もしない。
- 使用例　`CloseScript(id)`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-CloseScript)

---

<a id="stgFunction-CloseStgScene"></a>

## CloseStgScene（引数：0）

- 書式　`CloseStgScene()`

**引数：** なし


- 処理　現在のステージ情報に終了フラグを立てる。
- 戻り値　返却なし
- 注意　呼び出し位置で処理を即座に中断する命令ではない。
- 使用例　`CloseStgScene()`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-CloseStgScene)

---

<a id="eventFunction-EndScript"></a>

## EndScript（引数：0）

- 書式　`EndScript()`

**引数：** なし


- 処理　イベントスクリプトの終了フラグを立てる。
- 戻り値　返却なし
- 注意　即時の制御移動は行わない。
- 使用例　`EndScript()`
- 対応元　[eventFunction](../eventFunction.md#eventFunction-EndScript)

---

<a id="commonFunction-GetEventArgument"></a>

## GetEventArgument（引数：1）

- 書式　`GetEventArgument(index)`

**引数**

1. `index`（real）0始まりの添字

- 処理　処理中のイベント引数を優先し、なければ保存されたイベント引数を読む。
- 戻り値　任意 指定した引数
- 注意　非負の整数範囲内で小数部を切り捨てる。範囲外はエラー。
- 使用例　`GetEventArgument(0)`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-GetEventArgument)

---

<a id="commonFunction-GetEventType"></a>

## GetEventType（引数：0）

- 書式　`GetEventType()`

**引数：** なし


- 処理　現在のイベント種別を読み取る。
- 戻り値　real イベント種別番号
- 注意　イベント処理中に参照する。
- 使用例　`GetEventType()`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-GetEventType)

---

<a id="eventFunction-GetEventValue"></a>

## GetEventValue（引数：1）

- 書式　`GetEventValue(name)`

**引数**

1. `name`（string）既存の変数名

- 処理　イベント変数を読み、スクリプトの値に変換する。
- 戻り値　real・boolean・string 格納値
- 注意　変数がなければエラー、対応外の型なら値なし。
- 使用例　`GetEventValue("score")`
- 対応元　[eventFunction](../eventFunction.md#eventFunction-GetEventValue)

---

<a id="commonFunction-GetOwnScriptID"></a>

## GetOwnScriptID（引数：0）

- 書式　`GetOwnScriptID()`

**引数：** なし


- 処理　現在実行中のスクリプトを識別する。
- 戻り値　real 自分のスクリプトID
- 注意　オブジェクトIDとは別に扱う。
- 使用例　`GetOwnScriptID()`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-GetOwnScriptID)

---

<a id="commonFunction-GetScriptArgument"></a>

## GetScriptArgument（引数：1）

- 書式　`GetScriptArgument(index)`

**引数**

1. `index`（real）0始まりの添字

- 処理　現在のスクリプトの引数を参照する。
- 戻り値　任意 指定位置に格納された値
- 注意　0～2147483647 の範囲で小数部を切り捨てる。不正な添字や範囲外はエラー。
- 使用例　`GetScriptArgument(0)`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-GetScriptArgument)

---

<a id="commonFunction-GetScriptArgumentCount"></a>

## GetScriptArgumentCount（引数：0）

- 書式　`GetScriptArgumentCount()`

**引数：** なし


- 処理　現在のスクリプトの引数リストを数える。
- 戻り値　real 引数の個数
- 注意　添字の上限は個数より1小さい。
- 使用例　`GetScriptArgumentCount()`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-GetScriptArgumentCount)

---

<a id="stgControlFunction-GetScriptInfoA1"></a>

## GetScriptInfoA1（引数：2）

- 書式　`GetScriptInfoA1(path, info)`

**引数**

1. `path`（string）読み込むファイルのパス
2. `info`（real）取得項目の整数定数

- 処理　パスに対応する情報を取得し、既に読み取ったパスならキャッシュを使う。
- 戻り値　string INFO_SCRIPT_PATH はパス、INFO_SCRIPT_ID は識別子、INFO_SCRIPT_TITLE は題名、INFO_SCRIPT_TEXT は説明、INFO_SCRIPT_IMAGE は画像パス、INFO_SCRIPT_REPLAY_NAME はリプレイ名。INFO_SCRIPT_TYPE はrealの種別番号。
- 注意　読取不能や項目の整数変換失敗はエラー。未知の項目は値なし。
- 使用例　`GetScriptInfoA1(path, INFO_SCRIPT_TITLE)`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-GetScriptInfoA1)

---

<a id="commonFunction-GetScriptResult"></a>

## GetScriptResult（引数：1）

- 書式　`GetScriptResult(id)`

**引数**

1. `id`（real）結果を取得するスクリプトID

- 処理　管理中の結果を優先し、終了済みなら保存された結果を探す。
- 戻り値　任意 保存された値
- 注意　対象も保存結果もなければ値なし。
- 使用例　`GetScriptResult(id)`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-GetScriptResult)

---

<a id="eventFunction-GetTarget"></a>

## GetTarget（引数：0）

- 書式　`GetTarget()`

**引数：** なし


- 処理　イベントスクリプトの対象を調べる。
- 戻り値　real 対象ID
- 注意　イベントスクリプト用。
- 使用例　`GetTarget()`
- 対応元　[eventFunction](../eventFunction.md#eventFunction-GetTarget)

---

<a id="commonFunction-IsCloseScript"></a>

## IsCloseScript（引数：1）

- 書式　`IsCloseScript(id)`

**引数**

1. `id`（real）確認するスクリプトID

- 処理　管理対象の有無と終了フラグを調べる。
- 戻り値　boolean 不在または終了済みならtrue
- 注意　未登録のIDでもtrueになる。
- 使用例　`IsCloseScript(id)`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-IsCloseScript)

---

<a id="eventFunction-IsSkip"></a>

## IsSkip（引数：0）

- 書式　`IsSkip()`

**引数：** なし


- 処理　イベントのスキップ入力と次送り入力を調べる。
- 戻り値　boolean いずれかが有効ならtrue
- 注意　次送りでもtrueになる。
- 使用例　`IsSkip()`
- 対応元　[eventFunction](../eventFunction.md#eventFunction-IsSkip)

---

<a id="commonFunction-LoadScript"></a>

## LoadScript（引数：1）

- 書式　`LoadScript(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　呼び出し元と同種の子スクリプトを作り同期的に読み込む。
- 戻り値　real 子スクリプトID
- 注意　未対応の種別や管理機能の欠落はエラー。開始には StartScript を使う。
- 使用例　`LoadScript("child.txt")`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-LoadScript)

---

<a id="commonFunction-LoadScriptInThread"></a>

## LoadScriptInThread（引数：1）

- 書式　`LoadScriptInThread(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　呼び出し元と同種の子スクリプトを作り別スレッドで読み込む。
- 戻り値　real 子スクリプトID
- 注意　未対応の種別や管理機能の欠落はエラー。返却時の読込完了は保証しない。
- 使用例　`LoadScriptInThread("child.txt")`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-LoadScriptInThread)

---

<a id="commonFunction-NotifyEvent"></a>

## NotifyEvent（引数：3）

- 書式　`NotifyEvent(id, type, item)`

**引数**

1. `id`（real）宛先スクリプトID
2. `type`（real）イベント番号（符号付き32ビット範囲）
3. `item`（任意）イベント引数

- 処理　メインスレッドから対象に引数1件のイベントを要求する。
- 戻り値　任意 イベント処理結果
- 注意　対象不在や番号変換失敗は値なし。
- 使用例　`NotifyEvent(id, 1, 42)`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-NotifyEvent)

---

<a id="commonFunction-NotifyEventAll"></a>

## NotifyEventAll（引数：2）

- 書式　`NotifyEventAll(type, item)`

**引数**

1. `type`（real）イベント番号（符号付き32ビット範囲）
2. `item`（任意）イベント引数

- 処理　メインスレッドから管理側に引数1件の一括通知を要求する。
- 戻り値　返却なし
- 注意　番号変換失敗なら通知しない。
- 使用例　`NotifyEventAll(1, 42)`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-NotifyEventAll)

---

<a id="commonFunction-SetAutoDeleteObject"></a>

## SetAutoDeleteObject（引数：1）

- 書式　`SetAutoDeleteObject(enabled)`

**引数**

1. `enabled`（boolean）自動削除を有効にするか

- 処理　自スクリプトのオブジェクト自動削除設定を変更する。
- 戻り値　返却なし
- 注意　即時削除の命令ではない。
- 使用例　`SetAutoDeleteObject(true)`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-SetAutoDeleteObject)

---

<a id="eventFunction-SetEventValue"></a>

## SetEventValue（引数：2）

- 書式　`SetEventValue(name, item)`

**引数**

1. `name`（string）既存の変数名
2. `item`（real・boolean・string）設定する値

- 処理　値の型に応じてイベント変数を更新する。
- 戻り値　返却なし
- 注意　変数がなければエラー。対応外の型では更新しない。
- 使用例　`SetEventValue("score", 1)`
- 対応元　[eventFunction](../eventFunction.md#eventFunction-SetEventValue)

---

<a id="commonFunction-SetScriptArgument"></a>

## SetScriptArgument（引数：3）

- 書式　`SetScriptArgument(id, index, item)`

**引数**

1. `id`（real）対象スクリプトID
2. `index`（real）0始まりの添字
3. `item`（任意）渡す値

- 処理　対象の引数リストを必要に応じ拡張し、指定位置に代入する。
- 戻り値　返却なし
- 注意　非負の添字は小数部を切り捨てる。0～65535以外や対象不在は無視する。
- 使用例　`SetScriptArgument(id, 0, 42)`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-SetScriptArgument)

---

<a id="commonFunction-SetScriptResult"></a>

## SetScriptResult（引数：1）

- 書式　`SetScriptResult(result)`

**引数**

1. `result`（任意）結果にする値

- 処理　現在のスクリプトの結果を上書きする。
- 戻り値　返却なし
- 注意　呼び出し側で GetScriptResult を使って取得する。
- 使用例　`SetScriptResult(1)`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-SetScriptResult)

---

<a id="commonFunction-StartScript"></a>

## StartScript（引数：1）

- 書式　`StartScript(id)`

**引数**

1. `id`（real）読み込んだスクリプトID

- 処理　管理側に開始を要求する。
- 戻り値　返却なし
- 注意　読込管理表に存在しないIDは無視する。
- 使用例　`StartScript(id)`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-StartScript)

---

