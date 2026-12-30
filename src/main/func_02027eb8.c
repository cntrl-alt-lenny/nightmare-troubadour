#include "game/card_data.h"
#include "game/memory_clear.h"

void func_02027eb8(CardFiles *files) {
    gCardData = files;
    MI_CpuClear32(files, sizeof(*files));
}
