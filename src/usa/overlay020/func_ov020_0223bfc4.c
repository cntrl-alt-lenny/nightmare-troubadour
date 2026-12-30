#include "../game/ov020_prompt.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021c13b0(int player, int cardId, int exceptPosition);
extern int Ov020_CheckEffectActivation(Ov020Effect *effect, Ov020Effect *other);
extern int func_ov020_0223d7c8(void);

int func_ov020_0223bfc4(void) {
    switch (data_ov020_0227d460.phase) {
    case 0:
    case 30:
        data_ov020_0227fc6c.dialogResult = 0;
        if ((data_ov020_0227d460.position == 0 || Ov020_CountActiveCards(0x135d) != 0) &&
                func_ov020_021c13b0(data_ov020_0227d460.player, data_ov020_0227d460.card, -1) >= 3) {
            Ov020Effect effect = {0};

            effect.id = data_ov020_0227d460.card;
            effect.player = data_ov020_0227d460.player;
            effect.slot = 0;
            effect.copy = data_ov020_0227d460.copy;
            effect.category = 1;
            if (Ov020_CheckEffectActivation(&effect, 0) != 0) {
                if (gOv020_PlayerTypes[data_ov020_0227d460.player] == 1) {
                    data_ov020_0227fc6c.dialogResult = 1;
                } else {
                    Ov020_AskYesNo(0x123);
                }
            }
        }
        data_ov020_0227d460.count = 0;
        data_ov020_0227d460.phase = 1;
        return 0;
    case 1:
        if (data_ov020_0227fc6c.dialogResult != 0) {
            data_ov020_0227d460.phase = 31;
        } else {
            data_ov020_0227d460.phase = 0;
        }
        break;
    }
    return func_ov020_0223d7c8();
}
