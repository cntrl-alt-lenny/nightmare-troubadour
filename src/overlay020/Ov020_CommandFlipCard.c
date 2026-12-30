#include "game/ov020_command.h"
#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

extern void func_ov020_021ca198(int player, int slot, int bit, int enabled);
extern void func_ov020_021bd198(int player, int slot);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void Ov020_CommandFlipCard(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.current.a;
    Ov020Slot *entry = Ov020_GetSlot(player, slot);
    int cardId = Ov020_GetSlot(player, slot)->card.id;
    int displayedFace = gOv020_CommandQueue.current.b;
    int flags = gOv020_CommandQueue.current.c;
    int battle = flags & 1;
    int summon = flags & 2;
    int activation = flags & 4;
    int display = flags & 8;

    if (cardId == 0) {
        gOv020_CommandQueue.active = 0;
        return;
    }
    switch (gOv020_CommandQueue.step) {
    case 0:
        if (battle != 0) {
            Ov020_StartScreenCommand(0x44, player, cardId, 0);
        }
        if (activation != 0) {
            Ov020_StartScreenCommand(0x44, player, cardId, 1);
        }
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x44) != 0) {
            return;
        }
        if (activation != 0 || summon != 0) {
            func_ov020_021ca198(player, slot, 1, 1);
        }
        if (display != 0) {
            Ov020_StartScreenCommand(0x1b, player, slot,
                    (u16)((u8)displayedFace | ((u8)entry->battlePosition << 8)) | 0x10000);
        } else {
            Ov020_StartScreenCommand(0x1b, player, slot,
                    ((u16)(summon != 0 ? 0 : 1) << 16) |
                    (u16)((u8)(1 - entry->faceUp) | ((u8)entry->battlePosition << 8)));
        }
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (Ov020_IsScreenCommandBusy(0x1b) != 0) {
            return;
        }
        if (display == 0) {
            entry->faceUp = entry->faceUp == 0 ? 1 : 0;
            if (entry->faceUp != 0) {
                entry->serial = data_ov020_0228204c.serial++;
            } else {
                func_ov020_021bd198(player, slot);
            }
            if (slot <= 4) {
                func_ov020_021ca198(player, slot, 0x12, entry->faceUp);
            }
        }
        if (activation != 0) {
            Ov020_StartScreenCommand(0x40, player, cardId, 0);
        }
        gOv020_CommandQueue.step++;
        return;
    case 3:
        if (Ov020_IsScreenCommandBusy(0x40) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
