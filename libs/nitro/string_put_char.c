#include "game/format_text.h"

/* Adds a character if there is room for it. The cursor moves on in any case, so that it gives
 * the length of the whole text. */
void string_put_char(TextSink *out, char c) {
    if (out->room != 0) {
        *out->cursor = c;
        out->room--;
    }
    out->cursor++;
}
