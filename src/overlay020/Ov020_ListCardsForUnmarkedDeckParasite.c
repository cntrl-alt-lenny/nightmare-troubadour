#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x10];
    u32 unk10;
    u8 pad14[0x284];
    UnkCard unk298[0x14d];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern Ov020PlayerCount data_ov020_0228105c[];

extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForUnmarkedDeckParasite(int player) {
    u32 i = 0;

    if (data_ov020_0228105c[player & 1].count > i) {
        do {
            if (data_ov020_0228104c[player & 1].unk298[i].id == 0x12a1 &&
                !Ov020_SlotHasEffectValue(player, 11, 0x12a1,
                                          data_ov020_0228104c[player & 1].unk298[i].unk0_13 +
                                              data_ov020_0228104c[player & 1].unk298[i].unk0_22 * 2)) {
                func_ov020_022222b8(player, 13, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unk10);
    }
}
