#include "game/ov020_command.h"
#include "game/ov020_player_fields.h"

extern u32 Ov020_FindCard(u32 copy);
extern int Ov020_CountInGraveByExactId(int side, u32 id);
extern void Ov020_MoveGraveCopyToEnd(int player, u16 idx);
extern void Ov020_MoveRemovedCopyToEnd(int player, u16 idx);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern int Card_IsMonster(int id);
extern int Ov020_GetRawCardIdAt(int player, int slot, int index);

void Ov020_CommandCardActivation(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int cardId = gOv020_CommandQueue.current.a;
    int area = gOv020_CommandQueue.current.b & 0xff;
    int copy = (gOv020_CommandQueue.current.b >> 8) & 0xff;
    int index = gOv020_CommandQueue.current.c;

    if (copy != 0) {
        u32 location = Ov020_FindCard(copy);

        index = -1;
        if ((location & 0xff) == player && (((u16)location >> 8) & 0xff) == area) {
            index = (u16)(location >> 16);
        }
    } else if (area == 14) {
        if (Ov020_CountInGraveByExactId(player, (u16)cardId) == 0) {
            index = -1;
        }
    }

    switch (gOv020_CommandQueue.step) {
    case 0:
        if (copy != 0) {
            if (area == 14 && index >= 0 && index != gOv020_Duel_GraveCount[player & 1].value - 1) {
                Ov020_MoveGraveCopyToEnd(player, copy);
                Ov020_StartScreenCommand(0x16, player, area, cardId);
            }
            if (area == 15 && index >= 0 && index != gOv020_RemovedCounts[player & 1].value - 1) {
                Ov020_MoveRemovedCopyToEnd(player, copy);
                Ov020_StartScreenCommand(0x16, player, area, cardId);
            }
        }
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x16) != 0) {
            return;
        }
        if (Card_IsMonster(cardId) != 0) {
            Ov020_StartScreenCommand(0x40, player, cardId, 0);
        }
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (Ov020_IsScreenCommandBusy(0x40) != 0) {
            return;
        }
        if (index < 0 || (area <= 10 && Ov020_GetRawCardIdAt(player, area, index) == 0)) {
            Ov020_StartScreenCommand(0x21, player, -1, cardId);
        } else {
            Ov020_StartScreenCommand(0x21, player, (u16)((u8)area | ((u8)index << 8)), cardId);
        }
        gOv020_CommandQueue.step++;
        return;
    case 3:
        if (Ov020_IsScreenCommandBusy(0x21) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
