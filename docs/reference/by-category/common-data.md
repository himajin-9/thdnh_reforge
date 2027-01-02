# 共通データ

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`ClearAreaCommonData`](#commonFunction-ClearAreaCommonData)
- [`ClearCommonData`](#commonFunction-ClearCommonData)
- [`CopyCommonDataArea`](#commonFunction-CopyCommonDataArea)
- [`CreateCommonDataArea`](#commonFunction-CreateCommonDataArea)
- [`DeleteAreaCommonData`](#commonFunction-DeleteAreaCommonData)
- [`DeleteCommonData`](#commonFunction-DeleteCommonData)
- [`GetAreaCommonData`](#commonFunction-GetAreaCommonData)
- [`GetCommonData`](#commonFunction-GetCommonData)
- [`GetCommonDataAreaKeyList`](#commonFunction-GetCommonDataAreaKeyList)
- [`GetCommonDataValueKeyList`](#commonFunction-GetCommonDataValueKeyList)
- [`IsCommonDataAreaExists`](#commonFunction-IsCommonDataAreaExists)
- [`SetAreaCommonData`](#commonFunction-SetAreaCommonData)
- [`SetCommonData`](#commonFunction-SetCommonData)
- [`SetDefaultCommonDataArea`](#commonFunction-SetDefaultCommonDataArea)
- [`LoadCommonDataAreaFromReplayFile`](#stgFunction-LoadCommonDataAreaFromReplayFile)
- [`SaveCommonDataAreaToReplayFile`](#stgFunction-SaveCommonDataAreaToReplayFile)
- [`LoadCommonDataAreaA1`](#stgControlFunction-LoadCommonDataAreaA1)
- [`LoadCommonDataAreaA2`](#stgControlFunction-LoadCommonDataAreaA2)
- [`SaveCommonDataAreaA1`](#stgControlFunction-SaveCommonDataAreaA1)
- [`SaveCommonDataAreaA2`](#stgControlFunction-SaveCommonDataAreaA2)

<a id="commonFunction-ClearAreaCommonData"></a>

## ClearAreaCommonData（引数：1）

- 書式　`ClearAreaCommonData(area)`

**引数**

1. `area`（string）領域名

- 処理　指定領域ですべての値を消去する。
- 戻り値　返却なし
- 注意　領域を自動作成しない。
- 使用例　`ClearAreaCommonData("run")`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-ClearAreaCommonData)

---

<a id="commonFunction-ClearCommonData"></a>

## ClearCommonData（引数：0）

- 書式　`ClearCommonData()`

**引数：** なし


- 処理　既定領域ですべての値を消去する。
- 戻り値　返却なし
- 注意　領域を自動作成しない。
- 使用例　`ClearCommonData()`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-ClearCommonData)

---

<a id="commonFunction-CopyCommonDataArea"></a>

## CopyCommonDataArea（引数：2）

- 書式　`CopyCommonDataArea(dest, src)`

**引数**

1. `dest`（string）コピー先の領域名
2. `src`（string）コピー元の領域名

- 処理　元の内容を新しい領域に複製し、コピー先を置き換える。
- 戻り値　返却なし
- 注意　コピー先が第1引数。元がなければ何もしない。
- 使用例　`CopyCommonDataArea("backup", "run")`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-CopyCommonDataArea)

---

<a id="commonFunction-CreateCommonDataArea"></a>

## CreateCommonDataArea（引数：1）

- 書式　`CreateCommonDataArea(area)`

**引数**

1. `area`（string）領域名

- 処理　新しい共通データ領域を作る。
- 戻り値　返却なし
- 注意　同名の領域があれば内容を保持する。
- 使用例　`CreateCommonDataArea("run")`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-CreateCommonDataArea)

---

<a id="commonFunction-DeleteAreaCommonData"></a>

## DeleteAreaCommonData（引数：2）

- 書式　`DeleteAreaCommonData(area, key)`

**引数**

1. `area`（string）領域名
2. `key`（string）キー

- 処理　指定領域で指定キーの値を削除する。
- 戻り値　返却なし
- 注意　領域を自動作成しない。
- 使用例　`DeleteAreaCommonData("run", "score")`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-DeleteAreaCommonData)

---

<a id="commonFunction-DeleteCommonData"></a>

## DeleteCommonData（引数：1）

- 書式　`DeleteCommonData(key)`

**引数**

1. `key`（string）キー

- 処理　既定領域で指定キーの値を削除する。
- 戻り値　返却なし
- 注意　領域を自動作成しない。
- 使用例　`DeleteCommonData("score")`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-DeleteCommonData)

---

<a id="commonFunction-GetAreaCommonData"></a>

## GetAreaCommonData（引数：3）

- 書式　`GetAreaCommonData(area, key, fallback)`

**引数**

1. `area`（string）領域名
2. `key`（string）キー
3. `fallback`（任意）既定値

- 処理　指定領域でキーを検索する。
- 戻り値　任意 保存値。領域またはキーがないときは既定値
- 注意　領域を自動作成しない。
- 使用例　`GetAreaCommonData("run", "score", 0)`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-GetAreaCommonData)

---

<a id="commonFunction-GetCommonData"></a>

## GetCommonData（引数：2）

- 書式　`GetCommonData(key, fallback)`

**引数**

1. `key`（string）キー
2. `fallback`（任意）既定値

- 処理　既定領域でキーを検索する。
- 戻り値　任意 保存値。領域またはキーがないときは既定値
- 注意　領域を自動作成しない。
- 使用例　`GetCommonData("score", 0)`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-GetCommonData)

---

<a id="commonFunction-GetCommonDataAreaKeyList"></a>

## GetCommonDataAreaKeyList（引数：0）

- 書式　`GetCommonDataAreaKeyList()`

**引数：** なし


- 処理　管理中の共通データ領域を列挙する。
- 戻り値　string配列 領域名一覧
- 注意　個々のデータキーは GetCommonDataValueKeyList で取得する。
- 使用例　`GetCommonDataAreaKeyList()`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-GetCommonDataAreaKeyList)

---

<a id="commonFunction-GetCommonDataValueKeyList"></a>

## GetCommonDataValueKeyList（引数：1）

- 書式　`GetCommonDataValueKeyList(area)`

**引数**

1. `area`（string）領域名

- 処理　指定した領域にあるデータのキーを列挙する。
- 戻り値　string配列 キーの一覧
- 注意　領域がない場合、列挙されるキーはない。
- 使用例　`GetCommonDataValueKeyList("run")`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-GetCommonDataValueKeyList)

---

<a id="commonFunction-IsCommonDataAreaExists"></a>

## IsCommonDataAreaExists（引数：1）

- 書式　`IsCommonDataAreaExists(area)`

**引数**

1. `area`（string）領域名

- 処理　指定した領域があるか調べる。
- 戻り値　boolean 存在すればtrue
- 注意　領域内のキーの有無は判定しない。
- 使用例　`IsCommonDataAreaExists("run")`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-IsCommonDataAreaExists)

---

<a id="stgControlFunction-LoadCommonDataAreaA1"></a>

## LoadCommonDataAreaA1（引数：1）

- 書式　`LoadCommonDataAreaA1(area)`

**引数**

1. `area`（string）共通データの領域名

- 処理　メインスクリプトと領域名に対応する標準パスから共通データを読み込んで指定領域を置き換える。
- 戻り値　boolean 読込成功ならtrue。読込や復元の失敗ならfalse。
- 注意　復元完了までは既存領域を置き換えない。
- 使用例　`LoadCommonDataAreaA1("settings")`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-LoadCommonDataAreaA1)

---

<a id="stgControlFunction-LoadCommonDataAreaA2"></a>

## LoadCommonDataAreaA2（引数：2）

- 書式　`LoadCommonDataAreaA2(area, path)`

**引数**

1. `area`（string）共通データの領域名
2. `path`（string）読み込むファイルのパス

- 処理　指定したファイルから共通データを読み込んで指定領域を置き換える。
- 戻り値　boolean 読込成功ならtrue。読込や復元の失敗ならfalse。
- 注意　復元完了までは既存領域を置き換えない。
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-LoadCommonDataAreaA2)

---

<a id="stgFunction-LoadCommonDataAreaFromReplayFile"></a>

## LoadCommonDataAreaFromReplayFile（引数：1）

- 書式　`LoadCommonDataAreaFromReplayFile(area)`

**引数**

1. `area`（string）共通データの領域名

- 処理　ステージのリプレイ情報から指定領域を読み、同名の共通データを置き換える。
- 戻り値　boolean 復元時true、記録がなければfalse。
- 注意　リプレイ再生時以外はエラー。
- 使用例　`LoadCommonDataAreaFromReplayFile("run")`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-LoadCommonDataAreaFromReplayFile)

---

<a id="stgControlFunction-SaveCommonDataAreaA1"></a>

## SaveCommonDataAreaA1（引数：1）

- 書式　`SaveCommonDataAreaA1(area)`

**引数**

1. `area`（string）共通データの領域名

- 処理　共通データの指定領域をメインスクリプトと領域名に対応する標準パスに保存する。
- 戻り値　boolean 保存に成功すればtrue。領域がないか保存失敗ならfalse。
- 注意　保存結果を確認してから処理を続ける。
- 使用例　`SaveCommonDataAreaA1("settings")`
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-SaveCommonDataAreaA1)

---

<a id="stgControlFunction-SaveCommonDataAreaA2"></a>

## SaveCommonDataAreaA2（引数：2）

- 書式　`SaveCommonDataAreaA2(area, path)`

**引数**

1. `area`（string）共通データの領域名
2. `path`（string）保存先ファイルのパス

- 処理　共通データの指定領域を指定したファイルに保存する。
- 戻り値　boolean 保存に成功すればtrue。領域がないか保存失敗ならfalse。
- 注意　保存結果を確認してから処理を続ける。
- 対応元　[stgControlFunction](../stgControlFunction.md#stgControlFunction-SaveCommonDataAreaA2)

---

<a id="stgFunction-SaveCommonDataAreaToReplayFile"></a>

## SaveCommonDataAreaToReplayFile（引数：1）

- 書式　`SaveCommonDataAreaToReplayFile(area)`

**引数**

1. `area`（string）共通データの領域名

- 処理　指定領域のデータをステージのリプレイ情報に登録する。
- 戻り値　boolean 登録時true、領域不在ならfalse。
- 注意　再生中はエラー。即時にディスクへ書き込む処理は行わない。
- 使用例　`SaveCommonDataAreaToReplayFile("run")`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-SaveCommonDataAreaToReplayFile)

---

<a id="commonFunction-SetAreaCommonData"></a>

## SetAreaCommonData（引数：3）

- 書式　`SetAreaCommonData(area, key, item)`

**引数**

1. `area`（string）領域名
2. `key`（string）キー
3. `item`（任意）保存値

- 処理　指定領域でキーに値を保存する。
- 戻り値　返却なし
- 注意　領域を自動作成しない。
- 使用例　`SetAreaCommonData("run", "score", 1)`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-SetAreaCommonData)

---

<a id="commonFunction-SetCommonData"></a>

## SetCommonData（引数：2）

- 書式　`SetCommonData(key, item)`

**引数**

1. `key`（string）キー
2. `item`（任意）保存値

- 処理　既定領域でキーに値を保存する。
- 戻り値　返却なし
- 注意　領域を自動作成しない。
- 使用例　`SetCommonData("score", 1)`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-SetCommonData)

---

<a id="commonFunction-SetDefaultCommonDataArea"></a>

## SetDefaultCommonDataArea（引数：1）

- 書式　`SetDefaultCommonDataArea(area)`

**引数**

1. `area`（string）領域名

- 処理　共通データの既定領域名を変更する。
- 戻り値　返却なし
- 注意　領域の作成には CreateCommonDataArea を使う。
- 使用例　`SetDefaultCommonDataArea("run")`
- 対応元　[commonFunction](../commonFunction.md#commonFunction-SetDefaultCommonDataArea)

---

