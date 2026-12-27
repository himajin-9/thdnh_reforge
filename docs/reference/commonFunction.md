# 共通機能（61 件）

Reforge 1.0.1 · 配布用ソース `66d4b383903ef7f3587757765e9a820696f4aad7` · 静的調査（実機未検証）

[関数索引に戻る](functions.md)

<a id="commonFunction-ClearAreaCommonData"></a>

## ClearAreaCommonData

- 書式　`ClearAreaCommonData(area)`
- 引数
  - `area`（string） 領域名
- 処理　指定領域ですべての値を消去する。
- 戻り値　返却なし
- 使用例　`ClearAreaCommonData("run")`
- 注意　領域を自動作成しない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L121) / [実装 `ScriptClientBase::Func_ClearAreaCommonData`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1215)

<a id="commonFunction-ClearCommonData"></a>

## ClearCommonData

- 書式　`ClearCommonData()`
- 引数なし
- 処理　既定領域ですべての値を消去する。
- 戻り値　返却なし
- 使用例　`ClearCommonData()`
- 注意　領域を自動作成しない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L117) / [実装 `ScriptClientBase::Func_ClearCommonData`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1166)

<a id="commonFunction-CloseScript"></a>

## CloseScript

- 書式　`CloseScript(id)`
- 引数
  - `id`（real） 実行中のスクリプトID
- 処理　実行一覧で該当するスクリプトを終了処理に渡す。
- 戻り値　返却なし
- 使用例　`CloseScript(id)`
- 注意　該当しなければ何もしない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L315) / [実装 `ManagedScript::Func_CloseScript`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L422)

<a id="commonFunction-CopyCommonDataArea"></a>

## CopyCommonDataArea

- 書式　`CopyCommonDataArea(dest, src)`
- 引数
  - `dest`（string） コピー先の領域名
  - `src`（string） コピー元の領域名
- 処理　元の内容を新しい領域に複製し、コピー先を置き換える。
- 戻り値　返却なし
- 使用例　`CopyCommonDataArea("backup", "run")`
- 注意　コピー先が第1引数。元がなければ何もしない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L124) / [実装 `ScriptClientBase::Func_CopyCommonDataArea`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1248)

<a id="commonFunction-CreateCommonDataArea"></a>

## CreateCommonDataArea

- 書式　`CreateCommonDataArea(area)`
- 引数
  - `area`（string） 領域名
- 処理　新しい共通データ領域を作る。
- 戻り値　返却なし
- 使用例　`CreateCommonDataArea("run")`
- 注意　同名の領域があれば内容を保持する。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L123) / [実装 `ScriptClientBase::Func_CreateCommonDataArea`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1238)

<a id="commonFunction-DeleteAreaCommonData"></a>

## DeleteAreaCommonData

- 書式　`DeleteAreaCommonData(area, key)`
- 引数
  - `area`（string） 領域名
  - `key`（string） キー
- 処理　指定領域で指定キーの値を削除する。
- 戻り値　返却なし
- 使用例　`DeleteAreaCommonData("run", "score")`
- 注意　領域を自動作成しない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L122) / [実装 `ScriptClientBase::Func_DeleteAreaCommonData`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1226)

<a id="commonFunction-DeleteCommonData"></a>

## DeleteCommonData

- 書式　`DeleteCommonData(key)`
- 引数
  - `key`（string） キー
- 処理　既定領域で指定キーの値を削除する。
- 戻り値　返却なし
- 使用例　`DeleteCommonData("score")`
- 注意　領域を自動作成しない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L118) / [実装 `ScriptClientBase::Func_DeleteCommonData`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1177)

<a id="commonFunction-GetAreaCommonData"></a>

## GetAreaCommonData

- 書式　`GetAreaCommonData(area, key, fallback)`
- 引数
  - `area`（string） 領域名
  - `key`（string） キー
  - `fallback`（任意） 既定値
- 処理　指定領域でキーを検索する。
- 戻り値　任意 保存値。領域またはキーがないときは既定値
- 使用例　`GetAreaCommonData("run", "score", 0)`
- 注意　領域を自動作成しない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L120) / [実装 `ScriptClientBase::Func_GetAreaCommonData`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1204)

<a id="commonFunction-GetCommonData"></a>

## GetCommonData

