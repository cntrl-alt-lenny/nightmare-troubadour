#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Ov020_02280274 data_ov020_02280274;
extern Ov020_02280764 data_ov020_02280764[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c0274(int player, int slot);

int Ov020_FitsSlotShadowOfEyes(Ov020EffectView *effect, int player, int slot) {
    u16 id = func_ov020_021ca8b8(player, slot)->id;
    u32 i;

    if (id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC != 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unk8 == 0) {
        return 0;
    }
    if (func_ov020_021c0274(player, slot) == 0) {
        return 0;
    }
    for (i = 0; i < data_ov020_02280274.unk4C8; i++) {
        if (data_ov020_02280274.unk4D0[i] == 8 || data_ov020_02280274.unk4D0[i] == 9) {
            if (player == data_ov020_02280764[i].player && slot == data_ov020_02280764[i].slot &&
                !data_ov020_02280764[i].unk0_14 && data_ov020_02280764[i].unk0_13) {
                return 1;
            }
        }
    }
    return 0;
}
