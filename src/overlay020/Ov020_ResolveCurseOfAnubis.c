#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

typedef struct {
    u32 unk0;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Ov020DuelView data_ov020_0228204c;
extern void Ov020_BeginEventGroup(void);
extern void Ov020_EndEventGroup(void);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace, int minFlipKind);
/* Its definition takes only the effect, but this caller also passes the previous effect. */
extern int Ov020_ResolveApplyKindTwoToFittingSlots(Ov020Effect *effect, Ov020Effect *previous);

int Ov020_ResolveCurseOfAnubis(Ov020Effect *effect, Ov020Effect *previous) {
    int player, slot, i;

    Ov020_BeginEventGroup();
    for (i = 0; i < 2; i++) {
        player = data_ov020_0228204c.turnPlayer ^ i;
        for (slot = 0; slot < 5; slot++) {
            if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0 &&
                func_ov020_021ca8b8(player, slot)->unk8 == 0) {
                Ov020_TryChangePosition(effect, player, slot, 0, 0);
            }
        }
    }
    Ov020_ResolveApplyKindTwoToFittingSlots(effect, previous);
    Ov020_EndEventGroup();
    return 0;
}
