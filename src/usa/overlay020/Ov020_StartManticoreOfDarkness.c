#include "game/ov020_ai_filter.h"
#include "../game/ov020_field_selection.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CountFaceUpCardsOf(int player, int id);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int func_ov020_021e745c(int player, int slot, int index);
extern void func_ov020_021d2ce0(int player, Ov020CardWord *card, int a);
extern int Ov020_SendSlotToGrave(Ov020Effect *effect, int player, int slot);

int Ov020_StartManticoreOfDarkness(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    char text[0x100];

    switch (gOv020_Chain.startState) {
    case 0:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            if (Ov020_CountFaceUpCardsOf(effect->player, effect->id) != 0) {
                data_ov020_0227fc6c.dialogResult = 0;
            } else {
                data_ov020_0227fc6c.dialogResult = 1;
            }
        } else {
            Ov020_FormatText(text, 0xfa, Card_GetName(effect->id));
            Ov020_AskYesNo(Ov020_TextMessage(text));
        }
        gOv020_Chain.startState++;
        return 0;
    case 1:
        if (data_ov020_0227fc6c.dialogResult == 0) {
            return -1;
        }
        gOv020_Chain.startState++;
        return 0;
    case 2:
        Ov020_ShowPrompt(effect->player, 0x3a);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224bb94(effect->player, effect->id, func_ov020_021e745c);
        } else {
            func_ov020_0222a444(func_ov020_021e745c);
        }
        gOv020_Chain.startState++;
        return 0;
    case 3:
        if (Ov020_IsTargetPicked() != 0) {
            if (data_ov020_0227fc6c.selectedArea == 11) {
                func_ov020_021d2ce0(data_ov020_0227fc6c.selectedPlayer,
                        &gOv020_Duel.players[data_ov020_0227fc6c.selectedPlayer & 1]
                            .hand[data_ov020_0227fc6c.selectedIndex], 0);
            } else {
                Ov020_SendSlotToGrave(effect, data_ov020_0227fc6c.selectedPlayer,
                        data_ov020_0227fc6c.selectedArea + data_ov020_0227fc6c.selectedIndex);
            }
            return 1;
        }
        gOv020_Chain.startState--;
        return 0;
    default:
        return 1;
    }
}
