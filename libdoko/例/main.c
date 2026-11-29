/* Calling libdoko from C / C から libdoko を呼ぶ例
 *
 *   cd libdoko && kumu 作る          (出力/libdoko.so and 出力/doko.h)
 *   cc 例/main.c -I出力 -L出力 -ldoko -Wl,-rpath,"$PWD/出力" -o 出力/例 && 出力/例
 *
 * It asks the reverse geocoder of GSI, so it needs the network. The first call downloads
 * the postal code data of Japan Post (about 18 MB) into the default folder.
 * 国土地理院に聞くのでネットが要ります。最初の呼び出しで日本郵便のデータ(約 18 MB)を既定のフォルダに取ってきます。
 */
#include <inttypes.h>
#include <stdio.h>

#include "doko.h"

int main(void) {
    /* The address of a latitude and longitude ("" = the default data folder) */
    char *s = doko_address(35.681236, 139.767125, "");
    if (s == NULL) {
        printf("error: %s\n", doko_last_error());
        return 1;
    }
    printf("%s\n", s); /* 〒100-0005 東京都千代田区丸の内一丁目 */
    doko_free(s);      /* the caller frees returned strings / 返った文字列は呼んだ側が解放する */

    /* Two or more candidates come one per line / 候補が2つ以上なら1行に1つ */
    s = doko_address(33.596547, 132.470806, "");
    printf("%s\n", s);
    doko_free(s);

    /* The same answer as JSON / 同じ答えを JSON で */
    s = doko_json(43.0618, 141.3545, "");
    printf("%s\n", s); /* {"郵便番号":"0600001","都道府県":"北海道",…} */
    doko_free(s);

    /* On an error the call returns NULL (or 0) and doko_last_error() has the reason */
    s = doko_address(30.0, 150.0, ""); /* on the sea / 海の上 */
    if (s == NULL) printf("error: %s\n", doko_last_error());
    s = doko_address(91.0, 0.0, "");
    if (s == NULL) printf("error: %s\n", doko_last_error());
    return 0;
}