- 書式　`GetCommonData(key, fallback)`
- 引数
  - `key`（string） キー
  - `fallback`（任意） 既定値
- 処理　既定領域でキーを検索する。
- 戻り値　任意 保存値。領域またはキーがないときは既定値
- 使用例　`GetCommonData("score", 0)`
- 注意　領域を自動作成しない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L116) / [実装 `ScriptClientBase::Func_GetCommonData`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1155)

<a id="commonFunction-GetCommonDataAreaKeyList"></a>

## GetCommonDataAreaKeyList

- 書式　`GetCommonDataAreaKeyList()`
- 引数なし
- 処理　管理中の共通データ領域を列挙する。
- 戻り値　string配列 領域名一覧
- 使用例　`GetCommonDataAreaKeyList()`
- 注意　個々のデータキーは GetCommonDataValueKeyList で取得する。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L126) / [実装 `ScriptClientBase::Func_GetCommonDataAreaKeyList`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1269)

<a id="commonFunction-GetCommonDataValueKeyList"></a>

## GetCommonDataValueKeyList

- 書式　`GetCommonDataValueKeyList(area)`
- 引数
  - `area`（string） 領域名
- 処理　指定した領域にあるデータのキーを列挙する。
- 戻り値　string配列 キーの一覧
- 使用例　`GetCommonDataValueKeyList("run")`
- 注意　領域がない場合、列挙されるキーはない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L127) / [実装 `ScriptClientBase::Func_GetCommonDataValueKeyList`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1278)

<a id="commonFunction-GetCurrentDateTimeS"></a>

## GetCurrentDateTimeS

- 書式　`GetCurrentDateTimeS()`
- 引数なし
- 処理　実行環境のローカル日時を秒単位で読み取る。
- 戻り値　string 年月日時分秒の14桁
- 使用例　`GetCurrentDateTimeS()`
- 注意　時差情報やミリ秒は含まない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L107) / [実装 `ScriptClientBase::Func_GetCurrentDateTimeS`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1101)

<a id="commonFunction-GetCurrentScriptDirectory"></a>

## GetCurrentScriptDirectory

- 書式　`GetCurrentScriptDirectory()`
- 引数なし
- 処理　実行中の行に対応する元ファイルのパスを調べる。
- 戻り値　string 現在のスクリプトのディレクトリ
- 使用例　`GetCurrentScriptDirectory()`
- 注意　インクルード元と異なり得る。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L101) / [実装 `ScriptClientBase::Func_GetCurrentScriptDirectory`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1064)

<a id="commonFunction-GetDirectoryList"></a>

## GetDirectoryList

- 書式　`GetDirectoryList(path)`
- 引数
  - `path`（string） 検索先を含むパス
- 処理　ディレクトリ部分を抽出して下位ディレクトリを列挙する。
- 戻り値　string配列 ディレクトリパスの一覧
- 使用例　`GetDirectoryList(GetCurrentScriptDirectory())`
- 注意　検索には GetFileDirectory の結果を使う。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L104) / [実装 `ScriptClientBase::Func_GetDirectoryList`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1090)

<a id="commonFunction-GetEventArgument"></a>

## GetEventArgument

- 書式　`GetEventArgument(index)`
- 引数
  - `index`（real） 0始まりの添字
- 処理　処理中のイベント引数を優先し、なければ保存されたイベント引数を読む。
- 戻り値　任意 指定した引数
- 使用例　`GetEventArgument(0)`
- 注意　非負の整数範囲内で小数部を切り捨てる。範囲外はエラー。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L319) / [実装 `ManagedScript::Func_GetEventArgument`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L454)

<a id="commonFunction-GetEventType"></a>

## GetEventType

- 書式　`GetEventType()`
- 引数なし
- 処理　現在のイベント種別を読み取る。
- 戻り値　real イベント種別番号
- 使用例　`GetEventType()`
- 注意　イベント処理中に参照する。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L318) / [実装 `ManagedScript::Func_GetEventType`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L448)

<a id="commonFunction-GetFileDirectory"></a>

## GetFileDirectory

- 書式　`GetFileDirectory(path)`
- 引数
  - `path`（string） ファイルパス
