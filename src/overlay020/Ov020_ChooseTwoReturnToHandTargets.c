#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);
extern void Ov020_FormatDialogNumber(char *destination, const char *format, int value);
extern void Ov020_ShowPrompt(int player, const char *text);
extern void func_ov020_0224e1c8(int player, int id, Ov020SlotTest test);
extern void func_ov020_0222c508(Ov020SlotTest test);
extern int Ov020_FitsUnchosenSlot(Ov020Effect *effect, int player, int slot);

int Ov020_ChooseTwoReturnToHandTargets(Ov020Effect *effect) {
    char text[0x100];

    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        if (Ov020_CountFittingSlots(effect) < 2) {
            return 1;
        }
        /* A small number in place of a format is a message number. */
        Ov020_FormatDialogNumber(text, (const char *)0xa1, 2);
        Ov020_ShowPrompt(effect->player, text);
        /* Fall through. */
    case 2:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, Ov020_FitsUnchosenSlot);
        } else {
            func_ov020_0222c508(Ov020_FitsUnchosenSlot);
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
    case 3:
        if (Ov020_IsTargetPicked() != 0) {
            Ov020_AddTarget(effect, data_ov020_0228204c.selectedPlayer,
                    data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
            gOv020_Chain.choiceState++;
            return 0;
        }
        gOv020_Chain.choiceState--;
        return 0;
    }
    return 1;
}
