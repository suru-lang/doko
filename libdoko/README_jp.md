[English](README.md) | [日本語](README_jp.md)

# libdoko: C から doko を使う

libdoko は、[doko](https://github.com/suru-lang/doko) のライブラリを、C(と C++・Python・Go・Rust など C を呼べる言語)から呼べる共有ライブラリにしたものです。`libdoko.so`(macOS は `.dylib`、Windows は `.dll`)とヘッダ `doko.h` です。`doko` のコマンドと同じく、緯度経度から日本の郵便番号と住所(町字まで)を答えます。国土地理院の逆ジオコーダに聞き、日本郵便の郵便番号データを引きます。

## 手に入れ方

### 作ってあるファイル

版 0.2.0 から、それぞれの[リリース](https://github.com/suru-lang/doko/releases)に、linux-amd64・linux-arm64・macos-arm64・windows-amd64 用の `doko-版-PLATFORM.tar.gz`(Windows は `.zip`)があります。中身は次のとおりです:

| ファイル | 何か |
| --- | --- |
| `bin/doko` | コマンド(Windows は `bin/doko.exe`) |
| `lib/libdoko.so` | ライブラリ(macOS は `.dylib`。Windows は `bin/libdoko.dll` と import ライブラリ `lib/libdoko.dll.a`) |
| `include/doko.h` | ヘッダ |
| `example.c` | 下の例 |

する も clang も要りませんが、HTTPS のために OpenSSL 3 を使います:

- Linux: Ubuntu 22.04 で作っています。glibc 2.35 以上と `libssl3` が要ります(たいていのディストリビューションにあります)。
- macOS: Homebrew の OpenSSL 3 が要ります(`brew install openssl@3`)。
- Windows: OpenSSL の DLL は `bin/` に、証明書は `etc/ssl/` に入っています。フォルダはまとめたまま使います。

### 自分で作る

[する](https://github.com/suru-lang/suru) 0.13.2 以上(と、doko と同じく OpenSSL)で:

```sh
cd libdoko
kumu 作る        # 出力/libdoko.so と 出力/doko.h を作る
kumu 試験        # libdoko.suru の例を動かす
```

## 使い方

```c
#include <stdio.h>
#include "doko.h"

int main(void) {
    char *s = doko_address(35.681236, 139.767125, "");
    if (s == NULL) {
        printf("error: %s\n", doko_last_error());
        return 1;
    }
    printf("%s\n", s);  /* 〒100-0005 東京都千代田区丸の内一丁目 */
    doko_free(s);
    return 0;
}
```

```sh
cc main.c -Iinclude -Llib -ldoko -Wl,-rpath,"$PWD/lib" -o main && ./main
```

Windows(MSYS2 UCRT64 か MinGW)では `-Llib -ldoko` でリンクし、プログラムを `libdoko.dll` の隣(`bin/`)に置きます。[`例/main.c`](例/main.c) に全部の関数の例があります。

答える呼び出しは、毎回ネットで国土地理院に聞きます。最初の呼び出しは郵便番号データ(約 18 MB)をデータのフォルダに取ってきて、標準エラーにそう出します。日本郵便は毎月末に更新するので、40日より古いと標準エラーで知らせます。

## 関数

### doko_address

```c
char *doko_address(double latitude, double longitude, const char *data_dir);
```

その場所の郵便番号と住所を、`doko` がオプションなしで出す形で返します。

- `latitude`・`longitude`: 十進の度で、北と東が正。
- `data_dir`: 郵便番号データのフォルダ。`""` は既定の `$XDG_DATA_HOME/doko` か `~/.local/share/doko`(Windows は `%LOCALAPPDATA%\doko`)で、コマンドと同じフォルダです。
- `〒100-0005 東京都千代田区丸の内一丁目` のような新しい UTF-8 の文字列を返します。その町字に郵便番号が2つ以上あれば、`doko` が終了コード 2 で出すのと同じく、郵便番号ごとに1行を `\n` でつないで返します(終わりに改行はありません)。`doko_free` で解放します。エラーなら `NULL` を返します(「エラー」)。

### doko_json

```c
char *doko_json(double latitude, double longitude, const char *data_dir);
```

同じ答えを、`doko --json` と同じ JSON 1つで返します:

```json
{"郵便番号":"1000005","都道府県":"東京都","市区町村":"千代田区","町字":"丸の内一丁目","自治体コード":"13101","緯度":35.681236,"経度":139.767125,"規則":3,"候補":[{"郵便番号":"1000005","町域":"丸の内（次のビルを除く）","町域読み":"マルノウチ（ツギノビルヲノゾク）"}]}
```

`郵便番号` は決まらなければ `null` で、候補はいつも `候補` にあります。`規則` は町字を合わせた規則です(1〜7、郵便番号データにその市区町村の行がなければ 0。[README](../README_jp.md) の「町字の合わせ方」)。`doko_free` で解放します。

### doko_update

```c
int64_t doko_update(const char *data_dir);
```

日本郵便の最新の郵便番号データをフォルダ(`""` なら既定)に取ってきて、行の数(約 12万4千)を返します。エラーなら 0 を返します。

### エラー

失敗した呼び出しは `NULL`(か 0)を返し、プログラムは止まりません。そのとき `doko_last_error()` が理由を返します。UTF-8 の文字列で、同じスレッドで次に呼ぶまで使えます(成功した呼び出しの後は `NULL` です)。理由は する のソースの場所から始まります(例: `51行目 22文字目: その場所の住所は分かりません(日本の外か海の上です)`)。次のときに失敗します:

- 日本の外か海の上、
- -90 から 90 の外の緯度か、-180 から 180 の外の経度、
- 国土地理院か日本郵便につながらない(`国土地理院の逆ジオコーダに聞けませんでした(…)`)。

### doko.h のほかの関数

`doko.h` には、する の共有ライブラリにいつもある補助の関数もあります: `doko_init`(呼ばなくてもかまいません。最初の呼び出しで初期化します)・`doko_free`・`doko_last_error`、それにこれらの関数では使わない `doko_value` の手札です。どのスレッドからでも呼べます。

## ライセンス

doko と同じ MIT です([LICENSE](../LICENSE))。答えは国土地理院の逆ジオコーダと日本郵便の郵便番号データから作ります([README](../README_jp.md) の「データの出どころ」)。
