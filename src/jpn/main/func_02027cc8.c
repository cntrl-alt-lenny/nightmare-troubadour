#include <nitro/mi.h>
#include "../game/card_data.h"

void func_02027cc8(CardFiles *files) {
    gCardData = files;
    MI_CpuClear32(files, sizeof(*files));
}
