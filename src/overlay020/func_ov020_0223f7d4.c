#include "game/ov020_player_types.h"
#include "game/ov020_shared.h"
#include "game/ov020_turn_view.h"

typedef int (*TargetFilter)(int player, int area, int index);
extern void func_ov020_0224dcf4(int player, int cardId, TargetFilter filter);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222c5a4(TargetFilter filter);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int func_ov020_02240cc4(int player, int area, int index);

int func_ov020_0223f7d4(void) {
    char message[256];
    char buffer[256];

    switch (data_ov020_0227f840.phase) {
    case 0:
        if (gOv020_PlayerTypes[data_ov020_0227f840.player] == 1) {
            func_ov020_0224dcf4(data_ov020_0227f840.player, data_ov020_0227f840.card, func_ov020_02240cc4);
        } else {
            Ov020_FormatText(buffer, 0xd1, Card_GetName(data_ov020_0227f840.card));
            Ov020_FormatText(message, (int)buffer, Card_GetName(0x10bc));
            Ov020_ShowPrompt(data_ov020_0227f840.player, (int)message);
            func_ov020_0222c5a4(func_ov020_02240cc4);
        }
        data_ov020_0227f840.phase++;
        return 0;
    case 1: {
        int player;
        int slot;
        if (!Ov020_IsTargetPicked()) {
            return -1;
        }
        player = data_ov020_0228204c.selectedPlayer;
        slot = data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex;
        Ov020_StartScreenCommand(0x28, player, slot, 0);
        data_ov020_0227f840.count = 1;
        data_ov020_0227f840.unkC[0] = (u8)player | ((u8)slot << 8);
        return 1;
    }
    }
    return 0;
}
