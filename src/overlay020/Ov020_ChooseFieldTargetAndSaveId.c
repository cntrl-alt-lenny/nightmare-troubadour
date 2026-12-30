#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"

extern int func_ov020_0224e4dc(Ov020Effect *effect, Ov020Effect *previous, int card);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222c53c(int value);
extern int Ov020_ChoosePlayerFieldTarget(Ov020Effect *effect, Ov020Effect *previous);

int Ov020_ChooseFieldTargetAndSaveId(Ov020Effect *effect, Ov020Effect *previous) {
    int side;
    int slot;

    if (gOv020_PlayerTypes[effect->player] == 1) {
        return func_ov020_0224e4dc(effect, previous, 0);
    }
    if (gOv020_Chain.choiceState == 0) {
        effect->targetCount = 0;
        effect->choiceCount = effect->targetCount;
        if (Ov020_CountFittingSlots(effect) > 1) {
            Ov020_ShowPrompt(effect->player, 0x10f);
            func_ov020_0222c53c((int)Ov020_EffectFitsSlot);
            gOv020_Chain.choiceState++;
        } else {
            for (side = 0; side < 2; side++) {
                for (slot = 0; slot <= 4; slot++) {
                    if (Ov020_EffectFitsSlot(effect, side, slot) != 0) {
                        Ov020_AddTarget(effect, side, slot);
                        return 1;
                    }
                }
            }
        }
        return 0;
    }
    return Ov020_ChoosePlayerFieldTarget(effect, previous);
}
