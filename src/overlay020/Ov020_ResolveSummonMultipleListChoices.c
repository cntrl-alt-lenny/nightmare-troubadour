typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4;
    u16 unk6;
    u16 targets[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

extern UnkState gOv020_Chain;
extern int Ov020_CanActivateSpecialSummonFromList(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_OpenCardList(int player, int mode, int card, int filter);
extern void Ov020_BeginEventGroup(void);
extern UnkCard *Ov020_GetListCardByOrder(int index);
extern void Ov020_StartSpecialSummonAskPosition(int player, UnkCard *card, int arg2, u32 arg3);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveSummonMultipleListChoices(Ov020Effect *effect, Ov020Effect *previous) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CanActivateSpecialSummonFromList(effect, previous) == 0) {
            return 0;
        }
        effect->targets[1] = Ov020_CountFreeMonsterZones(effect->player) <
                Ov020_CountListableCards(effect->player, effect->id, 0)
                ? Ov020_CountFreeMonsterZones(effect->player)
                : Ov020_CountListableCards(effect->player, effect->id, 0);
        if (effect->targets[1] == 0) {
            return 0;
        }
        Ov020_ShowPrompt(effect->player, 0x11d);
        return 0x7e;
    case 0x7e:
        Ov020_OpenCardList(effect->player,
                (effect->targets[1] < 0x20 ? effect->targets[1] : 0x20) + 6, effect->id, 0);
        effect->targets[0] = 0;
        Ov020_BeginEventGroup();
        return 0x7d;
    case 0x7d:
        if (effect->targets[0] < effect->targets[1]) {
            Ov020_StartSpecialSummonAskPosition(effect->player, Ov020_GetListCardByOrder(effect->targets[0] + 1), 1,
                    effect->id << 16);
            effect->targets[0]++;
            return 0x7d;
        }
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
