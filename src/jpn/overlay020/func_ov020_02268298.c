#include "../game/scene2d.h"
#include "../game/ov020_shared.h"

extern struct SoundEntry *func_0202d528(int sound, int slot, int value, int flags);

extern void func_ov020_022681bc(Ov020_022834ac *menu, int index);

void func_ov020_02268298(Ov020_022834ac *menu, int index) {
    if (menu->unk40[index] < 0) {
        return;
    }
    func_ov020_022681bc(menu, index);
    func_0202d528(0x3a, -1, 0, 1);
}
