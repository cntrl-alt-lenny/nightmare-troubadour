#include "../game/ov020_summon.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_turn_view.h"

extern u16 data_ov020_02280438[];

extern int Ov020_CanSpecialSummon(int player);
extern void Ov020_BeginEventGroup(void);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);
extern void *Ov020_GetCardWordByCopy(int copy);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveDimensionFusion(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int side = gOv020_Chain.resolveValue;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        gOv020_Chain.resolveValue = data_ov020_0227f9cc.turnPlayer;
        effect->targets[2] = Ov020_CanSpecialSummon(0);
        effect->targets[3] = Ov020_CanSpecialSummon(1);
        Ov020_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (effect->targets[side + 2] == 0) {
            return 0x78;
        }
        effect->targets[1] =
                Ov020_CountFreeMonsterZones(side) < Ov020_CountListableCards(side, effect->id, 0)
                ? Ov020_CountFreeMonsterZones(side)
                : Ov020_CountListableCards(side, effect->id, 0);
        if (effect->targets[1] == 0) {
            return 0x78;
        }
        return 0x7e;
    case 0x7e:
        Ov020_RequestCardListChoice(side, effect->id, effect->targets[1]);
        effect->targets[0] = 0;
        return 0x7d;
    case 0x7d:
        if (effect->targets[0] >= effect->targets[1]) {
            return 0x78;
        }
        Ov020_StartSpecialSummonAskPosition(side,
                Ov020_GetCardWordByCopy(data_ov020_02280438[effect->targets[0] + 1]), 1, 0);
        effect->targets[0]++;
        return 0x7d;
    case 0x78:
        gOv020_Chain.resolveValue = 1 - side;
        if (gOv020_Chain.resolveValue != data_ov020_0227f9cc.turnPlayer) {
            return 0x7f;
        }
        Ov020_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
