typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 2;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4[2];
    int unkC;
    u16 counter;
    u16 unk12;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    u8 pad0[8];
    int chosen;
    u32 count;
} Ov020CardList;

extern UnkState data_ov020_02280274;
extern Ov020CardList gOv020_CardList;

extern int Ov020_FindFreeSpellZone(int player);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int func_ov020_021b9d8c(int index);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern int func_ov020_021b9e3c(void);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void func_ov020_021d3e44(int player, int slot, int value);
extern void func_ov020_021d4654(int sourcePlayer, int area, int copy, int targetPlayer, int slot, int faceUp,
                                int battlePosition);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void Ov020_QueueShowCardEffect(int player, int cardId);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);
extern int func_ov020_021dba28(int player, u16 card, int slot);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveDestinyBoard(Ov020Effect *effect) {
    int player = effect->player;
    int slot = effect->slot;
    int freeSlot = Ov020_FindFreeSpellZone(player);
    int placed = func_ov020_021ca8b8(player, slot)->counter;
    int messageId;
    int copy;
    u32 i;
    int inHand;
    int inDeck;
    Ov020CardWord *card;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->card.copyLow +
                            func_ov020_021ca8b8(effect->player, effect->slot)->card.copyHigh * 2) {
        return 0;
    }
    if (effect->category == 0) {
        Ov020_QueueCommand((effect->player ? 0x8000 : 0) | 0x5d, 0, effect->slot, 0);
        return 0;
    }
    switch (placed) {
    case 0:
        messageId = 0x1497;
        break;
    case 1:
        messageId = 0x1498;
        break;
    case 2:
        messageId = 0x1499;
        break;
    case 3:
        messageId = 0x149a;
        break;
    default:
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, messageId) == 0) {
            return 0;
        }
        inHand = 0;
        inDeck = 0;
        for (i = 0; i < gOv020_CardList.count; i++) {
            if (func_ov020_021b9d8c(i) == 0xb) {
                inHand = 1;
            } else {
                inDeck = 1;
            }
        }
        if (inHand && inDeck) {
            func_ov020_021b8a00(player, 0xf6);
            return 0x7f;
        }
        gOv020_CardList.chosen = 0;
        return 0x7e;
    case 0x7f:
        func_ov020_021b9ef0(effect->player, 6, effect->id, messageId);
        return 0x7e;
    case 0x7e:
        switch (func_ov020_021b9e3c()) {
        case 0xb:
            return 0x7d;
        case 0xd:
            return 0x7c;
        default:
            return 0;
        }
    case 0x7d:
        card = Ov020_GetChosenListCard();
        copy = card->copyLow + Ov020_GetChosenListCard()->copyHigh * 2;
        func_ov020_021d3e44(player, slot, placed + 1);
        func_ov020_021d4654(player, 0xb, copy, player, freeSlot, 1, 0);
        Ov020_QueueCommand((player ? 0x8000 : 0) | 0x5d, placed + 1, freeSlot, 0);
        if (Ov020_SlotHasEffectValue(player, 0xb, 0x1379, copy)) {
            Ov020_QueueShowCardEffect(player, 0x1379);
            Ov020_DealEffectDamage(effect, player, 2000);
        }
        return 0;
    case 0x7c:
        func_ov020_021d3e44(player, slot, placed + 1);
        func_ov020_021dba28(player, messageId, freeSlot);
        Ov020_QueueCommand((player ? 0x8000 : 0) | 0x5d, placed + 1, freeSlot, 0);
        Ov020_QueueDeckShuffle(player);
        return 0;
    }
    return 0;
}
