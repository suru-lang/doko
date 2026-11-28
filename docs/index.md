# doko

Where am I? A command, written in [Suru](https://github.com/suru-lang/suru), that answers the Japanese address and postal code for GPS coordinates, and the libraries it is built on: `「doko/住所」` (coordinates to the address and postal code, with the reverse geocoder of GSI and the postal code data of Japan Post), `「doko/入力」` (NMEA sentences and GPX files) and `「doko/郵便」` (the Japan Post data).

```sh
doko 35.681236 139.767125            # 〒100-0005 東京都千代田区丸の内一丁目
doko "35°40'52.4\"N" "139°46'1.6\"E"
gpspipe -r | doko -                  # NMEA sentences from a GPS receiver
doko walk.gpx
```

The usage of the command is in the [README](https://github.com/suru-lang/doko/blob/main/README.md).

```{toctree}
:maxdepth: 1
:caption: C

c
```

```{toctree}
:maxdepth: 2
:caption: API
:glob:

api/**
```
