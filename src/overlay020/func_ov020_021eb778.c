#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(int text);
extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int func_ov020_021eb778(Ov020Effect *effect) {
    char text[0x100];

    if (effect->event == 0x16) {
        switch (gOv020_Chain.startState) {
        case 0:
            if (gOv020_Duel.players[effect->player & 1].lifePoints <= 1000) {
                return -1;
            }
            if (gOv020_PlayerTypes[effect->player] == 1) {
                data_ov020_0228204c.dialogResult = 1;
            } else {
                Ov020_FormatText(text, 0x48, Card_GetName(effect->id));
                Ov020_AskYesNo((int)text);
            }
            gOv020_Chain.startState++;
            return 0;
        case 1:
            if (data_ov020_0228204c.dialogResult != 0) {
                Ov020_QueueLoseLifePointsAsCost(effect->player, 1000);
                Ov020_QueueAddPlayerEffect(effect->player, effect->id,
                    (u16)(((u8)((data_ov020_0228204c.turnPlayer == effect->player) + 1) << 4) | 1),
                    effect->copy);
            }
            gOv020_Chain.startState++;
            return 0;
        default:
            return -1;
        }
    }
    return 1;
}
