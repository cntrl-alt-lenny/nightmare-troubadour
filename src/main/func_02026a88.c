#include "game/main_shared.h"

char *func_02026a88(int index) {
    UnkStruct_021ab294 *files = data_021ab294;

    return files->unk8 + files->pairs[index].second;
}
