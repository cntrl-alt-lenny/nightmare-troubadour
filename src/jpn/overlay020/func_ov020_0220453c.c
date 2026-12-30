#include "game/ov020_ai_filter.h"
#include "../game/ov020_field_selection.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_summon.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_021f99a4(int player, int slot, int index);
extern char *Card_GetAttributeName(int attribute);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);

int func_ov020_0220453c(Ov020Effect *effect, Ov020Effect *previous) {
    char text[0x100];

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (func_ov020_022293b0(effect, previous) != 0) {
            if (gOv020_PlayerTypes[effect->player] == 1) {
                func_ov020_0224b90c(effect->player, effect->id, func_ov020_021f99a4);
            } else {
                Ov020_FormatText(text, 0x24, Card_GetAttributeName(2));
                Ov020_ShowPrompt(effect->player, Ov020_TextMessage(text));
                func_ov020_0222a1bc(func_ov020_021f99a4);
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x80;
        }
        gOv020_Chain.resolveValue = data_ov020_0227f9cc.selectedIndex;
        return 0x7e;
    case 0x7e:
        Ov020_StartSpecialSummonAskPosition(effect->player,
                &gOv020_Duel.players[effect->player & 1].hand[gOv020_Chain.resolveValue], 1, 0);
        return 0;
    }
    return 0;
}
