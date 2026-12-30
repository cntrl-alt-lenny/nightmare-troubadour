typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 unk0;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 unk4_0 : 5;
    u16 unk4_5 : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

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
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount data_ov020_0228105c[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_GetSlotSpellCounterCount(int player, int slot);
extern int Ov020_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern int Ov020_CountActiveCards(int id);
extern int Ov020_CanSpecialSummon(int player);
extern int func_ov020_0221e0b8(Ov020Effect *effect);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateSilentMagicianLV4(Ov020Effect *effect) {
    if (effect->unk4_5 != func_ov020_021ca8b8(effect->player, effect->slot)->player +
                              func_ov020_021ca8b8(effect->player, effect->slot)->index * 2) {
        return 0;
    }
    if (effect->event == 0x19) {
        return Ov020_GetSlotSpellCounterCount(effect->player, effect->slot) < 5;
    }
    if (Ov020_SlotHasCurrentTurnEffect(effect->player, effect->slot, effect->unk0) == 0) {
        return 0;
    }
    if (Ov020_GetSlotSpellCounterCount(effect->player, effect->slot) < 5) {
        return 0;
    }
    if (Ov020_CountActiveCards(0x1332) != 0) {
        return 0;
    }
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (data_ov020_0228105c[effect->player & 1].unk0 == 0 &&
        Ov020_CountListableCards(effect->player, effect->unk0, func_ov020_0221e0b8(effect)) == 0) {
        return 0;
    }
    return 1;
}
