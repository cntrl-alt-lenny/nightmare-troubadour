#include "game/main_shared.h"

char *func_02026aac(int index) {
    UnkStruct_021ab294 *files = data_021ab294;

    return files->unk4 + files->offsets[index * 2];
}
