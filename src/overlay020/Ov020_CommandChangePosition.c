#include "game/ov020_command.h"
#include "game/ov020_player.h"

extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern void func_ov020_021ca198(int player, int slot, int bit, int enabled);
extern void func_ov020_021bd198(int player, int slot);
extern void func_ov020_021bd6a4(int player, int slot, u16 source, int removeAll);

void Ov020_CommandChangePosition(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.current.a;
    int toggleFace = gOv020_CommandQueue.current.b;
    int noSource = gOv020_CommandQueue.current.c;
    Ov020Slot *entry = Ov020_GetSlot(player, slot);

    if ((u16)entry->card.id == 0) {
        gOv020_CommandQueue.active = 0;
        return;
    }
    switch (gOv020_CommandQueue.step) {
    case 0:
        if (noSource != 0 && toggleFace == 0) {
            Ov020_StartScreenCommand(0x43, player, 1 - entry->battlePosition, 0);
        }
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x43) != 0) {
            return;
        }
        if (noSource != 0 && toggleFace != 0) {
            func_ov020_021ca198(player, slot, 1, 1);
        }
        {
            int flag = (noSource == 0 && toggleFace != 0) ? 1 : 0;
            u16 position = (u8)(toggleFace ^ entry->faceUp) | ((u8)(1 - entry->battlePosition) << 8);

            Ov020_StartScreenCommand(0x1b, player, slot, position | ((u16)flag << 16));
        }
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (Ov020_IsScreenCommandBusy(0x1b) != 0) {
            return;
        }
        entry->battlePosition = !entry->battlePosition;
        entry->faceUp ^= toggleFace;
        if (entry->faceUp == 0 && toggleFace != 0) {
            func_ov020_021bd198(player, slot);
        }
        if (entry->battlePosition != 0 && Ov020_GetSlot(player, slot)->card.id == 0x1743) {
            int i;
            int j;

            for (i = 0; i < 2; i++) {
                for (j = 0; j <= 4; j++) {
                    func_ov020_021bd6a4(i, j, (u8)player | ((u8)slot << 8), 1);
                }
            }
        }
        if (toggleFace != 0) {
            func_ov020_021ca198(player, slot, 0x12, entry->faceUp);
        }
        gOv020_CommandQueue.active = 0;
        return;
    }
}
