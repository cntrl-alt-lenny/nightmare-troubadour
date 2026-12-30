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
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_Card;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

extern UnkState gOv020_Chain;
extern int Ov020_GetCardListArgument(Ov020Effect *effect);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_OpenCardList(int player, int mode, int card, int filter);
extern Unk_Card *Ov020_GetChosenListCard(void);
extern int func_ov020_021d46c0(int player, Unk_Card *card);
extern void Ov020_QueueDeckShuffle(int player);

int func_ov020_02206b30(Ov020Effect *effect) {
    int player = effect->player ^ effect->swapPlayer;

    switch (gOv020_Chain.unk4a0) {
    case 0x80:
        if (Ov020_CountListableCards(player, effect->id, Ov020_GetCardListArgument(effect)) == 0) {
            Ov020_ShowPrompt(player, 0x15);
            return 0;
        }
        Ov020_ShowPrompt(player, 0x33);
        return 0x7e;
    case 0x7e:
        Ov020_OpenCardList(player, 6, effect->id, Ov020_GetCardListArgument(effect));
        return 0x7d;
    case 0x7d:
        func_ov020_021d46c0(player, Ov020_GetChosenListCard());
        return 0x7c;
    case 0x7c:
        Ov020_QueueDeckShuffle(player);
        return 0;
    }
    return 0;
}
