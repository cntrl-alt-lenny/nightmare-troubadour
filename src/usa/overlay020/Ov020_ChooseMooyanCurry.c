#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_021b685c(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardPromptWithValue(int player, int effectId, int value);

int Ov020_ChooseMooyanCurry(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player = effect->player;

    if (gOv020_PlayerTypes[player] == 1) {
        Ov020_AppendEffectChoice(effect, player);
        return 1;
    }
    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        func_ov020_021b685c(0x67, 0x196, 0x197, 0, 0, 0xf);
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        Ov020_AppendEffectChoice(effect, player ^ data_ov020_0227fc6c.dialogResult);
        Ov020_RequestCardPromptWithValue(1 - effect->player, effect->id, data_ov020_0227fc6c.dialogResult);
        gOv020_Chain.choiceState++;
        return 0;
    }
    return 1;
}
