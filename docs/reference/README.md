# スクリプトリファレンス 1.0.1

[入口](../../README.md) ｜ [マニュアル](../manual/README.md) ｜ [関数索引](functions.md) ｜ [定数索引](constants.md)

## 単発原稿の最小例

```text
#TouhouDanmakufu[Single]
#ScriptVersion[3]
#Title["Example"]
#Text["Index example"]
@Initialize {
    let values = [1, 2, 3];
    WriteLog(length(values));
    WriteLog(sin(90));
    WriteLog(GetOwnScriptID);
}
@MainLoop { yield; }
```

let で変数を宣言し、代入や呼出文の末尾は ; で閉じます。ブロックは { } で囲みます。@Initialize は初期化、@MainLoop は進行を担います。@Event は通知を受けて処理する入口です。task で処理を定義し、呼出後の処理を yield で中断して次の再開に譲ります。終了条件のないループではフレームを譲る位置を確認してください。

`#include "./lib.txt"` で別ファイルを読み込めます。連携検査は include 元からの相対位置を保ちます。[同名ファイルの検査例](../../build/windows/editor-contract/v1/check/) も参照してください。既存の CP932 と BOM 付き UTF-16LE はファイルごとに保持し、変換はコピーで試します。

## 実装で確認した例

|名前|引数|戻り値・使用例|
|---|---|---|
|length|配列1個|要素数を real で返します。上の例では3です。|
|sin|角度 real 1個、度単位|正弦を real で返します。sin(90) は約1です。|
|GetOwnScriptID|0個|呼出元のスクリプトIDを real で返します。引数なしで使用します。|

出典は [Script.cpp](../../source/GcLib/gstd/Script.cpp)、[ScriptClient.cpp](../../source/GcLib/gstd/ScriptClient.cpp)、[ScriptManager.cpp](../../source/GcLib/directx/ScriptManager.cpp) です。1.0.0 を登録比較の初版とし、RCから関数・定数の登録変更はありません。索引は各版の実登録と同じ辞書生成処理から作成します。全関数の動作保証や全種別共通の利用保証はありません。
