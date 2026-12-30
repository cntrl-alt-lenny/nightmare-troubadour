#include "../game/ov020_chain.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_FormatDialogNumber(char *destination, const char *format, int value);
extern int Ov020_FitsUnchosenSlot(Ov020Effect *effect, int player, int slot);

int func_ov020_0221b718(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    char text[256];

    switch (gOv020_Chain.choiceState) {
    case 0:
        if (Ov020_CountFittingSlots(effect) < 2) {
            return -1;
        }
        switch (effect->id) {
        case 0x11f0:
            Ov020_FormatDialogNumber(text, (const char *)0x71, 2);
            break;
        case 0x184a:
            Ov020_FormatDialogNumber(text, (const char *)0x116, 2);
            break;
        }
        Ov020_ShowPrompt(effect->player, Ov020_TextMessage(text));
        /* fall through */
    case 2:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224c068(effect->player, effect->id, Ov020_FitsUnchosenSlot);
        } else {
            func_ov020_0222a3a8(Ov020_FitsUnchosenSlot);
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
    case 3:
        if (Ov020_IsTargetPicked() != 0) {
            Ov020_AddTarget(effect, data_ov020_0227fc6c.selectedPlayer,
                    data_ov020_0227fc6c.selectedArea + data_ov020_0227fc6c.selectedIndex);
            gOv020_Chain.choiceState++;
            return 0;
        }
        gOv020_Chain.choiceState--;
        return 0;
    }
    return 1;
}
