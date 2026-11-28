[English](README.md) | [日本語](README_jp.md)

# doko

Where am I? A command, written in the Japanese programming language [Suru](https://github.com/suru-lang/suru), that answers the Japanese address and postal code for GPS coordinates. It is also a library, `「doko/住所」`, that other Suru programs can read.

It asks the reverse geocoder of the Geospatial Information Authority of Japan (GSI) for the municipality code and the town (chōme), and finds the postal code in the postal code data of Japan Post. It reads decimal degrees, degrees-minutes-seconds, NMEA sentences of a GPS receiver, lines on standard input and GPX files (plan: [#1](https://github.com/suru-lang/doko/issues/1)).

## Installing and building

With [kumu](https://github.com/suru-lang/suru/blob/main/README.md) (Suru 0.13.0 or later, and OpenSSL for HTTPS):

```sh
kumu 導入 github.com/suru-lang/doko   # build the newest version and put doko in ~/.local/bin
kumu 作る                             # in a clone of this repository: makes 出力/doko
kumu 導入                             # in a clone: put that build in ~/.local/bin
kumu 試験                             # runs the tests (no network needed)
```

`kumu 導入` says how to add `~/.local/bin` to PATH if it is missing, and `--先 フォルダ` puts doko somewhere else.

### As a library

Other Suru programs can read the libraries `「doko/住所」` (coordinates to the address and postal code), `「doko/入力」` (NMEA sentences and GPX files) and `「doko/郵便」` (the Japan Post data); see "API documentation". Add this repository to `依存` in your `組.suru`:

```suru
依存 とは 「github.com/suru-lang/doko」
```

```suru
「標準」 を 読み込んで 使う
「doko/住所」 を 読み込む

# 東京駅の郵便番号を出す === print the postal code of Tokyo Station
郵便番号を見せする は 数 を 返す 入出力動作
郵便番号を見せする とは 以下の手順です
  座 とは 「35°40'52.4"N 139°46'1.6"E」 を 住所内の座標文解釈して 取出する
  r とは 座 を 「」 で 住所内の住所取得した 結果
  もし r が
    答 の 成功 ならば （答 を 住所内の郵便番号群にする） を 「・」 で 結合して 表示する
    e の 失敗 ならば e を 表示する
  以上です

郵便番号を見せする
```

### Prebuilt files

From version 0.2.0, each [release](https://github.com/suru-lang/doko/releases) has `doko-VERSION-PLATFORM.tar.gz` (`.zip` for Windows) for linux-amd64, linux-arm64, macos-arm64 and windows-amd64, made by the workflow `.github/workflows/配布.yml` when a release is published. Each has the command (`bin/doko`) and the C library (`lib/`, `include/doko.h`). They need no Suru and no clang, but they use OpenSSL 3 (`libssl3` on Linux, `brew install openssl@3` on macOS; the DLLs are included for Windows).

### From C

[`libdoko/`](libdoko/README.md) makes the library into a shared library that C, C++, Python, Go, Rust and so on can call (`libdoko.so`, `.dylib`, `.dll` and `doko.h`), with three functions:

```c
char *doko_address(double latitude, double longitude, const char *data_dir);
char *doko_json(double latitude, double longitude, const char *data_dir);
int64_t doko_update(const char *data_dir);
```

`doko_address(35.681236, 139.767125, "")` is 「〒100-0005 東京都千代田区丸の内一丁目」. The manual is [libdoko/README.md](libdoko/README.md).

## Usage

```sh
doko 35.681236 139.767125      # 〒100-0005 東京都千代田区丸の内一丁目
doko 35.681236,139.767125      # the form copied from a map app works too
doko -a 35.681236 139.767125   # every candidate row of the Japan Post data, with readings (kana)
doko --json 35.681236 139.767125
doko "35°40'52.4\"N" "139°46'1.6\"E"   # degrees, minutes and seconds
doko - < log.txt               # one coordinate or NMEA sentence per line
doko walk.gpx                  # the points of a GPX file
doko --更新                     # download the latest Japan Post data
```

| Option | Meaning |
|---|---|
| `-a`, `--all`, `--すべて` | Print the municipality code, the town from GSI and the rule that matched, then every candidate row with readings |
| `--json` | Print one JSON object (below) |
| `--更新`, `--update` | Download the latest postal code data of Japan Post (with coordinates: before answering) |
| `--データ`, `--data` folder | The folder for the postal code data (default `$XDG_DATA_HOME/doko`, or `~/.local/share/doko`; `%LOCALAPPDATA%\doko` on Windows) |
| `-h`, `--help`, `--使い方` | Print the usage |
| `-V`, `--version`, `--版` | Print the version |

Latitude and longitude are decimal degrees, positive for north and east, or the other forms in [Other input forms](#other-input-forms). The postal code data (about 18 MB) is downloaded the first time it is needed, with a note on standard error. Japan Post updates it at the end of each month, so when it is older than 40 days `doko` says so on standard error (and still answers). Opening the zip needs `unzip`, or `tar` (bsdtar on macOS and Windows 10 or later). The exit code is 0 when the postal code is decided, 2 when there are two or more candidates (one line for each postal code, with its town areas), and 1 for an unknown option, coordinates that cannot be read, no connection, or a place outside Japan or on the sea.

`--json` prints:

```json
{"郵便番号":"1000005","都道府県":"東京都","市区町村":"千代田区","町字":"丸の内一丁目","自治体コード":"13101","緯度":35.681236,"経度":139.767125,"規則":3,"候補":[{"郵便番号":"1000005","町域":"丸の内（次のビルを除く）","町域読み":"マルノウチ（ツギノビルヲノゾク）"}]}
```

`郵便番号` is `null` when it is not decided; the candidates are always in `候補`.

## Other input forms

- **Degrees, minutes and seconds**: `35°40'52.4"N`, `35°40′52.4″N`, `N35°40'52.4"` or `北35度40分52.4秒`; minutes and seconds may be left out (`35°40.87'N`). S and W (南・西) make the value negative. When the letters are there, the longitude may come first. Do not put spaces inside one value (a space before the letter is fine).
- **NMEA sentences** from a GPS receiver: `$GPGGA`, `$GPRMC` and `$GPGLL` (any talker, such as `$GN…`). The checksum after `*` is checked. Sentences without a fix, and other sentences such as `$GPGSV`, are skipped.
- **Standard input** with `-`: one coordinate or NMEA sentence per line. Empty lines and lines starting with `#` are skipped. Lines are answered as they come, so a GPS receiver can be piped in (`gpspipe -r | doko -`).
- **GPX files** (a name ending in `.gpx`): the `trkpt`, `wpt` and `rtept` points in order.

With `-` and GPX, each output line starts with the coordinate (`35.681236,139.767125`) and a tab (`--json` prints one JSON object per point, which has the coordinate in it). When the same point comes again right after itself, the answer is printed again without asking GSI; between other points `doko` waits 0.2 seconds. A line or point that cannot be read or answered prints `doko: 3行目: …` (`3点目` for GPX) on standard error, and the rest go on. The exit code is 1 if any point failed, else 2 if any had only candidates, else 0.

```sh
$ printf '35.681236,139.767125\n43.0618 141.3545\n' | doko -
35.681236,139.767125	〒100-0005 東京都千代田区丸の内一丁目
43.061800,141.354500	〒060-0001 北海道札幌市中央区北一条西二丁目
```

## How the town is matched

GSI gives a town name like `丸の内一丁目`, and the Japan Post data has town areas like `丸の内（次のビルを除く）` (one postal code for every chōme, and one for each floor of some buildings). `照合.suru` compares them after normalizing both (full-width digits and kanji numerals to digits, `ヶ` to `ケ`, without `大字` and a leading `字`), and takes the first of these rules that finds a row:

1. The same name (or the name with `町`).
2. The same name without the `…丁目` at the end.
3. A town area with a note in parentheses: the one whose chōme range (`（１〜１９丁目）`) has the chōme, else `（その他）` or `（…を除く）`, else all of them.
4. The longest town area that the name begins with.
5. The town areas that begin with the name (`長浜町沖浦` → `長浜町沖浦甲`, `乙`, `丙`).
6. The row `以下に掲載がない場合` of the municipality.
7. Every row of the municipality.

The rows for floors of buildings are not used. `道具/照合の例.tsv` has 300 real places collected from GSI on 2026-11-28; CI checks them against the latest Japan Post data with `道具/照合を確かめる.suru`. GSI does not give the banchi (lot number), so where Japan Post splits a town by banchi, `doko` answers the `（その他）` row (`-a` shows the others).

## Data sources

- The reverse geocoder of the Geospatial Information Authority of Japan (`https://mreversegeocoder.gsi.go.jp/reverse-geocoder/LonLatToAddress`, no key needed).
- The postal code data of Japan Post (`https://www.post.japanpost.jp/service/search/zipcode/download/utf/zip/utf_ken_all.zip`, UTF-8, one record per line).

## API documentation

The API documentation of the libraries is made from the comments in `住所.suru`, `入力.suru` and `郵便.suru` (the files named by `文書` in `組.suru`): the head comment of each file and the comment right above each public definition, written in English. It is published at https://suru-lang-doko.readthedocs.io/en/latest/.

```sh
kumu 文書                                                            # writes docs/api/住所.md, 入力.md and 郵便.md
pip install -r docs/requirements.txt && sphinx-build docs docs/_build   # HTML in docs/_build
```

`docs/` and `.readthedocs.yaml` were written by `kumu 文書 --雛形`. On every build, Read the Docs downloads kumu 0.13.0, runs `kumu 文書 --出力 docs/api` and then Sphinx, so the generated pages are not committed. The editor hover shows the same descriptions.

## License

MIT ([LICENSE](LICENSE)).
