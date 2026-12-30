#include "game/ov020_effect.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 18;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern u32 Ov020_MoveSlotsByEffect(Ov020Effect *effect, u32 mask, int kind, int flags);

int func_ov020_021d7714(Ov020Effect *effect, int player, int slot) {
    u32 mask = 1 << (slot + player * 16);
    int owner = func_ov020_021ca8b8(player, slot)->unk0_13;
    int flags = (owner == player) ? 0x20000 : 0;

    return (mask & Ov020_MoveSlotsByEffect(effect, mask, 0xd, flags)) != 0;
}
