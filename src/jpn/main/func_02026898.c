#include "../game/main_shared.h"

char *func_02026898(int index) {
    UnkStruct_021ab294 *files = data_021a98d4;

    return files->unk8 + files->pairs[index].second;
}
