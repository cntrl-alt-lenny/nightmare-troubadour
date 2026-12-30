#include "../game/format_text.h"

int Os_FormatText(char *out, const char *format, char *args) {
    return Os_FormatTextToBuffer(out, 0x7fffffff, format, args);
}
