#include "game/scene2d.h"
#include "game/ov020_shared.h"

extern void func_ov020_0226a7bc(Ov020_022834ac *menu, int index);

void func_ov020_0226a898(Ov020_022834ac *menu, int index) {
    if (menu->unk40[index] < 0) {
        return;
    }
    func_ov020_0226a7bc(menu, index);
    Sound_PlayEffect(0x3a, -1, 0, 1);
}
