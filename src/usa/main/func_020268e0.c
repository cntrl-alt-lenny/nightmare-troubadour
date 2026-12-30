#include "../game/main_shared.h"

char *func_020268e0(int index) {
    UnkStruct_021ab294 *files = data_021a99d4;

    return files->unk8 + files->pairs[index].second;
}
