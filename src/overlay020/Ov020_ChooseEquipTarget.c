#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);

extern int func_ov020_0224e4dc(Ov020Effect *effect, Ov020Effect *previous, int card);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222c53c(TargetFilter filter);
extern int Ov020_ChoosePlayerFieldTarget(Ov020Effect *effect, Ov020Effect *previous);

int Ov020_ChooseEquipTarget(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->category == 2) {
        return 1;
    }
    if (gOv020_PlayerTypes[effect->player] == 1) {
        return func_ov020_0224e4dc(effect, previous, 0x10d3);
    }
    if (gOv020_Chain.choiceState == 0) {
        if (Ov020_CountFittingSlots(effect) == 0) {
            return 1;
        }
        Ov020_ShowPrompt(effect->player, 0x65);
        func_ov020_0222c53c(Ov020_EffectFitsSlot);
        gOv020_Chain.choiceState++;
        return 0;
    }
    return Ov020_ChoosePlayerFieldTarget(effect, previous);
}
