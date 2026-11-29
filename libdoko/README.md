[English](README.md) | [日本語](README_jp.md)

# libdoko: doko from C

libdoko is the [doko](https://github.com/suru-lang/doko) library as a shared library that C (and C++, Python, Go, Rust, or anything that can call C) can call: `libdoko.so` (`.dylib` on macOS, `.dll` on Windows) and the header `doko.h`. It answers the Japanese postal code and address (down to the town, 町字) for a latitude and longitude, as the `doko` command does: it asks the reverse geocoder of the Geospatial Information Authority of Japan (GSI) and looks up the postal code data of Japan Post.

## Getting it

### Prebuilt files

From version 0.2.0, each [release](https://github.com/suru-lang/doko/releases) has `doko-VERSION-PLATFORM.tar.gz` (`.zip` for Windows) for linux-amd64, linux-arm64, macos-arm64 and windows-amd64. Each one has:

| File | What it is |
| --- | --- |
| `bin/doko` | the command (`bin/doko.exe` on Windows) |
| `lib/libdoko.so` | the library (`.dylib` on macOS; on Windows `bin/libdoko.dll` and the import library `lib/libdoko.dll.a`) |
| `include/doko.h` | the header |
| `example.c` | the example below |

They need no Suru and no clang, but they use OpenSSL 3 for HTTPS:

- Linux: built on Ubuntu 22.04; needs glibc 2.35 or later and `libssl3` (most distributions have it).
- macOS: needs OpenSSL 3 from Homebrew (`brew install openssl@3`).
- Windows: the OpenSSL DLLs are in `bin/` and the certificates in `etc/ssl/`; keep the folders together.

### Building it

With [Suru](https://github.com/suru-lang/suru) 0.13.2 or later (and OpenSSL, as for doko):

```sh
cd libdoko
kumu 作る        # makes 出力/libdoko.so and 出力/doko.h
kumu 試験        # runs the examples in libdoko.suru
```

## Using it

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

On Windows (MSYS2 UCRT64 or MinGW), link with `-Llib -ldoko` and put the program next to `libdoko.dll` (in `bin/`). [`例/main.c`](例/main.c) shows every function.

Every call that answers asks GSI over the network. The first one downloads the postal code data (about 18 MB) into the data folder, with a note on standard error; Japan Post updates it at the end of each month, and a note on standard error says so when it is older than 40 days.

## Functions

### doko_address

```c
char *doko_address(double latitude, double longitude, const char *data_dir);
```

The postal code and address of the place, as `doko` prints them without options.

- `latitude`, `longitude`: decimal degrees, positive for north and east.
- `data_dir`: the folder of the postal code data. `""` is the default, `$XDG_DATA_HOME/doko` or `~/.local/share/doko` (`%LOCALAPPDATA%\doko` on Windows), the same folder as the command.
- It returns a new UTF-8 string such as `〒100-0005 東京都千代田区丸の内一丁目`. When the town has two or more postal codes, it returns one line for each, joined with `\n` (no newline at the end), like `doko` does with exit code 2. Free it with `doko_free`. On an error it returns `NULL` (see "Errors").

### doko_json

```c
char *doko_json(double latitude, double longitude, const char *data_dir);
```

The same answer as one JSON object, as `doko --json` prints it:

```json
{"郵便番号":"1000005","都道府県":"東京都","市区町村":"千代田区","町字":"丸の内一丁目","自治体コード":"13101","緯度":35.681236,"経度":139.767125,"規則":3,"候補":[{"郵便番号":"1000005","町域":"丸の内（次のビルを除く）","町域読み":"マルノウチ（ツギノビルヲノゾク）"}]}
```

`郵便番号` is `null` when it is not decided; the candidates are always in `候補`. `規則` is the rule that matched the town (1 to 7, 0 when the postal code data has no rows for the municipality; see "How the town is matched" in the [README](../README.md)). Free it with `doko_free`.

### doko_update

```c
int64_t doko_update(const char *data_dir);
```

Downloads the latest postal code data of Japan Post into the folder (`""` for the default) and returns the number of rows (about 124,000). On an error it returns 0.

### Errors

A call that fails returns `NULL` (or 0) and does not stop the program. `doko_last_error()` then returns the reason, a UTF-8 string that stays valid until the next call on the same thread (it is `NULL` after a call that succeeded). The reason starts with the place in the Suru source, for example `51行目 22文字目: その場所の住所は分かりません(日本の外か海の上です)`. A call fails for:

- a place outside Japan or on the sea,
- a latitude outside -90 to 90 or a longitude outside -180 to 180,
- no connection to GSI or Japan Post (`国土地理院の逆ジオコーダに聞けませんでした(…)`).

### The other functions in doko.h

`doko.h` also has the helpers that every Suru shared library has: `doko_init` (optional; the first call initializes the library), `doko_free`, `doko_last_error`, and `doko_value` handles that these functions do not use. Calls are thread-safe.

## License

MIT, like doko ([LICENSE](../LICENSE)). The answers come from the reverse geocoder of GSI and the postal code data of Japan Post (see "Data sources" in the [README](../README.md)).
