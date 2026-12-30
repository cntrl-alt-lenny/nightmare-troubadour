#include "game/ov020_effect.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 18;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
/* Empty parameter list: the function takes (player, slot), but this caller also passes the effect's id. */
extern int func_ov020_021c05c8(int player, int slot, int unused);

int Ov020_FitsSlotOwnersSeal(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unk0 == 0) {
        return 0;
    }
    if (player == func_ov020_021ca8b8(player, slot)->unk0_13) {
        return 0;
    }
    if (func_ov020_021c05c8(player, slot, effect->id) == 0) {
        return 0;
    }
    return Ov020_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
