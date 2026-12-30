#include "game/ov020_chain_state.h"

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
} Ov020CardWord;

extern int Ov020_CanSpecialSummon(int player);
extern void Ov020_BeginEventGroup(void);
extern int Ov020_CountFreeMonsterZones(int player);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveMultiply(Ov020Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        Ov020_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
            return 0x7e;
        } else {
            Ov020CardWord token = {0};

            token.id = 0x14f8;
            token.player = effect->player;
            func_ov020_02241118(effect->player, &token, 1, 1, 1);
            return 0x7f;
        }
    case 0x7e:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
