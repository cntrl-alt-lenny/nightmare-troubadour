#include "game/ov020_chain_state.h"
#include "game/ov020_player.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);

extern int Ov020_ChooseFieldTarget(Ov020Effect *effect, Ov020Effect *previous);
extern int func_ov020_0224e4dc(Ov020Effect *effect, Ov020Effect *previous, int card);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void Ov020_ShowPrompt(int player, const char *text);
extern void func_ov020_0222c53c(TargetFilter filter);

int Ov020_ChooseFormationUnion(Ov020Effect *effect, Ov020Effect *previous) {
    char text[0x100];
    int target;

    switch (effect->targets[2]) {
    case 1:
    case 3:
        switch (gOv020_Chain.choiceState) {
        case 0:
        case 1:
            effect->targets[2] = 1;
            if (Ov020_ChooseFieldTarget(effect, previous) != 0) {
                gOv020_Chain.choiceState = 2;
            }
            return 0;
        case 2:
            effect->targets[2] = 3;
            if (gOv020_PlayerTypes[effect->player] == 1) {
                return func_ov020_0224e4dc(effect, previous, effect->id);
            }
            target = Ov020_GetTargetSlot(effect, 0);
            Ov020_FormatText(text, 0x45,
                    Card_GetName(Ov020_GetSlot((u8)target, (u8)((u16)target >> 8))->card.id));
            Ov020_ShowPrompt(effect->player, text);
            func_ov020_0222c53c(Ov020_EffectFitsSlot);
            gOv020_Chain.choiceState++;
            return 0;
        case 3:
            if (Ov020_IsTargetPicked() != 0) {
                Ov020_AddTarget(effect, data_ov020_0228204c.selectedPlayer,
                        data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
                return 1;
            }
            gOv020_Chain.choiceState--;
            return 0;
        }
        break;
    case 2:
        return Ov020_ChooseFieldTarget(effect, previous);
    }
    return 1;
}
