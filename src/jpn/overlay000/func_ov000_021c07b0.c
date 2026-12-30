#include "../game/ov000_shared.h"
#include "../game/ov000_story.h"

extern void func_ov000_021bf8e4(Portrait *portrait, int person, int arg2);

int func_ov000_021c07b0(Ov000_021c36e8 *entry) {
    func_ov000_021bf8e4(&data_ov000_02271f14[entry->unk4], entry->unk8, 0x200);
    return 1;
}
