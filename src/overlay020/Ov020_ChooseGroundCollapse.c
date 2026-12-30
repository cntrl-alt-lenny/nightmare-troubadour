#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

extern void Ov020_FormatDialogNumber(char *destination, const char *format, int value);
extern void Ov020_ShowPrompt(int player, const char *text);
extern void func_ov020_0224e1c8(int player, int id, Ov020SlotTest test);
extern void func_ov020_0222c508(Ov020SlotTest test);
extern void func_ov020_021d45ec(int player, int area);
extern int Ov020_FitsFreeZoneExceptLast(Ov020Effect *effect, int player, int slot);

int Ov020_ChooseGroundCollapse(Ov020Effect *effect) {
    char text[0x100];
    int player;
    int slot;

    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        /* a small number in place of the format is a text id */
        Ov020_FormatDialogNumber(text, (const char *)0x9b, 2);
        Ov020_ShowPrompt(effect->player, text);
        /* fall through */
    case 2:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, Ov020_FitsFreeZoneExceptLast);
        } else {
            func_ov020_0222c508(Ov020_FitsFreeZoneExceptLast);
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
    case 3:
        if (Ov020_IsTargetPicked() != 0) {
            player = data_ov020_0228204c.selectedPlayer;
            slot = data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex;
            func_ov020_021d45ec(player, slot);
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
