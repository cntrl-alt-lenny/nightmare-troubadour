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
    u32 unk0_13 : 19;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

extern UnkState gOv020_Chain;
extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_GetCardListArgument(Ov020Effect *effect);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_OpenCardList(int player, int mode, int card, int filter);
extern int Ov020_FindFreeMonsterZone(int player);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int arg2, u32 arg3);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void Ov020_RequestShowOtherDeck(int player);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveSummonNamedListChoice(Ov020Effect *effect, Ov020Effect *context) {
    int player = effect->player ^ effect->swapPlayer;
    int summonFlags;

    switch (gOv020_Chain.unk4a0) {
    case 0x80:
        if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
            return 0;
        }
        if (Ov020_CountListableCards(player, effect->id, Ov020_GetCardListArgument(effect)) == 0) {
            Ov020_ShowPrompt(effect->player, 0x122);
            return 0x7d;
        }
        Ov020_ShowPrompt(effect->player, 0x11d);
        return 0x7f;
    case 0x7f:
        Ov020_OpenCardList(player, 6, effect->id, Ov020_GetCardListArgument(effect));
        return 0x7e;
    case 0x7e:
        gOv020_Chain.unk4a4 = Ov020_FindFreeMonsterZone(player);
        summonFlags = 0;
        switch (effect->id) {
        case 0x10e4:
            if (Ov020_GetChosenListCard()->id == 0xfe5) {
                summonFlags = 1;
            }
            break;
        case 0x1642:
        case 0x167d:
        case 0x1817:
            summonFlags = 1;
            break;
        }
        Ov020_StartSpecialSummonAskPosition(player, Ov020_GetChosenListCard(), 1, (u16)summonFlags | (effect->id << 16));
        return 0x78;
    case 0x7d:
        Ov020_QueueSetHandOpen(effect->player, 1);
        return 0x7c;
    case 0x7c:
        Ov020_RequestShowOtherDeck(1 - effect->player);
        return 0x7b;
    case 0x7b:
        Ov020_QueueSetHandOpen(effect->player, 0);
        return 0x78;
    case 0x78:
        Ov020_QueueDeckShuffle(player);
        return 0;
    }
    return 0;
}
