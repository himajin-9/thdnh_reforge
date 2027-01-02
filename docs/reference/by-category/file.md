# ファイルオブジェクト操作

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`ObjFileB_GetPointer`](#dxFunction-ObjFileB_GetPointer)
- [`ObjFileB_ReadBoolean`](#dxFunction-ObjFileB_ReadBoolean)
- [`ObjFileB_ReadByte`](#dxFunction-ObjFileB_ReadByte)
- [`ObjFileB_ReadDouble`](#dxFunction-ObjFileB_ReadDouble)
- [`ObjFileB_ReadFloat`](#dxFunction-ObjFileB_ReadFloat)
- [`ObjFileB_ReadInteger`](#dxFunction-ObjFileB_ReadInteger)
- [`ObjFileB_ReadLong`](#dxFunction-ObjFileB_ReadLong)
- [`ObjFileB_ReadShort`](#dxFunction-ObjFileB_ReadShort)
- [`ObjFileB_ReadString`](#dxFunction-ObjFileB_ReadString)
- [`ObjFileB_Seek`](#dxFunction-ObjFileB_Seek)
- [`ObjFileB_SetByteOrder`](#dxFunction-ObjFileB_SetByteOrder)
- [`ObjFileB_SetCharacterCode`](#dxFunction-ObjFileB_SetCharacterCode)
- [`ObjFileT_AddLine`](#dxFunction-ObjFileT_AddLine)
- [`ObjFileT_ClearLine`](#dxFunction-ObjFileT_ClearLine)
- [`ObjFileT_GetLineCount`](#dxFunction-ObjFileT_GetLineCount)
- [`ObjFileT_GetLineText`](#dxFunction-ObjFileT_GetLineText)
- [`ObjFileT_SplitLineText`](#dxFunction-ObjFileT_SplitLineText)
- [`ObjFile_Create`](#dxFunction-ObjFile_Create)
- [`ObjFile_GetSize`](#dxFunction-ObjFile_GetSize)
- [`ObjFile_Open`](#dxFunction-ObjFile_Open)
- [`ObjFile_OpenNW`](#dxFunction-ObjFile_OpenNW)
- [`ObjFile_Store`](#dxFunction-ObjFile_Store)

<a id="dxFunction-ObjFile_Create"></a>

## ObjFile_Create（引数：1）

- 書式　`ObjFile_Create(kind)`

**引数**

1. `kind`（real）OBJ_FILE_TEXT または OBJ_FILE_BINARY

- 処理　指定方式のファイル操作用オブジェクトを初期化して登録する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　未対応の種別なら−1。まだファイルは開いていない。
- 使用例　`ObjFile_Create(OBJ_FILE_TEXT)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFile_Create)

---

<a id="dxFunction-ObjFile_GetSize"></a>

## ObjFile_GetSize（引数：1）

- 書式　`ObjFile_GetSize(id)`

**引数**

1. `id`（real）ファイルオブジェクトID

- 処理　開いているファイルのサイズを調べる。
- 戻り値　real バイト数。無効または未オープンなら0。
- 注意　テキストの行数には ObjFileT_GetLineCount を使う。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFile_GetSize)

---

<a id="dxFunction-ObjFile_Open"></a>

## ObjFile_Open（引数：2）

- 書式　`ObjFile_Open(id, path)`

**引数**

1. `id`（real）ファイルオブジェクトID
2. `path`（string）読み込むファイルのパス

- 処理　パスを正規化し読み取り用に開く。テキストは行に分割し、バイナリはバッファに読み込む。
- 戻り値　boolean 成功ならtrue。対象無効や失敗ならfalse。
- 注意　読み込む形式は作成時の種別で決まる。
- 使用例　`ObjFile_Open(id, "data.txt")`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFile_Open)

---

<a id="dxFunction-ObjFile_OpenNW"></a>

## ObjFile_OpenNW（引数：2）

- 書式　`ObjFile_OpenNW(id, path)`

**引数**

1. `id`（real）ファイルオブジェクトID
2. `path`（string）新規書き込み先のパス

- 処理　テキスト書き込み用ファイルを作成し、必要なディレクトリも作る。
- 戻り値　boolean 成功ならtrue。対象無効、バイナリ、作成失敗ならfalse。
- 注意　同名の既存ファイルは開いた時点で内容が消える。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFile_OpenNW)

---

<a id="dxFunction-ObjFile_Store"></a>

## ObjFile_Store（引数：1）

- 書式　`ObjFile_Store(id)`

**引数**

1. `id`（real）ファイルオブジェクトID

- 処理　テキストの各行をCRLFでつないで現在の書き込み位置から出力する。
- 戻り値　real 成功なら1、失敗やバイナリなら0。無効な対象ではbooleanのfalse。
- 注意　末尾に改行は自動追加しない。再度呼んでも先頭に巻き戻さない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFile_Store)

---

<a id="dxFunction-ObjFileB_GetPointer"></a>

## ObjFileB_GetPointer（引数：1）

- 書式　`ObjFileB_GetPointer(id)`

**引数**

1. `id`（real）バイナリファイルID

- 処理　読み取り位置を取得する。
- 戻り値　real 先頭からのバイト数。対象無効なら−1。
- 注意　先頭は0。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFileB_GetPointer)

---

<a id="dxFunction-ObjFileB_ReadBoolean"></a>

## ObjFileB_ReadBoolean（引数：1）

- 書式　`ObjFileB_ReadBoolean(id)`

**引数**

1. `id`（real）バイナリファイルID

- 処理　現在位置から1バイトを読み、位置を1バイト進める。
- 戻り値　boolean 0はfalse、1はtrue。対象無効ならrealの−1。
- 注意　残量不足はエラー。0と1以外のバイトもエラー。
- 使用例　`ObjFileB_ReadBoolean(id)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFileB_ReadBoolean)

---

<a id="dxFunction-ObjFileB_ReadByte"></a>

## ObjFileB_ReadByte（引数：1）

- 書式　`ObjFileB_ReadByte(id)`

**引数**

1. `id`（real）バイナリファイルID

- 処理　現在位置から1バイトを読み、位置を1バイト進める。
- 戻り値　real 符号付き8ビット整数（標準のWindowsビルド）。対象無効ならrealの−1。
- 注意　残量不足はエラー。バイト順の影響は受けない。符号はコンパイラの char 設定に依存する。
- 使用例　`ObjFileB_ReadByte(id)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFileB_ReadByte)

---

<a id="dxFunction-ObjFileB_ReadDouble"></a>

## ObjFileB_ReadDouble（引数：1）

- 書式　`ObjFileB_ReadDouble(id)`

**引数**

1. `id`（real）バイナリファイルID

- 処理　現在位置から8バイトを読み、位置を8バイト進める。
- 戻り値　real 倍精度浮動小数点数。対象無効ならrealの−1。
- 注意　残量不足はエラー。設定したバイト順に従う。
- 使用例　`ObjFileB_ReadDouble(id)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFileB_ReadDouble)

---

<a id="dxFunction-ObjFileB_ReadFloat"></a>

## ObjFileB_ReadFloat（引数：1）

- 書式　`ObjFileB_ReadFloat(id)`

**引数**

1. `id`（real）バイナリファイルID

- 処理　現在位置から4バイトを読み、位置を4バイト進める。
- 戻り値　real 単精度浮動小数点数。対象無効ならrealの−1。
- 注意　残量不足はエラー。設定したバイト順に従う。
- 使用例　`ObjFileB_ReadFloat(id)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFileB_ReadFloat)

---

<a id="dxFunction-ObjFileB_ReadInteger"></a>

## ObjFileB_ReadInteger（引数：1）

- 書式　`ObjFileB_ReadInteger(id)`

**引数**

1. `id`（real）バイナリファイルID

- 処理　現在位置から4バイトを読み、位置を4バイト進める。
- 戻り値　real 符号付き32ビット整数。対象無効ならrealの−1。
- 注意　残量不足はエラー。設定したバイト順に従う。
- 使用例　`ObjFileB_ReadInteger(id)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFileB_ReadInteger)

---

<a id="dxFunction-ObjFileB_ReadLong"></a>

## ObjFileB_ReadLong（引数：1）

- 書式　`ObjFileB_ReadLong(id)`

**引数**

1. `id`（real）バイナリファイルID

- 処理　現在位置から8バイトを読み、位置を8バイト進める。
- 戻り値　real 符号付き64ビット整数。対象無効ならrealの−1。
- 注意　残量不足はエラー。設定したバイト順に従う。大きな値はrealへの変換で精度を失う場合がある。
- 使用例　`ObjFileB_ReadLong(id)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFileB_ReadLong)

---

<a id="dxFunction-ObjFileB_ReadShort"></a>

## ObjFileB_ReadShort（引数：1）

- 書式　`ObjFileB_ReadShort(id)`

**引数**

1. `id`（real）バイナリファイルID

- 処理　現在位置から2バイトを読み、位置を2バイト進める。
- 戻り値　real 符号付き16ビット整数。対象無効ならrealの0。
- 注意　残量不足はエラー。設定したバイト順に従う。
- 使用例　`ObjFileB_ReadShort(id)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFileB_ReadShort)

---

<a id="dxFunction-ObjFileB_ReadString"></a>

## ObjFileB_ReadString（引数：2）

- 書式　`ObjFileB_ReadString(id, size)`

**引数**

1. `id`（real）バイナリファイルID
2. `size`（real）読み取るバイト数（非負整数）

- 処理　指定バイト数だけ位置を進め、選択した文字コードで文字列を得る。
- 戻り値　string 復元結果。無効な対象、0バイト、未対応の文字コードなら空文字列。
- 注意　不正な長さや残量不足はエラー。UTF-16で奇数バイトなら最後の1バイトも消費するが文字にはしない。システムのコードページを経由するため変換で文字を失う場合がある。
- 使用例　`ObjFileB_ReadString(id, 16)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFileB_ReadString)

---

<a id="dxFunction-ObjFileB_Seek"></a>

## ObjFileB_Seek（引数：2）

- 書式　`ObjFileB_Seek(id, offset)`

**引数**

1. `id`（real）バイナリファイルID
2. `offset`（real）先頭からのバイト数（0～サイズ）

- 処理　バッファの読み取り位置を絶対位置で指定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。範囲外はエラー。末尾位置への移動は可能。
- 使用例　`ObjFileB_Seek(id, 0)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFileB_Seek)

---

<a id="dxFunction-ObjFileB_SetByteOrder"></a>

## ObjFileB_SetByteOrder（引数：2）

- 書式　`ObjFileB_SetByteOrder(id, order)`

**引数**

1. `id`（real）バイナリファイルID
2. `order`（real）ENDIAN_LITTLE または ENDIAN_BIG

- 処理　複数バイトの数値の読み取り順を設定する。
- 戻り値　返却なし
- 注意　対象が無効な場合や整数変換に失敗した場合は何もしない。初期値はリトルエンディアン。文字列には文字コード設定を使う。
- 使用例　`ObjFileB_SetByteOrder(id, ENDIAN_BIG)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFileB_SetByteOrder)

---

<a id="dxFunction-ObjFileB_SetCharacterCode"></a>

## ObjFileB_SetCharacterCode（引数：2）

- 書式　`ObjFileB_SetCharacterCode(id, code)`

**引数**

1. `id`（real）バイナリファイルID
2. `code`（real）CODE_ACP、CODE_UTF8、CODE_UTF16LE、CODE_UTF16BE

- 処理　バイナリから文字列を復元する文字コードを設定する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。初期値は CODE_ACP。負数は無視する。
- 使用例　`ObjFileB_SetCharacterCode(id, CODE_UTF8)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFileB_SetCharacterCode)

---

<a id="dxFunction-ObjFileT_AddLine"></a>

## ObjFileT_AddLine（引数：2）

- 書式　`ObjFileT_AddLine(id, text)`

**引数**

1. `id`（real）テキストファイルID
2. `text`（string）追加する行

- 処理　マルチバイト文字列に変換し行リストの末尾に追加する。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。ファイルへの反映には ObjFile_Store を使う。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFileT_AddLine)

---

<a id="dxFunction-ObjFileT_ClearLine"></a>

## ObjFileT_ClearLine（引数：1）

- 書式　`ObjFileT_ClearLine(id)`

**引数**

1. `id`（real）テキストファイルID

- 処理　メモリ上の行リストを空にする。
- 戻り値　返却なし
- 注意　対象が無効なら何もしない。ファイルの内容は直接変更しない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFileT_ClearLine)

---

<a id="dxFunction-ObjFileT_GetLineCount"></a>

## ObjFileT_GetLineCount（引数：1）

- 書式　`ObjFileT_GetLineCount(id)`

**引数**

1. `id`（real）テキストファイルID

- 処理　保持している行数を取得する。
- 戻り値　real 行数。
- 注意　対象無効なら0。0は正常値にもなり得る。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFileT_GetLineCount)

---

<a id="dxFunction-ObjFileT_GetLineText"></a>

## ObjFileT_GetLineText（引数：2）

- 書式　`ObjFileT_GetLineText(id, line)`

**引数**

1. `id`（real）テキストファイルID
2. `line`（real）1始まりの行番号

- 処理　指定した行を取得する。
- 戻り値　string 行の内容。無効な対象や範囲外は空文字列。
- 注意　先頭行は1。
- 使用例　`ObjFileT_GetLineText(id, 1)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFileT_GetLineText)

---

<a id="dxFunction-ObjFileT_SplitLineText"></a>

## ObjFileT_SplitLineText（引数：3）

- 書式　`ObjFileT_SplitLineText(id, line, delimiters)`

**引数**

1. `id`（real）テキストファイルID
2. `line`（real）1始まりの行番号
3. `delimiters`（string）区切り文字の集合

- 処理　指定行を区切り文字ごとに分割し、空の部分を除く。
- 戻り値　string配列 分割結果。範囲外の行は空配列。
- 注意　対象無効の場合は空文字列。
- 使用例　`ObjFileT_SplitLineText(id, 1, ",")`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjFileT_SplitLineText)

---

