#include "../game/ov020_chain.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

extern void Ov020_FormatDialogNumber(char *destination, const char *format, int value);
extern void func_ov020_021d2530(int player, int area);
extern int Ov020_FitsFreeZoneExceptLast(Ov020Effect *effect, int player, int slot);

int Ov020_ChooseGroundCollapse(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    char text[0x100];
    int player;
    int slot;

    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        /* a small number in place of the format is a text id */
        Ov020_FormatDialogNumber(text, (const char *)0x9b, 2);
        Ov020_ShowPrompt(effect->player, Ov020_TextMessage(text));
        /* fall through */
    case 2:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224c068(effect->player, effect->id, Ov020_FitsFreeZoneExceptLast);
        } else {
            func_ov020_0222a3a8(Ov020_FitsFreeZoneExceptLast);
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
    case 3:
        if (Ov020_IsTargetPicked() != 0) {
            player = data_ov020_0227fc6c.selectedPlayer;
            slot = data_ov020_0227fc6c.selectedArea + data_ov020_0227fc6c.selectedIndex;
            func_ov020_021d2530(player, slot);
            Ov020_AppendEffectChoice(effect, (u8)player | ((u8)slot << 8));
            gOv020_Chain.choiceState++;
            return 0;
        }
        gOv020_Chain.choiceState--;
        return 0;
    default:
        return 1;
    }
}
