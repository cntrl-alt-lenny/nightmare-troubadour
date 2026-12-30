#include "game/ov020_player_types.h"
#include "game/ov020_shared.h"
#include "game/ov020_turn_view.h"

extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021c346c(int player, int cardId, int exceptPosition);
extern int Ov020_CheckEffectActivation(Ov020Effect *effect, Ov020Effect *other);
extern int Ov020_AskYesNo(int text);
extern int func_ov020_0223f928(void);

int func_ov020_0223e124(void) {
    switch (data_ov020_0227f840.phase) {
    case 0:
    case 30:
        data_ov020_0228204c.dialogResult = 0;
        if ((data_ov020_0227f840.position == 0 || Ov020_CountActiveCards(0x135d) != 0) &&
                func_ov020_021c346c(data_ov020_0227f840.player, data_ov020_0227f840.card, -1) >= 3) {
            Ov020Effect effect = {0};

            effect.id = data_ov020_0227f840.card;
            effect.player = data_ov020_0227f840.player;
            effect.slot = 0;
            effect.copy = data_ov020_0227f840.copy;
            effect.category = 1;
            if (Ov020_CheckEffectActivation(&effect, 0) != 0) {
                if (gOv020_PlayerTypes[data_ov020_0227f840.player] == 1) {
                    data_ov020_0228204c.dialogResult = 1;
                } else {
                    Ov020_AskYesNo(0x123);
                }
            }
        }
        data_ov020_0227f840.count = 0;
        data_ov020_0227f840.phase = 1;
        return 0;
    case 1:
        if (data_ov020_0228204c.dialogResult != 0) {
            data_ov020_0227f840.phase = 31;
        } else {
            data_ov020_0227f840.phase = 0;
        }
        break;
    }
    return func_ov020_0223f928();
}
