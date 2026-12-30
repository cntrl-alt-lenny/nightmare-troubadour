#include "game/ov000_shared.h"
#include "game/ov000_story.h"

extern void func_ov000_021c1a74(Portrait *portrait, int person, int arg2);

int func_ov000_021c2940(Ov000_021c36e8 *entry) {
    func_ov000_021c1a74(&data_ov000_0225d094[entry->unk4], entry->unk8, 0x200);
    return 1;
}
