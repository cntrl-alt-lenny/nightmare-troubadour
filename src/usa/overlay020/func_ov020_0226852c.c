#include "../game/scene2d.h"
#include "../game/ov020_shared.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

extern void func_ov020_02268450(Ov020_022834ac *menu, int index);

void func_ov020_0226852c(Ov020_022834ac *menu, int index) {
    if (menu->unk40[index] < 0) {
        return;
    }
    func_ov020_02268450(menu, index);
    func_0202d568(0x3a, -1, 0, 1);
}
