#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 5;
    u32 unk0_18 : 1;
    u32 unk0_19 : 1;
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

extern u32 Card_GetType(int id);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForFlaggedGraveSpells(int player) {
    u32 i = 0;

    if (data_ov020_02281060[player & 1].count > i) {
        do {
            if (Card_GetType(data_ov020_0228104c[player & 1].unk414[i].id) == 0x16 &&
                data_ov020_0228104c[player & 1].unk414[i].unk0_18 &&
                !data_ov020_0228104c[player & 1].unk414[i].unk0_20) {
                func_ov020_022222b8(player, 14, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unk14);
    }
}
