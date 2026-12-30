#include "game/ov020_player_types.h"
#include "game/ov020_shared.h"
#include "game/ov020_turn_view.h"

extern int data_ov020_0227c77c[];

extern int func_ov020_0224068c(int player, int slot, int index);
extern void func_ov020_0224dcf4(int player, int id, int (*filter)(int player, int slot, int index));
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222c5a4(int (*filter)(int player, int slot, int index));
extern void func_ov020_021d4d9c(int player, Ov020CardWord *card, int a);
extern int Ov020_TributeOwnSlot(int player, int slot);

int func_ov020_0223f384(void) {
    char text[0x100];

    switch (data_ov020_0227f840.phase) {
    case 0:
        if (gOv020_PlayerTypes[data_ov020_0227f840.player] == 1) {
            func_ov020_0224dcf4(data_ov020_0227f840.player, data_ov020_0227f840.card, func_ov020_0224068c);
        } else {
            Ov020_FormatText(text, 0xd3, Card_GetName(data_ov020_0227c77c[data_ov020_0227f840.count]));
            Ov020_ShowPrompt(data_ov020_0227f840.player, (int)text);
            func_ov020_0222c5a4(func_ov020_0224068c);
        }
        data_ov020_0227f840.phase++;
        return 0;
    case 1:
        if (Ov020_IsTargetPicked() != 0) {
            int player = data_ov020_0228204c.selectedPlayer;
            int area = data_ov020_0228204c.selectedArea;
            int index = data_ov020_0228204c.selectedIndex;

            if (area == 11) {
                func_ov020_021d4d9c(player, Ov020_GetCardWord(player, 11, index), 0);
            } else {
                Ov020_TributeOwnSlot(player, area + index);
            }
            data_ov020_0227f840.count++;
            if (data_ov020_0227f840.count < 3) {
                data_ov020_0227f840.phase--;
                return 0;
            }
            data_ov020_0227f840.phase++;
            return 0;
        }
        data_ov020_0227f840.phase--;
        return 0;
    case 2:
        data_ov020_0227f840.count = 0;
        return 1;
    }
    return 0;
}
