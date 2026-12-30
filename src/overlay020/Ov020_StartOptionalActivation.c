#include "game/ov020_battle.h"
#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

extern int func_ov020_021eea6c(Ov020Effect *effect);
extern void Ov020_ShowPrompt(int player, int text);
extern int Ov020_CountMonsters(int player);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(const char *text);
extern void Ov020_RequestCardPrompt(int player, int id);

int Ov020_StartOptionalActivation(Ov020Effect *effect, Ov020Effect *previous) {
    int player = effect->player ^ effect->swapPlayer;

    switch (gOv020_Chain.startState) {
    case 0:
        if (func_ov020_021eea6c(effect)) {
            Ov020_ShowPrompt(player, 0x107);
            return -1;
        }
        if (!func_ov020_0222b798(effect, previous)) {
            return -1;
        }
        if (gOv020_PlayerTypes[player] == 1) {
            switch (effect->id) {
            case 0x10d6:
                data_ov020_0228204c.dialogResult = Ov020_CountMonsters(player) > 1;
                break;
            case 0x12a3:
                data_ov020_0228204c.dialogResult =
                    Ov020_GetSlot(effect->player, effect->slot)->battlePosition == 0;
                break;
            case 0x1657:
                if (gOv020_Battle.player != gOv020_Battle.other) {
                    if (effect->copy !=
                        Ov020_GetSlot(effect->player, effect->slot)->card.player +
                        Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
                        data_ov020_0228204c.dialogResult = 1;
                        break;
                    }
                    if (effect->player == gOv020_Battle.player &&
                        Ov020_GetSlot(gOv020_Battle.other, gOv020_Battle.otherSlot)->card.id != 0) {
                        data_ov020_0228204c.dialogResult = 1;
                        break;
                    }
                }
                data_ov020_0228204c.dialogResult = 0;
                break;
            case 0x154c:
                data_ov020_0228204c.dialogResult = 0;
                break;
            default:
                data_ov020_0228204c.dialogResult = 1;
                break;
            }
        } else {
            char text[0x100];
            int id = effect->id;
            int format = 0xfa;

            switch (id) {
            case 0x10d6:
                format = 0x17;
                break;
            case 0x10df:
                format = 0x18;
                break;
            case 0x1294:
                format = 0x2f;
                break;
            case 0x12a7:
                id = 0x12a1;
                format = 0x47;
                break;
            case 0x10e7:
                format = 0x18;
                break;
            }
            Ov020_FormatText(text, format, Card_GetName(id));
            Ov020_AskYesNo(text);
        }
        gOv020_Chain.startState++;
        return 0;
    case 1:
        if (data_ov020_0228204c.dialogResult == 0) {
            switch (effect->id) {
            case 0x17cc:
                break;
            default:
                Ov020_RequestCardPrompt(1 - player, 0x10d6);
                break;
            }
            gOv020_Chain.startState++;
            return 0;
        }
        return 1;
    case 2:
        return -1;
    }
    return 1;
}
