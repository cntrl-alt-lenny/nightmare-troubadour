#include "game/ov020_ai_filter.h"
#include "../game/ov020_field_selection.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern int data_ov020_0227a158[];

extern int func_ov020_0223e2a4(int player, int slot, int index);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void func_ov020_021d2b18(int player, Ov020CardWord *card, int a);
extern int Ov020_TributeOwnSlot(int player, int slot);

int func_ov020_0223cf9c(void) {
    char text[0x100];

    switch (data_ov020_0227d1c0.phase) {
    case 0:
        if (gOv020_PlayerTypes[data_ov020_0227d1c0.player] == 1) {
            func_ov020_0224b90c(data_ov020_0227d1c0.player, data_ov020_0227d1c0.card, func_ov020_0223e2a4);
        } else {
            Ov020_FormatText(text, 0xd3, Card_GetName(data_ov020_0227a158[data_ov020_0227d1c0.count]));
            Ov020_ShowPrompt(data_ov020_0227d1c0.player, Ov020_TextMessage(text));
            func_ov020_0222a1bc(func_ov020_0223e2a4);
        }
        data_ov020_0227d1c0.phase++;
        return 0;
    case 1:
        if (Ov020_IsTargetPicked() != 0) {
            int player = data_ov020_0227f9cc.selectedPlayer;
            int area = data_ov020_0227f9cc.selectedArea;
            int index = data_ov020_0227f9cc.selectedIndex;

            if (area == 11) {
                func_ov020_021d2b18(player, Ov020_GetCardWord(player, 11, index), 0);
            } else {
                Ov020_TributeOwnSlot(player, area + index);
            }
            data_ov020_0227d1c0.count++;
            if (data_ov020_0227d1c0.count < 3) {
                data_ov020_0227d1c0.phase--;
                return 0;
            }
            data_ov020_0227d1c0.phase++;
            return 0;
        }
        data_ov020_0227d1c0.phase--;
        return 0;
    case 2:
        data_ov020_0227d1c0.count = 0;
        return 1;
    }
    return 0;
}
