#include "game/ov020_chain_state.h"

typedef struct UnkCard UnkCard;

extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_FindInGrave(int player, int idx);
extern void Ov020_BeginEventGroup(void);
extern void *Ov020_GetCardWordByCopy(int copy);
extern void Ov020_StartSpecialSummonAskPosition(int player, UnkCard *card, int arg2, u32 arg3);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveReviveCompleteMaterialGroup(Ov020Effect *effect) {
    int i;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountFreeMonsterZones(effect->player) < 3) {
            return 0;
        }
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        for (i = 0; i < effect->choiceCount; i++) {
            if (Ov020_FindInGrave(effect->player, effect->targets[i]) < 0) {
                return 0;
            }
        }
        gOv020_Chain.resolveValue = 0;
        Ov020_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        Ov020_StartSpecialSummonAskPosition(effect->player,
                            Ov020_GetCardWordByCopy(effect->targets[gOv020_Chain.resolveValue]),
                            1, 0x20);
        gOv020_Chain.resolveValue++;
        return gOv020_Chain.resolveValue < 3 ? 0x7f : 0x7e;
    case 0x7e:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
