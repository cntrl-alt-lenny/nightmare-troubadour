#include "../game/ov020_chain_state.h"
#include "../game/ov020_player.h"

extern void Ov020_BeginEventGroup(void);
extern void Ov020_EndEventGroup(void);
extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace, int minFlipKind);

int Ov020_ResolveDesertSunlight(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        Ov020_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        for (i = 0; i <= 4; i++) {
            if (Ov020_EffectStillFitsSlot(effect, effect->player, i)) {
                if (Ov020_GetSlot(effect->player, i)->faceUp == 0) {
                    Ov020_FlipCardByEffect(effect, effect->player, i, 1);
                }
                if (Ov020_GetSlot(effect->player, i)->battlePosition == 0) {
                    Ov020_TryChangePosition(effect, effect->player, i, 0, 1);
                }
            }
        }
        return 0x7e;
    case 0x7e:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
