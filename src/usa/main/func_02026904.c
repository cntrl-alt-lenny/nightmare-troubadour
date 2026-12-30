#include "../game/main_shared.h"

char *func_02026904(int index) {
    UnkStruct_021ab294 *files = data_021a99d4;

    return files->unk4 + files->offsets[index * 2];
}
