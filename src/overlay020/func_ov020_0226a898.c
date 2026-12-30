#include "game/ov020_shared.h"

struct SoundEntry;

extern void func_ov020_0226a7bc(Ov020_0226a7bc *menu, int index);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

void func_ov020_0226a898(Ov020_0226a7bc *menu, int index) {
    if (menu->unk40[index] < 0) {
        return;
    }
    func_ov020_0226a7bc(menu, index);
    Sound_PlayEffect(0x3a, -1, 0, 1);
}
