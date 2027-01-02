# ステージ関連

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`GetCameraFocusPermitPriorityI`](#stgFunction-GetCameraFocusPermitPriorityI)
- [`GetPlayerRenderPriorityI`](#stgFunction-GetPlayerRenderPriorityI)
- [`GetStgFrameRenderPriorityMaxI`](#stgFunction-GetStgFrameRenderPriorityMaxI)
- [`GetStgFrameRenderPriorityMinI`](#stgFunction-GetStgFrameRenderPriorityMinI)
- [`IsIntersected_Line_Circle`](#stgFunction-IsIntersected_Line_Circle)
- [`IsIntersected_Obj_Obj`](#stgFunction-IsIntersected_Obj_Obj)
- [`SetStgFrame`](#stgFunction-SetStgFrame)
- [`StartSlow`](#stgFunction-StartSlow)
- [`StopSlow`](#stgFunction-StopSlow)

<a id="stgFunction-GetCameraFocusPermitPriorityI"></a>

## GetCameraFocusPermitPriorityI（引数：0）

- 書式　`GetCameraFocusPermitPriorityI()`

**引数：** なし


- 処理　カメラのフォーカス制御を切り替える描画優先度を調べる。
- 戻り値　real 優先度の番号。
- 注意　現在のステージ情報を参照する。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetCameraFocusPermitPriorityI)

---

<a id="stgFunction-GetPlayerRenderPriorityI"></a>

## GetPlayerRenderPriorityI（引数：0）

- 書式　`GetPlayerRenderPriorityI()`

**引数：** なし


- 処理　自機の描画優先度に描画区分数から1を引いた値を掛ける。
- 戻り値　real 描画優先度。自機を取得できなければ30。
- 注意　整数への丸め処理はない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetPlayerRenderPriorityI)

---

<a id="stgFunction-GetStgFrameRenderPriorityMaxI"></a>

## GetStgFrameRenderPriorityMaxI（引数：0）

- 書式　`GetStgFrameRenderPriorityMaxI()`

**引数：** なし


- 処理　ステージ枠を適用する描画優先度の上限を調べる。
- 戻り値　real 優先度の番号。
- 注意　現在のステージ情報を参照する。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetStgFrameRenderPriorityMaxI)

---

<a id="stgFunction-GetStgFrameRenderPriorityMinI"></a>

## GetStgFrameRenderPriorityMinI（引数：0）

- 書式　`GetStgFrameRenderPriorityMinI()`

**引数：** なし


- 処理　ステージ枠を適用する描画優先度の下限を調べる。
- 戻り値　real 優先度の番号。
- 注意　現在のステージ情報を参照する。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-GetStgFrameRenderPriorityMinI)

---

<a id="stgFunction-IsIntersected_Line_Circle"></a>

## IsIntersected_Line_Circle（引数：8）

- 書式　`IsIntersected_Line_Circle(x1, y1, x2, y2, width, x, y, radius)`

**引数**

1. `x1`（real）始点X（px）
2. `y1`（real）始点Y（px）
3. `x2`（real）終点X（px）
4. `y2`（real）終点Y（px）
5. `width`（real）判定幅（px）
6. `x`（real）中心X（px）
7. `y`（real）中心Y（px）
8. `radius`（real）半径（px）

- 処理　両端のいずれかが円内か円周上なら交差とする。ほかは中心の射影が線分内にあり距離が幅と半径の和より小さいか調べる。
- 戻り値　boolean 交差ならtrue。
- 注意　端点検査には線幅を加算しない。長さ0なら端点検査のみ。
- 使用例　`IsIntersected_Line_Circle(0, 0, 10, 0, 1, 5, 0, 2)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-IsIntersected_Line_Circle)

---

<a id="stgFunction-IsIntersected_Obj_Obj"></a>

## IsIntersected_Obj_Obj（引数：2）

- 書式　`IsIntersected_Obj_Obj(first, second)`

**引数**

1. `first`（real）弾オブジェクトID
2. `second`（real）比較する弾オブジェクトID

- 処理　両方の弾の判定形状を組み合わせ、交差する組を探す。
- 戻り値　boolean 1組でも交差すればtrue。
- 注意　対象が弾でない、存在しない、または判定形状が空の場合はfalse。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-IsIntersected_Obj_Obj)

---

<a id="stgFunction-SetStgFrame"></a>

## SetStgFrame（引数：6）

- 書式　`SetStgFrame(left, top, right, bottom, minPriority, maxPriority)`

**引数**

1. `left`（real）左端（px、整数）
2. `top`（real）上端（px、整数）
3. `right`（real）右端（px、整数）
4. `bottom`（real）下端（px、整数）
5. `minPriority`（real）描画優先度の下限（整数）
6. `maxPriority`（real）描画優先度の上限（整数）

- 処理　ステージ描画矩形とその適用優先度の範囲を更新する。
- 戻り値　返却なし
- 注意　整数変換できなければ何もしない。幅や高さの差が符号付き32ビットに収まらない場合も無視する。
- 使用例　`SetStgFrame(32, 16, 416, 464, 20, 80)`
- 対応元　[stgFunction](../stgFunction.md#stgFunction-SetStgFrame)

---

<a id="stgFunction-StartSlow"></a>

## StartSlow（引数：2）

- 書式　`StartSlow(target, fps)`

**引数**

1. `target`（任意）対象指定（現実装では無視）
2. `fps`（real）目標FPS（整数、1～60に制限）

- 処理　全体に擬似スローを設定する。自機スクリプトとそれ以外で設定を別々に保持する。
- 戻り値　返却なし
- 注意　整数変換できなければ何もしない。同じ側から再指定すると上書きする。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-StartSlow)

---

<a id="stgFunction-StopSlow"></a>

## StopSlow（引数：1）

- 書式　`StopSlow(target)`

**引数**

1. `target`（任意）対象指定（現実装では無視）

- 処理　呼び出し元の側に登録した全体の擬似スローを解除する。
- 戻り値　返却なし
- 注意　もう一方の側の設定は解除しない。
- 対応元　[stgFunction](../stgFunction.md#stgFunction-StopSlow)

---

