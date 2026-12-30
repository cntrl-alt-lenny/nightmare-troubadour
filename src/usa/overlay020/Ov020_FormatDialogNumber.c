#include "../game/dialog_text.h"
#include "../game/ov020_dialog_text.h"

void Ov020_FormatDialogNumber(char *destination, const char *format, int value) {
    *destination = 0;
    if (((unsigned int)format & DIALOG_ADDRESS_MASK) == 0) {
        format = DialogText_Get((int)format);
    }
    while (*format != 0) {
        if (*format == '%' && format[1] == 'd') {
            *destination = 0;
            Ov020_AppendDialogNumber(destination, value);
            Ov020_AppendDialogText(destination, (unsigned int)(format + 2));
            return;
        }
        *destination++= *format++;
    }
    *destination = 0;
}
