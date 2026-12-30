#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);
extern int func_ov020_0224e4dc(Ov020Effect *effect, Ov020Effect *previous, int card);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222c53c(TargetFilter filter);
extern void func_ov020_021b88fc(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardPromptWithValue(int player, int effectId, int value);
extern int Ov020_FitsSlotEquipTarget(Ov020Effect *effect, int player, int slot);

int Ov020_Choose7Completed(Ov020Effect *effect, Ov020Effect *previous) {
    if (gOv020_PlayerTypes[effect->player] == 1) {
        func_ov020_0224e4dc(effect, previous, 0x10d3);
        Ov020_AppendEffectChoice(effect, 1);
        return 1;
    }
    switch (gOv020_Chain.choiceState) {
    case 0:
        Ov020_ShowPrompt(effect->player, 0x65);
        effect->choiceCount = effect->targetCount = 0;
        func_ov020_0222c53c(Ov020_FitsSlotEquipTarget);
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        if (Ov020_IsTargetPicked()) {
            Ov020_AddTarget(effect, data_ov020_0228204c.selectedPlayer, data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
            gOv020_Chain.choiceState++;
            return 0;
        }
        gOv020_Chain.choiceState--;
        return 0;
    case 2:
        func_ov020_021b88fc(0x7f, 0x198, 0x199, 0, 0, 0xf);
        gOv020_Chain.choiceState++;
        return 0;
    case 3:
        Ov020_AppendEffectChoice(effect, data_ov020_0228204c.dialogResult + 1);
        Ov020_RequestCardPromptWithValue(1 - effect->player, effect->id, data_ov020_0228204c.dialogResult);
        return 1;
    }
    return 0;
}
