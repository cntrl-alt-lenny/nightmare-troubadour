#include "../game/ov020_prompt.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021c13b0(int player, int cardId, int exceptPosition);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int func_ov020_0223d7c8(void);

int func_ov020_0223ca04(void) {
    char text[0x100];

    switch (data_ov020_0227d460.phase) {
    case 0:
        if (data_ov020_0227d460.position == 0
            && gOv020_HandCounts[data_ov020_0227d460.player & 1].value == 1
            && Ov020_CountFreeMonsterZones(data_ov020_0227d460.player) != 0) {
            if (func_ov020_021c13b0(data_ov020_0227d460.player, data_ov020_0227d460.card, -1) > 1) {
                if (gOv020_PlayerTypes[data_ov020_0227d460.player] == 1) {
                    data_ov020_0227fc6c.dialogResult = 1;
                } else {
                    Ov020_FormatText(text, 0x72, Card_GetName(data_ov020_0227d460.card));
                    Ov020_AskYesNo(Ov020_TextMessage(text));
                }
            } else {
                data_ov020_0227fc6c.dialogResult = 1;
            }
        } else {
            data_ov020_0227fc6c.dialogResult = 0;
        }
        data_ov020_0227d460.phase++;
        return 0;
    case 1:
        if (data_ov020_0227fc6c.dialogResult != 0) {
            data_ov020_0227d460.count = 0;
            return 1;
        }
        data_ov020_0227d460.phase = 0;
        break;
    }
    return func_ov020_0223d7c8();
}
