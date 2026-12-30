#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

extern void Ov020_ShowPrompt(int player, int text);
extern int Ov020_CanActivateWithAnyMonsterInHand(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_AskYesNo(int text);
extern void Ov020_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect);

int Ov020_ResolveTheCheerfulCoffin(Ov020Effect *effect, Ov020Effect *previous) {
    int player = effect->player;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        gOv020_Chain.targetIndex = 3;
        Ov020_ShowPrompt(effect->player, 0x29);
        return 0x7d;
    case 0x7f:
        if (gOv020_Chain.targetIndex == 0) {
            return 0;
        }
        if (Ov020_CanActivateWithAnyMonsterInHand(effect, previous) == 0) {
            return 0;
        }
        if (gOv020_PlayerTypes[player] == 1) {
            data_ov020_0228204c.dialogResult = 0;
        } else {
            Ov020_AskYesNo(0x28);
        }
        return 0x7e;
    case 0x7e:
        return data_ov020_0228204c.dialogResult ? 0x7d : 0;
    case 0x7d:
        Ov020_RequestDiscard(player, 1, 1, 0);
        gOv020_Chain.targetIndex--;
        return 0x7f;
    }
    return 0;
}
