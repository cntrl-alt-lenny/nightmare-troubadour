#include "../game/ov000_shared.h"
#include "../game/ov000_story.h"

extern void func_ov000_021bf9e0(Portrait *portrait, int person, int arg2);

int func_ov000_021c08ac(Ov000_021c36e8 *entry) {
    func_ov000_021bf9e0(&data_ov000_022740f4[entry->unk4], entry->unk8, 0x200);
    return 1;
}
