#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_BeginEventGroup(void);
extern void Ov020_EndEventGroup(void);
extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace, int minFlipKind);
extern int Ov020_ResolveApplyKindTwoToFittingSlots(Ov020Effect *effect, Ov020Effect *unusedPrevious);

int Ov020_ResolveCurseOfAnubis(Ov020Effect *effect, Ov020Effect *previous) {
    int player, slot, i;

    Ov020_BeginEventGroup();
    for (i = 0; i < 2; i++) {
        player = data_ov020_0227fc6c.turnPlayer ^ i;
        for (slot = 0; slot < 5; slot++) {
            if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0 &&
                Ov020_GetSlot(player, slot)->battlePosition == 0) {
                Ov020_TryChangePosition(effect, player, slot, 0, 0);
            }
        }
    }
    Ov020_ResolveApplyKindTwoToFittingSlots(effect, previous);
    Ov020_EndEventGroup();
    return 0;
}
