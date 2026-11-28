[English](README.md) | [日本語](README_jp.md)

# doko

ここはどこ? 日本語プログラミング言語 [する](https://github.com/suru-lang/suru) で書いた、緯度経度(GPS)から日本の住所と郵便番号を答えるコマンドです。ほかの する のプログラムから読める `「住所」` のライブラリでもあります。

段階に分けて作っています(計画: [#1](https://github.com/suru-lang/doko/issues/1))。この版は、国土地理院の逆ジオコーダに市区町村コードと町字(丁目まで)を聞き、日本郵便の郵便番号データで都道府県と市区町村の名前を引きます。郵便番号そのものは次の段階からです。

## 作り方

[kumu](https://github.com/suru-lang/suru/blob/main/README_jp.md) で作ります(する 0.13.0 以上と、HTTPS のための OpenSSL が要ります):

```sh
kumu 作る      # このリポジトリの写しで: 出力/doko を作る
kumu 試験      # 試験を流す(ネットは要りません)
```

## 使い方

```sh
doko 35.681236 139.767125      # 13101 東京都千代田区丸の内一丁目
doko 35.681236,139.767125      # 地図アプリからコピーした形でも
doko --更新                     # 日本郵便の最新のデータを取ってくる
```

| オプション | 意味 |
|---|---|
| `--更新`, `--update` | 日本郵便の最新の郵便番号データを取ってくる(座標があれば、答える前に) |
| `--データ`, `--data` フォルダ | 郵便番号データを置くフォルダ(既定は `$XDG_DATA_HOME/doko` か `~/.local/share/doko`、Windows は `%LOCALAPPDATA%\doko`) |
| `-h`, `--help`, `--使い方` | 使い方を出す |
| `-V`, `--version`, `--版` | 版を出す |

緯度と経度は十進の度で、北と東が正です。郵便番号データ(約 18 MB)は初めて要るときに取ってきて、標準エラーにそう出します。日本郵便は毎月末に更新するので、40日より古いと標準エラーで知らせます(答えは出します)。zip を開くには `unzip` か `tar`(macOS と Windows 10 以降の bsdtar)が要ります。終了コードは、答えられれば 0、知らないオプション・読めない座標・つながらない・日本の外か海の上なら 1 です。

## データの出どころ

- 国土地理院の逆ジオコーダ(`https://mreversegeocoder.gsi.go.jp/reverse-geocoder/LonLatToAddress`、キー不要)。
- 日本郵便の郵便番号データ(`https://www.post.japanpost.jp/service/search/zipcode/download/utf/zip/utf_ken_all.zip`、UTF-8・1レコード1行)。

## ライセンス

MIT([LICENSE](LICENSE))。
