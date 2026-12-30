#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);

int Ov020_StartOptionalPaymentExceptStandby(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    char text[0x100];

    if (effect->event == 2) {
        return 1;
    }
    switch (gOv020_Chain.startState) {
    case 0:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0227f9cc.dialogResult = 1;
        } else {
            Ov020_FormatText(text, 0xe4, Card_GetName(0x11cf));
            Ov020_AskYesNo(Ov020_TextMessage(text));
        }
        gOv020_Chain.startState++;
        return 0;
    case 1:
        if (data_ov020_0227f9cc.dialogResult == 0) {
            return -1;
        }
        Ov020_QueueLoseLifePointsAsCost(effect->player, 500);
        return 1;
    default:
        return 1;
    }
}