- 処理　パスからディレクトリ部分を抽出する。
- 戻り値　string ディレクトリ部分
- 使用例　`GetFileDirectory("a/b.txt")`
- 注意　ファイルの読み込みは行わない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L102) / [実装 `ScriptClientBase::Func_GetFileDirectory`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1072)

<a id="commonFunction-GetFilePathList"></a>

## GetFilePathList

- 書式　`GetFilePathList(path)`
- 引数
  - `path`（string） 検索先を含むパス
- 処理　ディレクトリ部分を抽出してファイルを列挙する。
- 戻り値　string配列 ファイルパスの一覧
- 使用例　`GetFilePathList(GetCurrentScriptDirectory())`
- 注意　検索には GetFileDirectory の結果を使う。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L103) / [実装 `ScriptClientBase::Func_GetFilePathList`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1081)

<a id="commonFunction-GetMainScriptDirectory"></a>

## GetMainScriptDirectory

- 書式　`GetMainScriptDirectory()`
- 引数なし
- 処理　スクリプトエンジンが保持するパスからディレクトリを取り出す。
- 戻り値　string メインスクリプトのディレクトリ
- 使用例　`GetMainScriptDirectory()`
- 注意　読み込み先の行位置には依存しない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L100) / [実装 `ScriptClientBase::Func_GetMainScriptDirectory`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1057)

<a id="commonFunction-GetModuleDirectory"></a>

## GetModuleDirectory

- 書式　`GetModuleDirectory()`
- 引数なし
- 処理　実行モジュールの配置場所を調べる。
- 戻り値　string モジュールのディレクトリ
- 使用例　`GetModuleDirectory()`
- 注意　スクリプトの配置場所とは異なり得る。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L99) / [実装 `ScriptClientBase::Func_GetModuleDirectory`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1052)

<a id="commonFunction-GetOwnScriptID"></a>

## GetOwnScriptID

- 書式　`GetOwnScriptID()`
- 引数なし
- 処理　現在実行中のスクリプトを識別する。
- 戻り値　real 自分のスクリプトID
- 使用例　`GetOwnScriptID()`
- 注意　オブジェクトIDとは別に扱う。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L317) / [実装 `ManagedScript::Func_GetOwnScriptID`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L442)

<a id="commonFunction-GetScriptArgument"></a>

## GetScriptArgument

- 書式　`GetScriptArgument(index)`
- 引数
  - `index`（real） 0始まりの添字
- 処理　現在のスクリプトの引数を参照する。
- 戻り値　任意 指定位置に格納された値
- 使用例　`GetScriptArgument(0)`
- 注意　0～2147483647 の範囲で小数部を切り捨てる。不正な添字や範囲外はエラー。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L68) / [実装 `ScriptClientBase::Func_GetScriptArgument`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L820)

<a id="commonFunction-GetScriptArgumentCount"></a>

## GetScriptArgumentCount

- 書式　`GetScriptArgumentCount()`
- 引数なし
- 処理　現在のスクリプトの引数リストを数える。
- 戻り値　real 引数の個数
- 使用例　`GetScriptArgumentCount()`
- 注意　添字の上限は個数より1小さい。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L69) / [実装 `ScriptClientBase::Func_GetScriptArgumentCount`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L826)

<a id="commonFunction-GetScriptResult"></a>

## GetScriptResult

- 書式　`GetScriptResult(id)`
- 引数
  - `id`（real） 結果を取得するスクリプトID
- 処理　管理中の結果を優先し、終了済みなら保存された結果を探す。
- 戻り値　任意 保存された値
- 使用例　`GetScriptResult(id)`
- 注意　対象も保存結果もなければ値なし。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L321) / [実装 `ManagedScript::Func_GetScriptResult`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L474)

<a id="commonFunction-IntToString"></a>

## IntToString

- 書式　`IntToString(x)`
- 引数
  - `x`（real） 符号付き64ビット整数に変換できる数
- 処理　小数部をゼロ方向に切り捨てて十進表記にする。
- 戻り値　string 整数文字列
- 使用例　`IntToString(-2.8) → "-2"`
- 注意　変換不可なら "error format"。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L88) / [実装 `ScriptClientBase::Func_IntToString`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L914)

<a id="commonFunction-IsCloseScript"></a>

## IsCloseScript

- 書式　`IsCloseScript(id)`
- 引数
  - `id`（real） 確認するスクリプトID
