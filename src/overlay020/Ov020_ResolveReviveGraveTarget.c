#include "game/ov020_card_word.h"
#include "game/ov020_effect.h"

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
} Ov020EffectView;

typedef struct {
    u8 pad0[0x414];
    Ov020CardWord unk414[(0x7cc - 0x414) / 4];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int func_ov020_021bdd4c(int player, int idx);
extern int func_ov020_021c5168(int player, int owner, int index);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int arg2, u32 arg3);

int Ov020_ResolveReviveGraveTarget(Ov020Effect *record, Ov020Effect *unusedPrevious) {
    Ov020EffectView *effect = (Ov020EffectView *)record;
    int player = effect->player ^ effect->swapPlayer;
    int index;

    if (Ov020_CountFreeMonsterZones(player) == 0) {
        return 0;
    }
    if (Ov020_CanSpecialSummon(player) == 0) {
        return 0;
    }
    if (effect->targetCount == 1) {
        index = func_ov020_021bdd4c(player, effect->targets[0]);
        if (index >= 0 && func_ov020_021c5168(player, player, index) != 0) {
            func_ov020_022410f8(player, &data_ov020_0228104c[player & 1].unk414[index], 1, effect->id << 16);
        }
    }
    return 0;
}
