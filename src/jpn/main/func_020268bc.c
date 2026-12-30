#include "../game/main_shared.h"

char *func_020268bc(int index) {
    UnkStruct_021ab294 *files = data_021a98d4;

    return files->unk4 + files->offsets[index * 2];
}
