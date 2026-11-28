[English](README.md) | [日本語](README_jp.md)

# doko

Where am I? A command, written in the Japanese programming language [Suru](https://github.com/suru-lang/suru), that answers the Japanese address and postal code for GPS coordinates. It is also a library, `「住所」`, that other Suru programs can read.

It is being built in stages (plan: [#1](https://github.com/suru-lang/doko/issues/1)). This version asks the reverse geocoder of the Geospatial Information Authority of Japan (GSI) and answers the municipality code and the town (chōme). The postal code from the Japan Post data comes in the next stages.

## Building

With [kumu](https://github.com/suru-lang/suru/blob/main/README.md) (Suru 0.13.0 or later, and OpenSSL for HTTPS):

```sh
kumu 作る      # in a clone of this repository: makes 出力/doko
kumu 試験      # runs the tests (no network needed)
```

## Usage

```sh
doko 35.681236 139.767125      # 13101 丸の内一丁目
doko 35.681236,139.767125      # the form copied from a map app works too
```

| Option | Meaning |
|---|---|
| `-h`, `--help`, `--使い方` | Print the usage |
| `-V`, `--version`, `--版` | Print the version |

Latitude and longitude are decimal degrees, positive for north and east. The exit code is 0 on success, and 1 for an unknown option, coordinates that cannot be read, no connection, or a place outside Japan or on the sea.

## Data sources

- The reverse geocoder of the Geospatial Information Authority of Japan (`https://mreversegeocoder.gsi.go.jp/reverse-geocoder/LonLatToAddress`, no key needed).

## License

MIT ([LICENSE](LICENSE)).
