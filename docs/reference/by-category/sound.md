# 音声操作関数

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`LoadSound`](#dxFunction-LoadSound)
- [`ObjSound_Create`](#dxFunction-ObjSound_Create)
- [`ObjSound_GetVolumeRate`](#dxFunction-ObjSound_GetVolumeRate)
- [`ObjSound_IsPlaying`](#dxFunction-ObjSound_IsPlaying)
- [`ObjSound_Load`](#dxFunction-ObjSound_Load)
- [`ObjSound_Play`](#dxFunction-ObjSound_Play)
- [`ObjSound_SetFade`](#dxFunction-ObjSound_SetFade)
- [`ObjSound_SetLoopEnable`](#dxFunction-ObjSound_SetLoopEnable)
- [`ObjSound_SetLoopSampleCount`](#dxFunction-ObjSound_SetLoopSampleCount)
- [`ObjSound_SetLoopTime`](#dxFunction-ObjSound_SetLoopTime)
- [`ObjSound_SetPanRate`](#dxFunction-ObjSound_SetPanRate)
- [`ObjSound_SetRestartEnable`](#dxFunction-ObjSound_SetRestartEnable)
- [`ObjSound_SetSoundDivision`](#dxFunction-ObjSound_SetSoundDivision)
- [`ObjSound_SetVolumeRate`](#dxFunction-ObjSound_SetVolumeRate)
- [`ObjSound_Stop`](#dxFunction-ObjSound_Stop)
- [`PlayBGM`](#dxFunction-PlayBGM)
- [`PlaySE`](#dxFunction-PlaySE)
- [`RemoveSound`](#dxFunction-RemoveSound)
- [`StopSound`](#dxFunction-StopSound)

<a id="dxFunction-LoadSound"></a>

## LoadSound（引数：1）

- 書式　`LoadSound(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　音声のパスを正規化して再生用のデータを登録する。
- 戻り値　boolean 登録済みまたは読込成功ならtrue、取得失敗ならfalse。
- 注意　パスを指定する再生関数より先に呼ぶ。
- 使用例　`LoadSound("effect.wav")`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-LoadSound)

---

<a id="dxFunction-ObjSound_Create"></a>

## ObjSound_Create（引数：0）

- 書式　`ObjSound_Create()`

**引数：** なし


- 処理　サウンドオブジェクトを作成して管理側に登録する。
- 戻り値　real オブジェクトID。登録失敗時は−1。
- 注意　不要になったら Obj_Delete で削除する。
- 使用例　`ObjSound_Create()`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSound_Create)

---

<a id="dxFunction-ObjSound_GetVolumeRate"></a>

## ObjSound_GetVolumeRate（引数：1）

- 書式　`ObjSound_GetVolumeRate(id)`

**引数**

1. `id`（real）サウンドオブジェクトID

- 処理　音声プレイヤーの設定音量を取得する。
- 戻り値　real 音量（0～100）。未読込なら0。
- 注意　対象が無効なら値なし。音声区分の音量を掛ける前の値。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSound_GetVolumeRate)

---

<a id="dxFunction-ObjSound_IsPlaying"></a>

## ObjSound_IsPlaying（引数：1）

- 書式　`ObjSound_IsPlaying(id)`

**引数**

1. `id`（real）サウンドオブジェクトID

- 処理　音声プレイヤーの再生状態を確認する。
- 戻り値　boolean 再生中ならtrue、未読込ならfalse。
- 注意　対象が無効なら値なし。予約直後はまだ再生前の場合がある。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSound_IsPlaying)

---

<a id="dxFunction-ObjSound_Load"></a>

## ObjSound_Load（引数：2）

- 書式　`ObjSound_Load(id, path)`

**引数**

1. `id`（real）サウンドオブジェクトID
2. `path`（string）読み込むファイルのパス

- 処理　パスを正規化し音声をオブジェクトに読み込む。
- 戻り値　boolean 読込処理の成否。対象無効なら値なし。
- 注意　再生と再生条件の設定は読み込んだ後に行う。
- 使用例　`ObjSound_Load(id, "effect.wav")`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSound_Load)

---

<a id="dxFunction-ObjSound_Play"></a>

## ObjSound_Play（引数：1）

- 書式　`ObjSound_Play(id)`

**引数**

1. `id`（real）サウンドオブジェクトID

- 処理　現在の再生設定を使って音声の再生を予約する。
- 戻り値　返却なし
- 注意　対象が無効または音声未読込なら何もしない。同じパスの未処理の予約は後の指定で上書きされる。
- 使用例　`ObjSound_Play(id)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSound_Play)

---

<a id="dxFunction-ObjSound_SetFade"></a>

## ObjSound_SetFade（引数：2）

- 書式　`ObjSound_SetFade(id, delta)`

**引数**

1. `id`（real）サウンドオブジェクトID
2. `delta`（real）1秒あたりの音量変化量

- 処理　音量の変化速度を設定する。
- 戻り値　返却なし
- 注意　対象が無効または音声未読込なら何もしない。非有限値は無視する。負で減少、正で増加、0で変化を止める。
- 使用例　`ObjSound_SetFade(id, -25)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSound_SetFade)

---

<a id="dxFunction-ObjSound_SetLoopEnable"></a>

## ObjSound_SetLoopEnable（引数：2）

- 書式　`ObjSound_SetLoopEnable(id, enabled)`

**引数**

1. `id`（real）サウンドオブジェクトID
2. `enabled`（boolean）有効ならtrue

- 処理　ループ再生を有効または無効にする。
- 戻り値　返却なし
- 注意　対象が無効または音声未読込なら何もしない。次の再生予約に使う設定。
- 使用例　`ObjSound_SetLoopEnable(id, true)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSound_SetLoopEnable)

---

<a id="dxFunction-ObjSound_SetLoopSampleCount"></a>

## ObjSound_SetLoopSampleCount（引数：3）

- 書式　`ObjSound_SetLoopSampleCount(id, start, end)`

**引数**

1. `id`（real）サウンドオブジェクトID
2. `start`（real）ループ開始サンプル位置
3. `end`（real）ループ終了サンプル位置

- 処理　サンプル位置をサンプリング周波数で割って秒に換算し、ループ区間を設定する。
- 戻り値　返却なし
- 注意　対象が無効または音声未読込なら何もしない。非有限値は無視する。ループの有効化は ObjSound_SetLoopEnable で行う。例は44.1kHzの音声の1秒から2秒まで。
- 使用例　`ObjSound_SetLoopSampleCount(id, 44100, 88200)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSound_SetLoopSampleCount)

---

<a id="dxFunction-ObjSound_SetLoopTime"></a>

## ObjSound_SetLoopTime（引数：3）

- 書式　`ObjSound_SetLoopTime(id, start, end)`

**引数**

1. `id`（real）サウンドオブジェクトID
2. `start`（real）ループ開始位置（秒）
3. `end`（real）ループ終了位置（秒）

- 処理　秒単位でループ区間を設定する。
- 戻り値　返却なし
- 注意　対象が無効または音声未読込なら何もしない。非有限値は無視する。ループの有効化は ObjSound_SetLoopEnable で行う。
- 使用例　`ObjSound_SetLoopTime(id, 1, 2)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSound_SetLoopTime)

---

<a id="dxFunction-ObjSound_SetPanRate"></a>

## ObjSound_SetPanRate（引数：2）

- 書式　`ObjSound_SetPanRate(id, pan)`

**引数**

1. `id`（real）サウンドオブジェクトID
2. `pan`（real）定位（−100が左、0が中央、100が右）

- 処理　左右の定位を設定する。
- 戻り値　返却なし
- 注意　対象が無効または音声未読込なら何もしない。非有限値は無視する。範囲外は制限する。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSound_SetPanRate)

---

<a id="dxFunction-ObjSound_SetRestartEnable"></a>

## ObjSound_SetRestartEnable（引数：2）

- 書式　`ObjSound_SetRestartEnable(id, enabled)`

**引数**

1. `id`（real）サウンドオブジェクトID
2. `enabled`（boolean）有効ならtrue

- 処理　再生中に再度再生を要求した場合の再スタートを有効または無効にする。
- 戻り値　返却なし
- 注意　対象が無効または音声未読込なら何もしない。次の再生予約に使う設定。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSound_SetRestartEnable)

---

<a id="dxFunction-ObjSound_SetSoundDivision"></a>

## ObjSound_SetSoundDivision（引数：2）

- 書式　`ObjSound_SetSoundDivision(id, division)`

**引数**

1. `id`（real）サウンドオブジェクトID
2. `division`（real）SOUND_BGM、SOUND_SE、SOUND_VOICE などの区分番号

- 処理　音声を指定した音量管理区分に割り当てる。
- 戻り値　返却なし
- 注意　対象が無効または音声未読込なら何もしない。存在しない区分には変更しない。
- 使用例　`ObjSound_SetSoundDivision(id, SOUND_SE)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSound_SetSoundDivision)

---

<a id="dxFunction-ObjSound_SetVolumeRate"></a>

## ObjSound_SetVolumeRate（引数：2）

- 書式　`ObjSound_SetVolumeRate(id, volume)`

**引数**

1. `id`（real）サウンドオブジェクトID
2. `volume`（real）音量（0～100）

- 処理　音量を設定する。
- 戻り値　返却なし
- 注意　対象が無効または音声未読込なら何もしない。非有限値は無視する。範囲外は制限する。
- 使用例　`ObjSound_SetVolumeRate(id, 50)`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSound_SetVolumeRate)

---

<a id="dxFunction-ObjSound_Stop"></a>

## ObjSound_Stop（引数：1）

- 書式　`ObjSound_Stop(id)`

**引数**

1. `id`（real）サウンドオブジェクトID

- 処理　音声を停止し、未実行の再生予約も取り消す。
- 戻り値　返却なし
- 注意　対象が無効または音声未読込なら何もしない。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-ObjSound_Stop)

---

<a id="dxFunction-PlayBGM"></a>

## PlayBGM（引数：3）

- 書式　`PlayBGM(path, start, end)`

**引数**

1. `path`（string）登録した音声ファイルのパス
2. `start`（real）ループ開始位置（秒）
3. `end`（real）ループ終了位置（秒）

- 処理　BGM区分でループを有効にし、指定区間で再生を予約する。
- 戻り値　返却なし
- 注意　LoadSound で未登録のパス、または非有限の開始・終了位置なら予約しない。同じパスの未処理の予約は後の指定で上書きされる。
- 対応元　[dxFunction](../dxFunction.md#dxFunction-PlayBGM)

---

<a id="dxFunction-PlaySE"></a>

## PlaySE（引数：1）

- 書式　`PlaySE(path)`

**引数**

1. `path`（string）登録した音声ファイルのパス

- 処理　ループなしの効果音として再生を予約する。
- 戻り値　返却なし
- 注意　LoadSound で登録されていないパスなら何もしない。同じパスの未処理の予約は後の指定で上書きされる。
- 使用例　`PlaySE("effect.wav")`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-PlaySE)

---

<a id="dxFunction-RemoveSound"></a>

## RemoveSound（引数：1）

- 書式　`RemoveSound(path)`

**引数**

1. `path`（string）登録した音声ファイルのパス

- 処理　音声プレイヤーに削除を要求し、登録を解除する。
- 戻り値　返却なし
- 注意　LoadSound で登録されていないパスなら何もしない。
- 使用例　`RemoveSound("effect.wav")`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-RemoveSound)

---

<a id="dxFunction-StopSound"></a>

## StopSound（引数：1）

- 書式　`StopSound(path)`

**引数**

1. `path`（string）登録した音声ファイルのパス

- 処理　再生を止め、予約も取り消す。
- 戻り値　返却なし
- 注意　LoadSound で登録されていないパスなら何もしない。
- 使用例　`StopSound("effect.wav")`
- 対応元　[dxFunction](../dxFunction.md#dxFunction-StopSound)

---

