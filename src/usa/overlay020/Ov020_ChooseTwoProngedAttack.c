#include "../game/ov020_prompt.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_0224e640(Ov020Effect *effect, int player, int unk2, int unk3, int skipSlot);
/* text is a text number or the address of a string */
extern int func_ov020_0221ab8c(Ov020Effect *effect, int player, int slot);

int Ov020_ChooseTwoProngedAttack(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int first, slot;

    if (gOv020_PlayerTypes[effect->player] == 1) {
        effect->choiceCount = effect->targetCount = 0;
        first = func_ov020_0224e640(effect, effect->player, -1, -1, -1);
        if (first < 0) {
            return 1;
        }
        Ov020_AddTarget(effect, effect->player, first);
        slot = func_ov020_0224e640(effect, effect->player, -1, -1, first);
        if (slot < 0) {
            return 1;
        }
        Ov020_AddTarget(effect, effect->player, slot);
        slot = func_ov020_0224e640(effect, 1 - effect->player, 1, 0, -1);
        if (slot < 0) {
            return 1;
        }
        Ov020_AddTarget(effect, 1 - effect->player, slot);
        return 1;
    }
    switch (gOv020_Chain.choiceState) {
    case 0:
        Ov020_ShowPrompt(effect->player, 0x82);
        func_ov020_0222a3dc(func_ov020_0221ab8c);
        gOv020_Chain.choiceState++;
        return 0;
    case 2:
        Ov020_ShowPrompt(effect->player, 0x83);
        func_ov020_0222a3dc(func_ov020_0221ab8c);
        gOv020_Chain.choiceState++;
        return 0;
    case 4:
        Ov020_ShowPrompt(effect->player, 0x84);
        func_ov020_0222a3dc(func_ov020_0221ab8c);
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
    case 3:
    case 5:
        if (Ov020_IsTargetPicked() != 0) {
            Ov020_AddTarget(effect, data_ov020_0227fc6c.selectedPlayer, data_ov020_0227fc6c.selectedArea + data_ov020_0227fc6c.selectedIndex);
            gOv020_Chain.choiceState++;
            return 0;
        }
        gOv020_Chain.choiceState--;
        return 0;
    }
    return 1;
}
