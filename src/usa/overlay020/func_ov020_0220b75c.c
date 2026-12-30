#include "../game/ov020_summon.h"
#include "../game/ov020_chain_state.h"

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern void Ov020_BeginEventGroup(void);
extern void Ov020_EndEventGroup(void);

int func_ov020_0220b75c(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountFreeMonsterZones(effect->player) < 2) {
            return 0;
        }
        gOv020_Chain.resolveValue = 0;
        Ov020_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (gOv020_Chain.resolveValue < 2) {
            Ov020CardWord card = {0};

            card.id = 0x1422;
            card.player = effect->player;
            Ov020_StartSpecialSummonAskPosition(effect->player, &card, 1, 1);
            gOv020_Chain.resolveValue++;
            return 0x7f;
        }
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
