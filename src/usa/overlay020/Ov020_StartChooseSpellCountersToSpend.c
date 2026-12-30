#include "../game/ov020_chain.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_GetSpellCounterCost(Ov020Effect *effect);
extern void Ov020_FormatDialogNumber(char *destination, const char *format, int value);
extern int func_ov020_021e7a9c(Ov020Effect *effect, int player, int slot);
extern void Ov020_QueueChangeCappedCounters(int player, int slot, int change);

int Ov020_StartChooseSpellCountersToSpend(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    char buf[256];

    switch (gOv020_Chain.startState) {
    case 0:
        /* A small number in place of the format is a message number. */
        Ov020_FormatDialogNumber(buf, (const char *)0x11c, Ov020_GetSpellCounterCost(effect));
        Ov020_ShowPrompt(effect->player, Ov020_TextMessage(buf));
        effect->targets[2] = Ov020_GetSpellCounterCost(effect);
        gOv020_Chain.startState++;
        return 0;
    case 1:
        func_ov020_0222a3a8(func_ov020_021e7a9c);
        gOv020_Chain.startState++;
        return 0;
    case 2:
        if (Ov020_IsTargetPicked() != 0) {
            Ov020_QueueChangeCappedCounters(data_ov020_0227fc6c.selectedPlayer,
                    data_ov020_0227fc6c.selectedArea + data_ov020_0227fc6c.selectedIndex, -1);
            effect->targets[2]--;
            if (effect->targets[2] == 0) {
                return 1;
            }
        }
        gOv020_Chain.startState--;
        return 0;
    }
    return 0;
}