- 処理　管理対象の有無と終了フラグを調べる。
- 戻り値　boolean 不在または終了済みならtrue
- 使用例　`IsCloseScript(id)`
- 注意　未登録のIDでもtrueになる。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L316) / [実装 `ManagedScript::Func_IsCloseScript`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L431)

<a id="commonFunction-IsCommonDataAreaExists"></a>

## IsCommonDataAreaExists

- 書式　`IsCommonDataAreaExists(area)`
- 引数
  - `area`（string） 領域名
- 処理　指定した領域があるか調べる。
- 戻り値　boolean 存在すればtrue
- 使用例　`IsCommonDataAreaExists("run")`
- 注意　領域内のキーの有無は判定しない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L125) / [実装 `ScriptClientBase::Func_IsCommonDataAreaExists`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1260)

<a id="commonFunction-LoadScript"></a>

## LoadScript

- 書式　`LoadScript(path)`
- 引数
  - `path`（string） 読み込むファイルのパス
- 処理　呼び出し元と同種の子スクリプトを作り同期的に読み込む。
- 戻り値　real 子スクリプトID
- 使用例　`LoadScript("child.txt")`
- 注意　未対応の種別や管理機能の欠落はエラー。開始には StartScript を使う。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L312) / [実装 `ManagedScript::Func_LoadScript`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L400)

<a id="commonFunction-LoadScriptInThread"></a>

## LoadScriptInThread

- 書式　`LoadScriptInThread(path)`
- 引数
  - `path`（string） 読み込むファイルのパス
- 処理　呼び出し元と同種の子スクリプトを作り別スレッドで読み込む。
- 戻り値　real 子スクリプトID
- 使用例　`LoadScriptInThread("child.txt")`
- 注意　未対応の種別や管理機能の欠落はエラー。返却時の読込完了は保証しない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L313) / [実装 `ManagedScript::Func_LoadScriptInThread`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L404)

<a id="commonFunction-NotifyEvent"></a>

## NotifyEvent

- 書式　`NotifyEvent(id, type, item)`
- 引数
  - `id`（real） 宛先スクリプトID
  - `type`（real） イベント番号（符号付き32ビット範囲）
  - `item`（任意） イベント引数
- 処理　メインスレッドから対象に引数1件のイベントを要求する。
- 戻り値　任意 イベント処理結果
- 使用例　`NotifyEvent(id, 1, 42)`
- 注意　対象不在や番号変換失敗は値なし。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L323) / [実装 `ManagedScript::Func_NotifyEvent`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L491)

<a id="commonFunction-NotifyEventAll"></a>

## NotifyEventAll

- 書式　`NotifyEventAll(type, item)`
- 引数
  - `type`（real） イベント番号（符号付き32ビット範囲）
  - `item`（任意） イベント引数
- 処理　メインスレッドから管理側に引数1件の一括通知を要求する。
- 戻り値　返却なし
- 使用例　`NotifyEventAll(1, 42)`
- 注意　番号変換失敗なら通知しない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L324) / [実装 `ManagedScript::Func_NotifyEventAll`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L510)

<a id="commonFunction-RaiseError"></a>

## RaiseError

- 書式　`RaiseError(message)`
- 引数
  - `message`（string） エラー本文
- 処理　実行中のスクリプトにエラーを通知する。
- 戻り値　返却なし
- 使用例　`RaiseError("入力が不正です")`
- 注意　通常のログ出力には WriteLog を使う。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L111) / [実装 `ScriptClientBase::Func_RaiseError`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1122)

<a id="commonFunction-SetAreaCommonData"></a>

## SetAreaCommonData

- 書式　`SetAreaCommonData(area, key, item)`
- 引数
  - `area`（string） 領域名
  - `key`（string） キー
  - `item`（任意） 保存値
- 処理　指定領域でキーに値を保存する。
- 戻り値　返却なし
- 使用例　`SetAreaCommonData("run", "score", 1)`
- 注意　領域を自動作成しない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L119) / [実装 `ScriptClientBase::Func_SetAreaCommonData`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1189)

<a id="commonFunction-SetAutoDeleteObject"></a>

## SetAutoDeleteObject

- 書式　`SetAutoDeleteObject(enabled)`
- 引数
  - `enabled`（boolean） 自動削除を有効にするか
