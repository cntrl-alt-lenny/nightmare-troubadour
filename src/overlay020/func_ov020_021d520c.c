typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_Card;

extern Unk_Card *Ov020_GetCardWord(int player, int loc, int idx);
extern void func_ov020_021d52a4(int player, int handIndex, Unk_Card *card, int opposing);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void Ov020_QueueShowCardEffect(int player, int cardId);
extern void Ov020_QueueLoseLifePointsByEffect(int player, int amount, int byOpponent, u16 cardId);

void func_ov020_021d520c(int player, int handIndex) {
    Unk_Card *card;

    if (handIndex < 0) {
        return;
    }
    card = Ov020_GetCardWord(player, 0xb, handIndex);
    func_ov020_021d52a4(player, handIndex, card, 0);
    if (Ov020_SlotHasEffectValue(player, 0xb, 0x1379, card->player + (card->index << 1)) != 0) {
        Ov020_QueueShowCardEffect(player, 0x1379);
        Ov020_QueueLoseLifePointsByEffect(player, 2000, 0, 0x1379);
    }
}
