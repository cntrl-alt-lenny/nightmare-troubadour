typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    UnkCard card;
    u32 pad4[2];
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_FindFreeMonsterZoneUncapped(int player);
extern int Ov020_CanSpecialSummon(int player);
extern void Ov020_StartSpecialSummonAskPosition(int player, UnkCard *card, int arg2, u32 arg3);

int func_ov020_0220afb8(Ov020Effect *effect) {
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.unk0_13 +
                            Ov020_GetSlot(effect->player, effect->slot)->card.unk0_22 * 2) {
        return 0;
    }
    if (Ov020_FindFreeMonsterZoneUncapped(effect->player) < 0) {
        return 0;
    }
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    Ov020_StartSpecialSummonAskPosition(effect->player, &Ov020_GetSlot(effect->player, effect->slot)->card, 1, 1);
    return 0;
}
