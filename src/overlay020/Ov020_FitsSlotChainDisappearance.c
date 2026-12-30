#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 pad4[2];
    u16 unk8;
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

extern Ov020_02280274 data_ov020_02280274;
extern Ov020_02280764 data_ov020_02280764[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c0274(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int func_ov020_021bcb5c(int player, int slot, int sourcePlayer, int sourceSlot);

int Ov020_FitsSlotChainDisappearance(Ov020EffectView *effect, int player, int slot) {
    u32 i;

    if (func_ov020_021ca8b8(player, slot)->id == 0) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    if (func_ov020_021c0274(player, slot) == 0) {
        return 0;
    }
    if (Ov020_GetSlotAttack(player, slot) > 1000) {
        return 0;
    }
    if (effect->unk8 == 0) {
        for (i = 0; i < data_ov020_02280274.unk4C8; i++) {
            switch (data_ov020_02280274.unk4D0[i]) {
            case 6:
            case 7:
            case 8:
                if (player == data_ov020_02280764[i].player && slot == data_ov020_02280764[i].slot) {
                    return 1;
                }
                break;
            }
        }
    } else {
        return func_ov020_021bcb5c(player, slot, effect->player, effect->slot) != 0;
    }
    return 0;
}
