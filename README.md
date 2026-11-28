[English](README.md) | [日本語](README_jp.md)

# doko

Where am I? A command, written in the Japanese programming language [Suru](https://github.com/suru-lang/suru), that answers the Japanese address and postal code for GPS coordinates. It is also a library, `「住所」`, that other Suru programs can read.

It is being built in stages (plan: [#1](https://github.com/suru-lang/doko/issues/1)). This version asks the reverse geocoder of the Geospatial Information Authority of Japan (GSI) for the municipality code and the town (chōme), and looks up the prefecture and municipality names in the postal code data of Japan Post. The postal code itself comes in the next stage.

## Building

With [kumu](https://github.com/suru-lang/suru/blob/main/README.md) (Suru 0.13.0 or later, and OpenSSL for HTTPS):

```sh
kumu 作る      # in a clone of this repository: makes 出力/doko
kumu 試験      # runs the tests (no network needed)
```

## Usage

```sh
doko 35.681236 139.767125      # 13101 東京都千代田区丸の内一丁目
doko 35.681236,139.767125      # the form copied from a map app works too
doko --更新                     # download the latest Japan Post data
```

| Option | Meaning |
|---|---|
| `--更新`, `--update` | Download the latest postal code data of Japan Post (with coordinates: before answering) |
| `--データ`, `--data` folder | The folder for the postal code data (default `$XDG_DATA_HOME/doko`, or `~/.local/share/doko`; `%LOCALAPPDATA%\doko` on Windows) |
| `-h`, `--help`, `--使い方` | Print the usage |
| `-V`, `--version`, `--版` | Print the version |

Latitude and longitude are decimal degrees, positive for north and east. The postal code data (about 18 MB) is downloaded the first time it is needed, with a note on standard error. Japan Post updates it at the end of each month, so when it is older than 40 days `doko` says so on standard error (and still answers). Opening the zip needs `unzip`, or `tar` (bsdtar on macOS and Windows 10 or later). The exit code is 0 on success, and 1 for an unknown option, coordinates that cannot be read, no connection, or a place outside Japan or on the sea.

## Data sources

- The reverse geocoder of the Geospatial Information Authority of Japan (`https://mreversegeocoder.gsi.go.jp/reverse-geocoder/LonLatToAddress`, no key needed).
- The postal code data of Japan Post (`https://www.post.japanpost.jp/service/search/zipcode/download/utf/zip/utf_ken_all.zip`, UTF-8, one record per line).

## License

MIT ([LICENSE](LICENSE)).
