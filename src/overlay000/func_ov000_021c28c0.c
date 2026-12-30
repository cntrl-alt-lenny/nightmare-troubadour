#include "game/ov000_shared.h"
#include "game/ov000_story.h"

extern int Ov000_IsPortraitMoving(Portrait *portrait);

int func_ov000_021c28c0(Ov000_021c36e8 *entry) {
    return Ov000_IsPortraitMoving(&data_ov000_0225d094[entry->unk4]) == 0;
}
