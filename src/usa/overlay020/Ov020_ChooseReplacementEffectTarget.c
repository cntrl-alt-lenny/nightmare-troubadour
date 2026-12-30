#include "../game/ov020_chain.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_FitsAlternateSpellOrTrap(Ov020Effect *effect, int player, int slot);
extern int Ov020_FitsAlternateMonsterTarget(Ov020Effect *effect, int player, int slot);
extern int Ov020_FitsSameSideAlternateMonster(Ov020Effect *effect, int player, int slot);

int Ov020_ChooseReplacementEffectTarget(Ov020Effect *effect, Ov020Effect *previous) {
    /* Only 0x1327, 0x140a and 0x1719 dispatch here. Each selects a filter below. */
    TargetFilter filter;
    int player;
    int slot;
    int i;
    char buffer[256];

    switch (effect->id) {
    case 0x1327:
        filter = Ov020_FitsAlternateMonsterTarget;
        break;
    case 0x140a:
        filter = Ov020_FitsSameSideAlternateMonster;
        break;
    case 0x1719:
        filter = Ov020_FitsAlternateSpellOrTrap;
        break;
    }
    switch (gOv020_Chain.choiceState) {
    case 0:
        Ov020_FormatText(buffer, 0x8a, Card_GetName(previous->id));
        Ov020_ShowPrompt(effect->player, Ov020_TextMessage(buffer));
        gOv020_Chain.effect = previous;
        if (gOv020_PlayerTypes[effect->player] == 1) {
            for (i = 0; i < 2; i++) {
                player = effect->player ^ (i == 0);
                for (slot = 0; slot <= 10; slot++) {
                    if (filter(previous, player, slot)) {
                        Ov020_AddTarget(effect, player, slot);
                        gOv020_Chain.choiceState += 2;
                        return 0;
                    }
                }
            }
        } else {
            func_ov020_0222a3dc(filter);
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        if (Ov020_IsTargetPicked()) {
            Ov020_AddTarget(effect, data_ov020_0227fc6c.selectedPlayer,
                    data_ov020_0227fc6c.selectedArea + data_ov020_0227fc6c.selectedIndex);
            gOv020_Chain.choiceState++;
            return 0;
        } else {
            gOv020_Chain.choiceState--;
            return 0;
        }
    case 2:
        gOv020_Chain.effect = effect;
        return 1;
    }
    return 0;
}
