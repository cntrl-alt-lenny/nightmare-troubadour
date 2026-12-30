#include "../game/dialog_text.h"
#include "../game/card_data.h"

char *DialogText_Get(int index) {
    CardFiles *files = gCardData;

    return files->dialog + files->dialogOffsets[index];
}
