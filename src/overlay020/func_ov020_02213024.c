#include "game/ov020_card_word.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef union {
    u32 raw;
    struct {
        u32 id : 13;
        u32 unk0_13 : 1;
        u32 unk0_14 : 8;
        u32 unk0_22 : 7;
        u32 unk0_29 : 3;
    } bits;
} UnkCard;

typedef struct {
    UnkCard card;
    u32 pad4[2];
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_FindFreeMonsterZoneUncapped(int player);
extern int Ov020_CanSpecialSummon(int player);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int unk2, int unk3, u32 unk4);

int func_ov020_02213024(Ov020Effect *effect) {
    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->card.bits.unk0_13 +
                            func_ov020_021ca8b8(effect->player, effect->slot)->card.bits.unk0_22 * 2) {
        return 0;
    }
    if (Ov020_FindFreeMonsterZoneUncapped(effect->player) < 0) {
        return 0;
    }
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    func_ov020_02241118(effect->player, (Ov020CardWord *)(&func_ov020_021ca8b8(effect->player, effect->slot)->card.raw), 1, 1, 1);
    return 0;
}
