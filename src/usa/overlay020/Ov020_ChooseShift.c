#include "../game/ov020_prompt.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CanActivateRedirectAttackOrEffect(Ov020Effect *effect, Ov020Effect *previous);
extern int Ov020_ChooseReplacementEffectTarget(Ov020Effect *effect, Ov020Effect *previous);
extern int func_ov020_02218058(Ov020Effect *effect, Ov020Effect *unused);

int Ov020_ChooseShift(Ov020Effect *effect, Ov020Effect *previous) {
    int canRedirectEffect;
    int canRedirectAttack;

    switch (gOv020_Chain.choiceState) {
    case 0:
        canRedirectEffect = Ov020_CanActivateRedirectAttackOrEffect(effect, previous) == 2;
        canRedirectAttack = (effect->event == 0x12 || effect->event == 0x13)
            && gOv020_Battle.player != effect->player
            && gOv020_Battle.other == effect->player
            && Ov020_CountFittingSlots(effect) != 0;
        if (canRedirectEffect && canRedirectAttack) {
            gOv020_Chain.choiceState = 10;
            return 0;
        }
        if (canRedirectEffect) {
            effect->targets[1] = 1;
        } else {
            effect->targets[1] = 2;
        }
        break;
    case 10:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0227fc6c.dialogResult = 2;
        } else {
            Ov020_AskYesNo(0x109);
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 11:
        effect->targets[1] = data_ov020_0227fc6c.dialogResult + 1;
        gOv020_Chain.choiceState = 0;
        break;
    }
    switch (effect->targets[1]) {
    case 1:
        return Ov020_ChooseReplacementEffectTarget(effect, previous);
    case 2:
        return func_ov020_02218058(effect, previous);
    }
    return 1;
}
