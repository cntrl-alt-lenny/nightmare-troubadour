#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_player.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_SendSlotToGrave(Ov020Effect *effect, int player, int slot);
extern void Ov020_RequestCardPrompt(int player, int id);

int Ov020_StartSilentMagicianLV4(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    char text[0x100];

    if (effect->event != 2) {
        return 1;
    }
    switch (gOv020_Chain.startState) {
    case 0:
        if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player +
                Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
            return -1;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0227f9cc.dialogResult = 1;
        } else {
            Ov020_FormatText(text, 0xec, Card_GetName(effect->id));
            Ov020_AskYesNo(Ov020_TextMessage(text));
        }
        gOv020_Chain.startState++;
        return 0;
    case 1:
        if (data_ov020_0227f9cc.dialogResult != 0) {
            Ov020_SendSlotToGrave(effect, effect->player, effect->slot);
        } else {
            Ov020_RequestCardPrompt(1 - effect->player, 0x10d6);
            gOv020_Chain.startState++;
            return 0;
        }
        return 1;
    case 2:
        return -1;
    default:
        return 1;
    }
}