- 処理　自スクリプトのオブジェクト自動削除設定を変更する。
- 戻り値　返却なし
- 使用例　`SetAutoDeleteObject(true)`
- 注意　即時削除の命令ではない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L322) / [実装 `ManagedScript::Func_SetAutoDeleteObject`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L483)

<a id="commonFunction-SetCommonData"></a>

## SetCommonData

- 書式　`SetCommonData(key, item)`
- 引数
  - `key`（string） キー
  - `item`（任意） 保存値
- 処理　既定領域でキーに値を保存する。
- 戻り値　返却なし
- 使用例　`SetCommonData("score", 1)`
- 注意　領域を自動作成しない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L115) / [実装 `ScriptClientBase::Func_SetCommonData`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1142)

<a id="commonFunction-SetDefaultCommonDataArea"></a>

## SetDefaultCommonDataArea

- 書式　`SetDefaultCommonDataArea(area)`
- 引数
  - `area`（string） 領域名
- 処理　共通データの既定領域名を変更する。
- 戻り値　返却なし
- 使用例　`SetDefaultCommonDataArea("run")`
- 注意　領域の作成には CreateCommonDataArea を使う。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L114) / [実装 `ScriptClientBase::Func_SetDefaultCommonDataArea`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1132)

<a id="commonFunction-SetScriptArgument"></a>

## SetScriptArgument

- 書式　`SetScriptArgument(id, index, item)`
- 引数
  - `id`（real） 対象スクリプトID
  - `index`（real） 0始まりの添字
  - `item`（任意） 渡す値
- 処理　対象の引数リストを必要に応じ拡張し、指定位置に代入する。
- 戻り値　返却なし
- 使用例　`SetScriptArgument(id, 0, 42)`
- 注意　非負の添字は小数部を切り捨てる。0～65535以外や対象不在は無視する。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L320) / [実装 `ManagedScript::Func_SetScriptArgument`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L460)

<a id="commonFunction-SetScriptResult"></a>

## SetScriptResult

- 書式　`SetScriptResult(result)`
- 引数
  - `result`（任意） 結果にする値
- 処理　現在のスクリプトの結果を上書きする。
- 戻り値　返却なし
- 使用例　`SetScriptResult(1)`
- 注意　呼び出し側で GetScriptResult を使って取得する。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L70) / [実装 `ScriptClientBase::Func_SetScriptResult`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L832)

<a id="commonFunction-SplitString"></a>

## SplitString

- 書式　`SplitString(text, delimiters)`
- 引数
  - `text`（string） 分割元
  - `delimiters`（string） 区切り文字の集合
- 処理　第2引数の各文字を区切りにして分割する。
- 戻り値　string配列 空でない各部分
- 使用例　`SplitString("a,,b", ",") → ["a", "b"]`
- 注意　連続区切りと先頭・末尾の空要素は省く。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L96) / [実装 `ScriptClientBase::Func_SplitString`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1040)

<a id="commonFunction-StartScript"></a>

## StartScript

- 書式　`StartScript(id)`
- 引数
  - `id`（real） 読み込んだスクリプトID
- 処理　管理側に開始を要求する。
- 戻り値　返却なし
- 使用例　`StartScript(id)`
- 注意　読込管理表に存在しないIDは無視する。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L314) / [実装 `ManagedScript::Func_StartScript`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/directx/ScriptManager.cpp#L413)

<a id="commonFunction-ToString"></a>

## ToString

- 書式　`ToString(x)`
- 引数
  - `x`（任意） 文字列に変換する値
- 処理　スクリプトの文字列変換を適用する。
- 戻り値　string 変換結果
- 使用例　`ToString("abc") → "abc"`
- 注意　整数表記に限定するには IntToString を使う。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L87) / [実装 `ScriptClientBase::Func_ToString`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L902)

<a id="commonFunction-TrimString"></a>

## TrimString

- 書式　`TrimString(text)`
- 引数
  - `text`（string） 整形する文字列
- 処理　左端の半角空白とタブ、右端の半角空白・タブ・改行・復帰・NULを除く。
- 戻り値　string 整形結果
- 使用例　`TrimString("  a ") → "a"`
- 注意　除去後に文字が残らない場合は元の文字列を返す。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L95) / [実装 `ScriptClientBase::Func_TrimString`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1034)

