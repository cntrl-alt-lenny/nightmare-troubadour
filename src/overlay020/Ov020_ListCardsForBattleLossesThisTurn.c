#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 4;
    u32 unk0_17 : 1;
    u32 unk0_18 : 2;
    u32 unk0_20 : 1;
    u32 unk0_21 : 11;
} UnkCard;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
    u8 pad18[0x3fc];
    UnkCard unk414[1];
    u8 pad418[0x3b4];
} UnkPlayer;

extern Ov020PlayerCount data_ov020_02281060[];
extern UnkPlayer data_ov020_0228104c[];

extern int Card_IsMonster(int id);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForBattleLossesThisTurn(int player) {
    u32 i = 0;

    if (data_ov020_02281060[player & 1].count > i) {
        do {
            if (Card_IsMonster(data_ov020_0228104c[player & 1].unk414[i].id) != 0 &&
                data_ov020_0228104c[player & 1].unk414[i].unk0_17 &&
                !data_ov020_0228104c[player & 1].unk414[i].unk0_20) {
                func_ov020_022222b8(player, 14, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unk14);
    }
}
