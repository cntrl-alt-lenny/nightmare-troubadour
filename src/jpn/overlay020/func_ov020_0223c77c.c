#include "../game/ov020_prompt.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021c126c(int player, int cardId, int exceptPosition);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int func_ov020_0223d540(void);

int func_ov020_0223c77c(void) {
    char text[0x100];

    switch (data_ov020_0227d1c0.phase) {
    case 0:
        if (data_ov020_0227d1c0.position == 0
            && gOv020_HandCounts[data_ov020_0227d1c0.player & 1].value == 1
            && Ov020_CountFreeMonsterZones(data_ov020_0227d1c0.player) != 0) {
            if (func_ov020_021c126c(data_ov020_0227d1c0.player, data_ov020_0227d1c0.card, -1) > 1) {
                if (gOv020_PlayerTypes[data_ov020_0227d1c0.player] == 1) {
                    data_ov020_0227f9cc.dialogResult = 1;
                } else {
                    Ov020_FormatText(text, 0x72, Card_GetName(data_ov020_0227d1c0.card));
                    Ov020_AskYesNo(Ov020_TextMessage(text));
                }
            } else {
                data_ov020_0227f9cc.dialogResult = 1;
            }
        } else {
            data_ov020_0227f9cc.dialogResult = 0;
        }
        data_ov020_0227d1c0.phase++;
        return 0;
    case 1:
        if (data_ov020_0227f9cc.dialogResult != 0) {
            data_ov020_0227d1c0.count = 0;
            return 1;
        }
        data_ov020_0227d1c0.phase = 0;
        break;
    }
    return func_ov020_0223d540();
}
