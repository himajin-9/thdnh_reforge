# 自機専用関数

[機能別索引](README.md) · [名前順索引](../functions.md)

世代3・4共通。利用できる文脈は各詳細の登録表を確認してください。

## 関数一覧

- [`CallSpell`](#stgPlayerFunction-CallSpell)
- [`CreatePlayerShotA1`](#stgPlayerFunction-CreatePlayerShotA1)
- [`GetSpellManageObject`](#stgPlayerFunction-GetSpellManageObject)
- [`LoadPlayerShotData`](#stgPlayerFunction-LoadPlayerShotData)
- [`ReloadPlayerShotData`](#stgPlayerFunction-ReloadPlayerShotData)

<a id="stgPlayerFunction-CallSpell"></a>

## CallSpell（引数：0）

- 書式　`CallSpell()`

**引数：** なし


- 処理　自機が発動条件を満たすとスペル管理オブジェクトを作成し EV_REQUEST_SPELL を要求する。
- 戻り値　返却なし
- 注意　自機がないときは何もしない。イベントはbooleanを返す必要があり、falseなら発動を取り消す。
- 使用例　`CallSpell()`
- 対応元　[stgPlayerFunction](../stgPlayerFunction.md#stgPlayerFunction-CallSpell)

---

<a id="stgPlayerFunction-CreatePlayerShotA1"></a>

## CreatePlayerShotA1（引数：7）

- 書式　`CreatePlayerShotA1(x, y, speed, angle, damage, life, graphic)`

**引数**

1. `x`（real）ステージ内のX座標（px）
2. `y`（real）ステージ内のY座標（px）
3. `speed`（real）速度（px/フレーム）
4. `angle`（real）進行方向（度。右が0、下が90）
5. `damage`（real）攻撃力
6. `life`（real）弾の耐久値
7. `graphic`（real）弾画像ID（32ビット整数）

- 処理　自機の通常弾を生成し、攻撃力と耐久値を設定する。
- 戻り値　real 生成したオブジェクトID。整数変換または登録に失敗すると−1。
- 注意　画像IDの変換後、自機が存在し発射不可なら値を返さない。
- 使用例　`CreatePlayerShotA1(192, 400, 8, 270, 5, 1, graphic)`
- 対応元　[stgPlayerFunction](../stgPlayerFunction.md#stgPlayerFunction-CreatePlayerShotA1)

---

<a id="stgPlayerFunction-GetSpellManageObject"></a>

## GetSpellManageObject（引数：0）

- 書式　`GetSpellManageObject()`

**引数：** なし


- 処理　自機のスペル管理オブジェクトを探す。
- 戻り値　real 管理オブジェクトID。自機または管理対象がなければ−1。
- 注意　個々の攻撃判定のIDとは区別する。
- 対応元　[stgPlayerFunction](../stgPlayerFunction.md#stgPlayerFunction-GetSpellManageObject)

---

<a id="stgPlayerFunction-LoadPlayerShotData"></a>

## LoadPlayerShotData（引数：1）

- 書式　`LoadPlayerShotData(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　パスを正規化して自機弾の定義を読み込む。
- 戻り値　boolean 読み込み処理の成否。
- 注意　同じファイルを強制的に読み直すには ReloadPlayerShotData を使う。
- 対応元　[stgPlayerFunction](../stgPlayerFunction.md#stgPlayerFunction-LoadPlayerShotData)

---

<a id="stgPlayerFunction-ReloadPlayerShotData"></a>

## ReloadPlayerShotData（引数：1）

- 書式　`ReloadPlayerShotData(path)`

**引数**

1. `path`（string）読み込むファイルのパス

- 処理　パスを正規化して自機弾の定義を再読み込みする。
- 戻り値　boolean 読み込み処理の成否。
- 注意　同じファイルを強制的に読み直すには ReloadPlayerShotData を使う。
- 対応元　[stgPlayerFunction](../stgPlayerFunction.md#stgPlayerFunction-ReloadPlayerShotData)

---

