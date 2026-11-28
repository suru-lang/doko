# The C library

`libdoko/` in the repository makes the doko library into a shared library that C, C++, Python, Go, Rust and so on can call: `libdoko.so` (`.dylib` on macOS, `.dll` on Windows) and `doko.h`. Prebuilt files for Linux, macOS and Windows are attached to each [release](https://github.com/suru-lang/doko/releases) from 0.2.0.

```c
/* The postal code and address of the place, as `doko` prints them ("" = the default data folder).
   Free the result with doko_free. */
char *doko_address(double latitude, double longitude, const char *data_dir);

/* The same answer as one JSON object, as `doko --json` prints it. */
char *doko_json(double latitude, double longitude, const char *data_dir);

/* Downloads the latest postal code data of Japan Post; the number of rows. */
int64_t doko_update(const char *data_dir);
```

```c
char *s = doko_address(35.681236, 139.767125, "");  /* 〒100-0005 東京都千代田区丸の内一丁目 */
doko_free(s);
```

On an error a call returns `NULL` (or 0) and `doko_last_error()` has the reason. The full manual, with how to build and link, is [libdoko/README.md](https://github.com/suru-lang/doko/blob/main/libdoko/README.md) ([日本語](https://github.com/suru-lang/doko/blob/main/libdoko/README_jp.md)).
