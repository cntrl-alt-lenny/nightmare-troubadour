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
extern int func_ov020_021c0274(int player, int slot);

int Ov020_FitsSlotOwnMonsterByOwnerOrLink(Ov020Effect *effect, int player, int slot) {
    u16 id = func_ov020_021ca8b8(player, slot)->unk0;

    if (func_ov020_021c0274(player, slot) == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (player != effect->player) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    return effect->player == func_ov020_021ca8b8(player, slot)->unk0_13 ? 1 : 0;
}
