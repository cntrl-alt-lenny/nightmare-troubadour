typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 unk4_0 : 2;
    u16 unk4_2 : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x298];
    UnkCard unk298[(0x7cc - 0x298) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

extern UnkState gOv020_Chain;
extern UnkPlayer gOv020_Duel[];
extern int Ov020_CountInDeck(int player, int cardId);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_FindInDeckByName(int player, int cardId);
extern void Ov020_StartSpecialSummonAskPosition(int player, UnkCard *card, int arg2, u32 arg3);
extern void Ov020_QueueDeckShuffle(int player);

int func_ov020_02205574(Ov020Effect *effect) {
    int player = effect->player ^ effect->swapPlayer;
    int cardId = effect->id;
    int index;

    if (cardId == 0x1232) {
        cardId = 0x1117;
    }
    if (effect->unk4_2 != 0) {
        return 0;
    }
    switch (gOv020_Chain.unk4a0) {
    case 0x80:
        if (Ov020_CountInDeck(player, (u16)cardId) == 0) {
            return 0;
        }
        if (Ov020_CanSpecialSummon(player) == 0) {
            return 0;
        }
        if (Ov020_CountFreeMonsterZones(player) != 0) {
            return 0x7f;
        }
        return 0;
    case 0x7f:
        index = Ov020_FindInDeckByName(effect->player, cardId);
        Ov020_StartSpecialSummonAskPosition(player, &gOv020_Duel[effect->player & 1].unk298[index], 1, 1);
        return 0x7e;
    case 0x7e:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
