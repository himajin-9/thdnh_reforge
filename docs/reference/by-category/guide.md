# 構文・スクリプトの書き方・動作仕様

[機能別索引](README.md)

既存の2.0.0の公式配布文書を入口として整理した概要です。旧版のExcelの構文・動作仕様をすべて再記述したものではありません。

## スクリプト構文

| 項目 | 説明 |
|---|---|
| 世代指定 | 省略または `#ScriptVersion[3]` は世代3、`#ScriptVersion[4]` は世代4。 |
| include | 読み込み元の世代を継承する。異世代を明示するとエラー。 |
| 名前空間 | 世代4では公開済みの組み込み修飾名を使用可能。従来名も残る。 |
| 文字コード | 世代4ではUTF-8（BOM有無）、CP932、BOM付きUTF-16LE。判別が曖昧ならASCII行の `#ScriptEncoding[UTF-8]` または `#ScriptEncoding[CP932]` で指定。 |
| 世代4の構文 | `const`、`enum`、`do { ... } while (条件);`、`continue;`、単添字の複合代入など。 |
| 論理演算 | `&&` と `\|\|` は同順位・左結合で短絡評価。括弧で順序を明示。 |

詳細・構文例：[1.xからの移行](../../manual/migration.md)

## スクリプトの書き方

- [導入・基本操作](../../manual/README.md)
- [スクリプト操作・イベント](script.md)
- [パッケージスクリプト](package.md)
- [自機専用関数](player.md)
- [ゲーム制御（ポーズ・終了・リプレイ保存画面の設定）](system.md)
- [世代4専用API](generation4.md)

## 動作仕様・機能ごとの調べ方

- [ゲーム制御・システム](control.md)
- [ステージ関連](stage.md)
- [自機関連](stage-player.md)・[敵関連](stage-enemy.md)
- [弾・レーザー](stage-shot.md)・[アイテム](stage-item.md)
- [描画オブジェクト](render-objects.md)・[ゲームオブジェクト](game-objects.md)
- [攻撃終了通知、通し・練習モード、演出待機](../attack-effects-v4.md)
- [定数の名前順索引](../constants.md)

同名の関数でも登録先で使用可能な文脈が異なる場合があります。各関数の対応元を参照してください。
