#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x10];
    u32 unk10;
    u8 pad14[0x298 - 0x14];
    UnkCard unk298[0x14d];
} UnkPlayer;

extern Ov020PlayerCount data_ov020_0228105c[];
extern UnkPlayer data_ov020_0228104c[];

extern int Card_IsMonster(int id);
extern u32 Card_GetLevel(int id);
extern int func_0202ab44(int card);
extern int func_0202af8c(int card);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForSerpentinePrincess(int player) {
    u32 i = 0;

    if (data_ov020_0228105c[player & 1].count > i) {
        do {
            UnkCard *card = &data_ov020_0228104c[player & 1].unk298[i];
            int id = card->id;

            if (Card_IsMonster(id) != 0 && (int)Card_GetLevel(id) <= 3 &&
                    func_0202ab44(id) != 0 && func_0202af8c(id) == 0 &&
                    Ov020_SlotHasEffectValue(player, 11, 0x12a1,
                            card->player + card->index * 2) == 0) {
                func_ov020_022222b8(player, 13, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unk10);
    }
}
