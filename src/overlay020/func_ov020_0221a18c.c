#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

extern void Ov020_ShowPrompt(int player, int text);
extern int Ov020_AskYesNo(int text);
extern void func_ov020_0224e1c8(int player, int id, int (*fits)(Ov020Effect *effect, int player, int slot));
extern void func_ov020_0222c53c(int (*filter)(Ov020Effect *effect, int player, int slot));

int func_ov020_0221a18c(Ov020Effect *effect, int unused) {
    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        if (Ov020_CountFittingSlots(effect) == 0) {
            return -1;
        }
        switch (effect->id) {
        case 0x140a:
        case 0x148a:
            Ov020_ShowPrompt(effect->player, 0xf);
            data_ov020_0228204c.dialogResult = 1;
            break;
        case 0x1476:
            if (gOv020_PlayerTypes[effect->player] == 1) {
                data_ov020_0228204c.dialogResult = 1;
            } else {
                Ov020_AskYesNo(0xe2);
            }
            break;
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        if (data_ov020_0228204c.dialogResult == 0) {
            return -1;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, Ov020_EffectFitsSlot);
        } else {
            func_ov020_0222c53c(Ov020_EffectFitsSlot);
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 2:
        if (Ov020_IsTargetPicked() == 0) {
            gOv020_Chain.choiceState = 0;
            return 0;
        }
        Ov020_AddTarget(effect, data_ov020_0228204c.selectedPlayer,
                data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
        gOv020_Chain.choiceState++;
        return 0;
    default:
        return 1;
    }
}
