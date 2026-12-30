#include "game/ov020_command.h"
#include "game/ov020_player.h"

extern u32 Ov020_FindCard(u32 copy);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void Ov020_CommandSendScreen21(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int area;
    int copy;
    u32 location;
    int index;

    copy = gOv020_CommandQueue.current.b;
    area = gOv020_CommandQueue.current.a;
    location = Ov020_FindCard(copy);
    index = 0;
    switch (gOv020_CommandQueue.step) {
    case 0:
        if (area == 11 || area >= 16) {
            gOv020_CommandQueue.active = 0;
            return;
        }
        if (player == (location & 0xff) && area == (((u16)location >> 8) & 0xff)) {
            index = (u16)(location >> 16);
        } else if (area <= 10) {
            if (Ov020_GetSlot(player, area)->card.id == 0) {
                gOv020_CommandQueue.active = 0;
                return;
            }
        }
        if (area == 14 && Ov020_GetCopyCardId(copy) == 0x1571) {
            u32 *word = Ov020_GetCardWordByCopy(copy);
            *word &= ~0x20000;
        }
        Ov020_StartScreenCommand(0x22, player, area, index);
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x22) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
