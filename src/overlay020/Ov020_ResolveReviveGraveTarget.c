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
    u16 unk4;
    u16 targetCount : 3;
    u16 unk6_3 : 13;
    u16 targets[5];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x414];
    UnkCard unk414[(0x7cc - 0x414) / 4];
} UnkPlayer;

extern UnkPlayer gOv020_Duel[];
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_FindInGrave(int player, int idx);
extern int Ov020_CanSpecialSummonFromGrave(int player, int owner, int index);
extern void Ov020_StartSpecialSummonAskPosition(int player, UnkCard *card, int arg2, u32 arg3);

int Ov020_ResolveReviveGraveTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player = effect->player ^ effect->swapPlayer;
    int index;

    if (Ov020_CountFreeMonsterZones(player) == 0) {
        return 0;
    }
    if (Ov020_CanSpecialSummon(player) == 0) {
        return 0;
    }
    if (effect->targetCount == 1) {
        index = Ov020_FindInGrave(player, effect->targets[0]);
        if (index >= 0 && Ov020_CanSpecialSummonFromGrave(player, player, index) != 0) {
            Ov020_StartSpecialSummonAskPosition(player, &gOv020_Duel[player & 1].unk414[index], 1, effect->id << 16);
        }
    }
    return 0;
}
