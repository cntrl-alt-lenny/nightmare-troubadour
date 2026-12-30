#include "../game/ov020_chain.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int func_ov020_021c4a60(int player, int slot);

int Ov020_StartSelectAndTributeMonster(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    char prompt[0x200];
    int tributeId;
    int player, slot;

    switch (gOv020_Chain.startState) {
    case 0:
        tributeId = 0;
        switch (effect->id) {
        case 0xfe0:
            tributeId = 0xfe0;
            break;
        case 0x167d:
            tributeId = 0xfc9;
            break;
        case 0x1713:
            tributeId = 0xfc9;
            break;
        }
        if (tributeId != 0) {
            Ov020_FormatText(prompt, 0x13, Card_GetName(tributeId));
            /* the text is a message number or the address of a string */
            Ov020_ShowPrompt(effect->player, Ov020_TextMessage(prompt));
        } else {
            Ov020_ShowPrompt(effect->player, 0x12);
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224bde0(effect->player, 1, Ov020_EffectFitsSlot);
        } else {
            func_ov020_0222a154(Ov020_EffectFitsSlot);
        }
        gOv020_Chain.startState++;
        return 0;
    case 1:
        if (Ov020_IsTargetPicked() != 0) {
            slot = data_ov020_0227f9cc.selectedArea + data_ov020_0227f9cc.selectedIndex;
            player = data_ov020_0227f9cc.selectedPlayer;
            Ov020_TributeOwnSlot(player, slot);
            switch (effect->id) {
            case 0x14e4:
                effect->targets[0] = Ov020_GetSlotAttack(player, slot);
                effect->choiceCount++;
                break;
            case 0x1768:
                effect->targets[0] = func_ov020_021c4a60(player, slot) + 3;
                effect->choiceCount++;
                break;
            }
            return 1;
        }
        gOv020_Chain.startState--;
        return 0;
    }
    return 0;
}
