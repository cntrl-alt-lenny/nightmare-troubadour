#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_CountFaceUpMonstersOfType(int player, int type);
extern int Ov020_TryAddSlotEffect(Ov020Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);

int Ov020_ResolveApplyCalculatedMonsterEffects(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;

    for (i = 0; i < 5; i++) {
        if (Ov020_EffectStillFitsSlot(effect, effect->player, i)) {
            int value = 0;

            switch (effect->id) {
            case 0x1409:
                value = Ov020_GetSlotAttack(effect->player, i);
                if (value >= 0xffff) {
                    value = 0xffff;
                }
                break;
            case 0x153d:
                value = effect->targets[0];
                break;
            case 0x15ae:
                value = data_ov020_0227f9cc.serial - 1;
                break;
            case 0x1882:
                value = Ov020_CountFaceUpMonstersOfType(effect->player, 11) * 200;
                break;
            }
            Ov020_TryAddSlotEffect(effect, effect->player, i, effect->id, 2, value);
        }
    }
    return 0;
}
