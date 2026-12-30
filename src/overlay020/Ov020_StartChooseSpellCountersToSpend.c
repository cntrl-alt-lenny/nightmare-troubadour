#include "game/ov020_chain_state.h"
#include "game/ov020_turn_view.h"

extern int Ov020_GetSpellCounterCost(Ov020Effect *effect);
extern void Ov020_FormatDialogNumber(char *destination, const char *format, int value);
extern void Ov020_ShowPrompt(int player, const char *text);
extern int func_ov020_021e9b68(Ov020Effect *effect, int player, int slot);
extern void func_ov020_0222c508(int (*test)(Ov020Effect *effect, int player, int slot));
extern void Ov020_QueueChangeCappedCounters(int player, int slot, int change);

int Ov020_StartChooseSpellCountersToSpend(Ov020Effect *effect) {
    char buf[256];

    switch (gOv020_Chain.startState) {
    case 0:
        /* A small number in place of the format is a message number. */
        Ov020_FormatDialogNumber(buf, (const char *)0x11c, Ov020_GetSpellCounterCost(effect));
        Ov020_ShowPrompt(effect->player, buf);
        effect->targets[2] = Ov020_GetSpellCounterCost(effect);
        gOv020_Chain.startState++;
        return 0;
    case 1:
        func_ov020_0222c508(func_ov020_021e9b68);
        gOv020_Chain.startState++;
        return 0;
    case 2:
        if (Ov020_IsTargetPicked() != 0) {
            Ov020_QueueChangeCappedCounters(data_ov020_0228204c.selectedPlayer,
                    data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex, -1);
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
