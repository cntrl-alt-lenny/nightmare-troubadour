#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

typedef struct {
    u32 unk0;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Ov020_02280274 data_ov020_02280274;
extern void Ov020_BeginEventGroup(void);
extern void Ov020_EndEventGroup(void);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace, int minFlipKind);

int Ov020_ResolveDesertSunlight(Ov020Effect *effect) {
    int i;

    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        Ov020_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        for (i = 0; i <= 4; i++) {
            if (Ov020_EffectStillFitsSlot(effect, effect->player, i)) {
                if (func_ov020_021ca8b8(effect->player, i)->unkC == 0) {
                    Ov020_FlipCardByEffect(effect, effect->player, i, 1);
                }
                if (func_ov020_021ca8b8(effect->player, i)->unk8 == 0) {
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
