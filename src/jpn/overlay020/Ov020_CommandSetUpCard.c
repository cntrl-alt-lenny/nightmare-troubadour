#include "../game/ov020_command.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_player.h"

extern void Ov020_SetDuelRecord(int id, int value);
extern void Ov020_AddToDuelRecord(int id, int amount);
extern void func_ov020_021c7f98(int player, int slot, int bit, int enabled);

void Ov020_CommandSetUpCard(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.current.a;
    int flags = gOv020_CommandQueue.current.b;
    int count = gOv020_CommandQueue.current.c;
    Ov020Slot *card = Ov020_GetSlot(player, slot);
    int marked = flags & 1;

    if (marked) {
        card->card.marked = 1;
        if (player == gOv020_DuelInfo.localPlayer) {
            switch (card->card.id) {
            case 0xfe9:
                Ov020_SetDuelRecord(0x23, 1);
                break;
            case 0x1117:
                Ov020_SetDuelRecord(0x24, 1);
                break;
            case 0x111c:
                Ov020_SetDuelRecord(0x25, 1);
                break;
            case 0x1122:
                Ov020_SetDuelRecord(0x26, 1);
                break;
            case 0x112e:
                Ov020_SetDuelRecord(0x27, 1);
                break;
            case 0x128c:
                Ov020_SetDuelRecord(0x28, 1);
                break;
            case 0x1386:
                Ov020_SetDuelRecord(0x29, 1);
                break;
            case 0x1387:
                Ov020_SetDuelRecord(0x2a, 1);
                break;
            case 0x1388:
                Ov020_SetDuelRecord(0x2b, 1);
                break;
            case 0x138a:
                Ov020_SetDuelRecord(0x2c, 1);
                break;
            case 0x146e:
                Ov020_SetDuelRecord(0x2d, 1);
                break;
            case 0x15b4:
                Ov020_SetDuelRecord(0x2e, 1);
                break;
            case 0x1645:
                Ov020_SetDuelRecord(0x2f, 1);
                break;
            case 0x17ee:
                Ov020_SetDuelRecord(0x30, 1);
                break;
            case 0x183d:
                Ov020_SetDuelRecord(0x31, 1);
                break;
            }
        }
    }
    if (flags & 4) {
        Ov020_GetSlot(player, slot)->flags |= 8;
        Ov020_GetSlot(player, slot)->flags |= 0x20000;
        switch (card->card.id) {
        case 0x1578:
        case 0x1670:
        case 0x1671:
        case 0x1672:
            if (marked) {
                if (player == (gOv020_DuelInfo.localPlayer ^ 1)) {
                    Ov020_AddToDuelRecord(0xa, 1);
                }
                break;
            }
            /* fall through */
        default:
            if (player == gOv020_DuelInfo.localPlayer) {
                Ov020_AddToDuelRecord(0xa, 1);
            }
            break;
        }
    } else {
        Ov020_GetSlot(player, slot)->flags |= 0x10000;
        if (player == gOv020_DuelInfo.localPlayer && count) {
            Ov020_AddToDuelRecord(9, 1);
        }
    }
    func_ov020_021c7f98(player, slot, 1, 0);
    gOv020_CommandQueue.active = 0;
}
