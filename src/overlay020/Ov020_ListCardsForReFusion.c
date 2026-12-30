#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
    u8 pad18[0x414 - 0x18];
    UnkCard unk414[0xee];
} UnkPlayer;

extern Ov020PlayerCount data_ov020_02281060[];
extern UnkPlayer data_ov020_0228104c[];

extern int Card_IsRitualMonster(int id);
extern int func_ov020_021c5168(int player, int owner, int idx);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForReFusion(int player) {
    u32 i = 0;

    if (data_ov020_02281060[player & 1].count > i) {
        do {
            if (Card_IsRitualMonster(data_ov020_0228104c[player & 1].unk414[i].id) != 0 &&
                    func_ov020_021c5168(player, player, i) != 0) {
                func_ov020_022222b8(player, 14, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unk14);
    }
}