<a id="commonFunction-WriteLog"></a>

## WriteLog

- 書式　`WriteLog(message)`
- 引数
  - `message`（string） ログ本文
- 処理　ログに書き込み、連携実行中は実行ログにも送る。
- 戻り値　返却なし
- 使用例　`WriteLog("開始")`
- 注意　ログ表示状態と書き込みは別。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L110) / [実装 `ScriptClientBase::Func_WriteLog`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1115)

<a id="commonFunction-acos"></a>

## acos

- 書式　`acos(x)`
- 引数
  - `x`（real） 余弦値（−1～1）
- 処理　逆余弦を度に変換する。
- 戻り値　real 0～180度
- 使用例　`acos(0) → 約90`
- 注意　範囲外の値を補正しない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L80) / [実装 `ScriptClientBase::Func_Acos`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L874)

<a id="commonFunction-asin"></a>

## asin

- 書式　`asin(x)`
- 引数
  - `x`（real） 正弦値（−1～1）
- 処理　逆正弦を度に変換する。
- 戻り値　real −90～90度
- 使用例　`asin(1) → 約90`
- 注意　範囲外の値を補正しない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L81) / [実装 `ScriptClientBase::Func_Asin`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L878)

<a id="commonFunction-atan"></a>

## atan

- 書式　`atan(x)`
- 引数
  - `x`（real） 傾き
- 処理　逆正接を度に変換する。
- 戻り値　real 有限の入力で−90度より大きく90度未満
- 使用例　`atan(1) → 約45`
- 注意　象限も必要なら atan2 を使う。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L82) / [実装 `ScriptClientBase::Func_Atan`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L882)

<a id="commonFunction-atan2"></a>

## atan2

- 書式　`atan2(y, x)`
- 引数
  - `y`（real） 縦成分
  - `x`（real） 横成分
- 処理　両成分の符号から象限を決めて偏角を求める。
- 戻り値　real −180～180度
- 使用例　`atan2(1, 0) → 約90`
- 注意　縦成分が先。原点の方向は定まらない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L83) / [実装 `ScriptClientBase::Func_Atan2`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L886)

<a id="commonFunction-atoi"></a>

## atoi

- 書式　`atoi(text)`
- 引数
  - `text`（string） 十進整数の文字列
- 処理　先頭から符号付き64ビット整数として読み取る。
- 戻り値　real 読み取った整数
- 使用例　`atoi("42px") → 42`
- 注意　変換できないと0。数値の後ろの文字を無視する。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L93) / [実装 `ScriptClientBase::Func_AtoI`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1022)

<a id="commonFunction-ator"></a>

## ator

- 書式　`ator(text)`
- 引数
  - `text`（string） 数値の文字列
- 処理　先頭から倍精度の数として読み取る。
- 戻り値　real 読み取った値
- 使用例　`ator("1.5x") → 1.5`
- 注意　変換できないと0。末尾の非数値部分を無視する。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L94) / [実装 `ScriptClientBase::Func_AtoR`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L1028)

<a id="commonFunction-cos"></a>

## cos

- 書式　`cos(angle)`
- 引数
  - `angle`（real） 角度（度）
- 処理　ラジアンに変換して余弦を求める。
- 戻り値　real −1～1
- 使用例　`cos(180) → 約−1`
- 注意　浮動小数点の誤差を含む。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L77) / [実装 `ScriptClientBase::Func_Cos`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L862)

<a id="commonFunction-itoa"></a>

## itoa

- 書式　`itoa(x)`
- 引数
  - `x`（real） 符号付き64ビット整数に変換できる数
- 処理　IntToString に委譲する。
- 戻り値　string 整数文字列
- 使用例　`itoa(12) → "12"`
- 注意　変換不可なら "error format"。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L89) / [実装 `ScriptClientBase::Func_ItoA`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L920)

<a id="commonFunction-log"></a>

## log

- 書式　`log(x)`
- 引数
  - `x`（real） 正の数
- 処理　自然対数を求める。
- 戻り値　real 底が e の対数
- 使用例　`log(1) → 0`
- 注意　0以下を補正しない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L75) / [実装 `ScriptClientBase::Func_Log`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L854)

<a id="commonFunction-log10"></a>

## log10

- 書式　`log10(x)`
- 引数
  - `x`（real） 正の数
