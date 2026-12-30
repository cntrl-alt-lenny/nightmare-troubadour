#include "game/ov020_command.h"
#include "game/ov020_player_fields.h"

extern int Ov020_FindInGrave(int player, int idx);
extern void Ov020_MoveGraveCopyToEnd(int player, u16 idx);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_FindInRemoved(int player, int idx);
extern void Ov020_MoveRemovedCopyToEnd(int player, u16 idx);
extern int Ov020_IsScreenCommandBusy(int kind);
extern int Ov020_FindInHand(int player, int copy);

void Ov020_CommandShowTarget(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int area = gOv020_CommandQueue.current.a;
    int copy = gOv020_CommandQueue.current.b;
    int flag = gOv020_CommandQueue.current.c & 1;
    int handIndex;

    switch (gOv020_CommandQueue.step) {
    case 0:
        if (area == 0xe) {
            if (Ov020_FindInGrave(player, copy) != gOv020_Duel_GraveCount[player & 1].value - 1) {
                Ov020_MoveGraveCopyToEnd(player, copy);
                Ov020_StartScreenCommand(0x16, player, area, Ov020_GetCopyCardId(copy));
            }
        }
        if (area == 0xf) {
            if (Ov020_FindInRemoved(player, copy) != gOv020_RemovedCounts[player & 1].value - 1) {
                Ov020_MoveRemovedCopyToEnd(player, copy);
                Ov020_StartScreenCommand(0x16, player, area, Ov020_GetCopyCardId(copy));
            }
        }
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x16) != 0) {
            return;
        }
        if (area != 0xb) {
            handIndex = 0;
        } else {
            handIndex = Ov020_FindInHand(player, copy);
        }
        Ov020_StartScreenCommand(0x17, (u16)((u8)player | ((u8)flag << 8)), area, handIndex);
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (Ov020_IsScreenCommandBusy(0x17) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
