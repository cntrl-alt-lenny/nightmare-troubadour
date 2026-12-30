#include "game/ov020_effect.h"

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 5;
    u16 unk4_5 : 8;
    u16 unk4_13 : 3;
} Ov020EffectView;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c0274(int player, int slot);
extern int Ov020_GetSlotSpellCounterCount(int player, int slot);
extern int func_0202a6c8(int id);

int Ov020_FitsSlotSpellCounterTarget(Ov020Effect *record, int player, int slot) {
    Ov020EffectView *effect = (Ov020EffectView *)record;
    int id = func_ov020_021ca8b8(player, slot)->id;

    if (id == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    if (effect->unk4_5 == func_ov020_021ca8b8(player, slot)->player +
            func_ov020_021ca8b8(player, slot)->index * 2) {
        return 0;
    }
    if (func_ov020_021c0274(player, slot) == 0) {
        return 0;
    }
    return Ov020_GetSlotSpellCounterCount(player, slot) < func_0202a6c8(id);
}
