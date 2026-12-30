typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

extern UnkState gOv020_Chain;

extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_GetCardListArgument(Ov020Effect *effect);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_OpenCardList(int player, int mode, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int arg2, u32 arg3);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveSummonFilteredDeckChoice(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountListableCards(effect->player, effect->id, Ov020_GetCardListArgument(effect)) == 0) {
            Ov020_ShowPrompt(effect->player, 0xd);
            return 0;
        }
        Ov020_ShowPrompt(effect->player, 0x30);
        return 0x7f;
    case 0x7f:
        Ov020_OpenCardList(effect->player, 6, effect->id, Ov020_GetCardListArgument(effect));
        return 0x7e;
    case 0x7e:
        Ov020_StartSpecialSummonAskPosition(effect->player, Ov020_GetChosenListCard(), 1, 0);
        return 0x7d;
    case 0x7d:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
