#include "../game/dialog_text.h"
#include "../game/ov020_dialog_text.h"
#include <runtime/string.h>

void Ov020_AppendDialogText(char *destination, unsigned int text) {
    const char *source = (const char *)text;

    if (!(text & DIALOG_ADDRESS_MASK)) {
        source = DialogText_Get(text);
    }
    strcat(destination, source);
}
