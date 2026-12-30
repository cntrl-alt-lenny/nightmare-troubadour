#include "../game/ov020_dialog_text.h"

void Ov020_AppendDialogNumber(char *destination, int value) {
    char digits[16];
    int first = 16;
    digits[--first] = 0;
    do {
        digits[--first] = '0' + value % 10;
        value /= 10;
    } while (value != 0);
    Ov020_AppendDialogText(destination, (unsigned int)&digits[first]);
}
