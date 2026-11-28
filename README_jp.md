[English](README.md) | [日本語](README_jp.md)

# doko

ここはどこ? 日本語プログラミング言語 [する](https://github.com/suru-lang/suru) で書いた、緯度経度(GPS)から日本の住所と郵便番号を答えるコマンドです。ほかの する のプログラムから読める `「住所」` のライブラリでもあります。

段階に分けて作っています(計画: [#1](https://github.com/suru-lang/doko/issues/1))。この版は、国土地理院の逆ジオコーダに聞いて、市区町村コードと町字(丁目まで)を答えます。日本郵便のデータからの郵便番号は次の段階からです。

## 作り方

[kumu](https://github.com/suru-lang/suru/blob/main/README_jp.md) で作ります(する 0.13.0 以上と、HTTPS のための OpenSSL が要ります):

```sh
kumu 作る      # このリポジトリの写しで: 出力/doko を作る
kumu 試験      # 試験を流す(ネットは要りません)
```

## 使い方

```sh
doko 35.681236 139.767125      # 13101 丸の内一丁目
doko 35.681236,139.767125      # 地図アプリからコピーした形でも
```

| オプション | 意味 |
|---|---|
| `-h`, `--help`, `--使い方` | 使い方を出す |
| `-V`, `--version`, `--版` | 版を出す |

緯度と経度は十進の度で、北と東が正です。終了コードは、答えられれば 0、知らないオプション・読めない座標・つながらない・日本の外か海の上なら 1 です。

## データの出どころ

- 国土地理院の逆ジオコーダ(`https://mreversegeocoder.gsi.go.jp/reverse-geocoder/LonLatToAddress`、キー不要)。

## ライセンス

MIT([LICENSE](LICENSE))。
