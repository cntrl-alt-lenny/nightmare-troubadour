typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 sendToGrave : 1;
    u16 unk4_4 : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

extern UnkState gOv020_Chain;
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int func_ov020_0222b798(Ov020Effect *effect, Ov020Effect *previous);
extern int Ov020_ReturnSlotToDeck(Ov020Effect *effect, int player, int slot);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_SetChosenListIndex(int index);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int arg2, u32 arg3);

int Ov020_ResolveReturnSelfAndSummonFirstChoice(Ov020Effect *effect, Ov020Effect *previous) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.index * 2 +
                Ov020_GetSlot(effect->player, effect->slot)->card.player) {
            return 0;
        }
        if (func_ov020_0222b798(effect, previous) == 0) {
            return 0;
        }
        Ov020_ReturnSlotToDeck(effect, effect->player, effect->slot);
        return 0x7f;
    case 0x7f:
        Ov020_CountListableCards(effect->player, effect->id, 0);
        Ov020_SetChosenListIndex(0);
        Ov020_StartSpecialSummonAskPosition(effect->player, Ov020_GetChosenListCard(), 1, 0);
        return 0;
    }
    return 0;
}
