#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern u32 Card_GetType(int id);

int Ov020_FitsSlotSpellOrSetDestruction(Ov020Effect *record, int player, int slot) {
    Ov020EffectView *effect = (Ov020EffectView *)record;
    u16 id = func_ov020_021ca8b8(player, slot)->id;

    if (id == 0) {
        return 0;
    }
    if (slot < 5 || slot > 10) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC != 0) {
        if (Card_GetType(id) == 0x17) {
            return 0;
        }
    }
    if (effect->copy == func_ov020_021ca8b8(player, slot)->player + func_ov020_021ca8b8(player, slot)->index * 2) {
        return 0;
    }
    return 1;
}