- 処理　常用対数を求める。
- 戻り値　real 底が10の対数
- 使用例　`log10(100) → 約2`
- 注意　0以下を補正しない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L76) / [実装 `ScriptClientBase::Func_Log10`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L858)

<a id="commonFunction-max"></a>

## max

- 書式　`max(a, b)`
- 引数
  - `a`（real） 比較する値
  - `b`（real） 比較する値
- 処理　a が b 以上なら a を、それ以外では b を選ぶ。
- 戻り値　real 大きい方の値
- 使用例　`max(3, 2) → 3`
- 注意　同値なら第1引数。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L74) / [実装 `ScriptClientBase::Func_Max`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L847)

<a id="commonFunction-min"></a>

## min

- 書式　`min(a, b)`
- 引数
  - `a`（real） 比較する値
  - `b`（real） 比較する値
- 処理　a が b 以下なら a を、それ以外では b を選ぶ。
- 戻り値　real 小さい方の値
- 使用例　`min(3, 2) → 2`
- 注意　同値なら第1引数。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L73) / [実装 `ScriptClientBase::Func_Min`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L840)

<a id="commonFunction-rand"></a>

## rand

- 書式　`rand(min, max)`
- 引数
  - `min`（real） 下限
  - `max`（real） 上限
- 処理　メインスレッドで乱数を生成し、指定区間に変換する。
- 戻り値　real 両端を含み得る乱数
- 使用例　`rand(5, 5) → 5`
- 注意　上下逆なら交換。同値なら乱数を消費せずその値を返す。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L84) / [実装 `ScriptClientBase::Func_Rand`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L890)

<a id="commonFunction-rtoa"></a>

## rtoa

- 書式　`rtoa(x)`
- 引数
  - `x`（real） 変換する数値
- 処理　倍精度に変換して標準の十進文字列にする。
- 戻り値　string 数値の表記
- 注意　小数桁数の指定はできない。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L90) / [実装 `ScriptClientBase::Func_RtoA`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L924)

<a id="commonFunction-rtos"></a>

## rtos

- 書式　`rtos(format, x)`
- 引数
  - `format`（string） 0・#・小数点で指定する書式
  - `x`（real） 対象値
- 処理　小数点前の0の個数をゼロ埋め最小幅に、ない場合は#の個数を空白埋め最小幅にする。小数点後の0の個数で精度を決める。
- 戻り値　string 固定小数点表記
- 使用例　`rtos("0.00", 1.5) → "1.50"`
- 注意　幅指定がなければ空文字列。小数点の重複やマルチバイトの先頭バイトで "error format"。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L91) / [実装 `ScriptClientBase::Func_RtoS`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L929)

<a id="commonFunction-sin"></a>

## sin

- 書式　`sin(angle)`
- 引数
  - `angle`（real） 角度（度）
- 処理　ラジアンに変換して正弦を求める。
- 戻り値　real −1～1
- 使用例　`sin(90) → 約1`
- 注意　浮動小数点の誤差を含む。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L78) / [実装 `ScriptClientBase::Func_Sin`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L866)

<a id="commonFunction-tan"></a>

## tan

- 書式　`tan(angle)`
- 引数
  - `angle`（real） 角度（度）
- 処理　ラジアンに変換して正接を求める。
- 戻り値　real 正接
- 使用例　`tan(45) → 約1`
- 注意　90度の奇数倍では数学的に未定義。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L79) / [実装 `ScriptClientBase::Func_Tan`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L870)

<a id="commonFunction-vtos"></a>

## vtos

- 書式　`vtos(format, item)`
- 引数
  - `format`（string） 任意の負号、必須の幅、任意の小数精度、末尾のd・f・s
  - `item`（realまたはstring） dは整数、fは実数、sは文字列
- 処理　書式の先頭に%を補い1個の値を整形する。
- 戻り値　string 整形結果
- 使用例　`vtos("03d", 7) → "007"`
- 注意　書式不正または符号付き64ビット整数への変換失敗は "error format"。
- 根拠　[登録 commonFunction](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L92) / [実装 `ScriptClientBase::Func_VtoS`](https://github.com/himajin-9/thdnh_reforge/blob/66d4b383903ef7f3587757765e9a820696f4aad7/source/GcLib/gstd/ScriptClient.cpp#L987)
