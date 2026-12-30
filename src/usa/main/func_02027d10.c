#include <nitro/mi.h>
#include "../game/card_data.h"

void func_02027d10(CardFiles *files) {
    gCardData = files;
    MI_CpuClear32(files, sizeof(*files));
}
