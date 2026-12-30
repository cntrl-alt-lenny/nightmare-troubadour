#include "game/ov020_command.h"
#include "game/ov020_player.h"

extern int Card_IsMonster(int id);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void Ov020_CommandShowActiveCardEffects(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int cardId = gOv020_CommandQueue.current.a;
    int bothPlayers = gOv020_CommandQueue.current.b;
    int side, i, count, start, end;

    switch (gOv020_CommandQueue.step) {
    case 0:
        if (Card_IsMonster(cardId) != 0) {
            Ov020_StartScreenCommand(0x40, player, cardId, 0);
        }
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x40) != 0) {
            return;
        }
        count = 0;
        if (Card_IsMonster(cardId) != 0) {
            start = 0;
            end = 4;
        } else {
            start = 5;
            end = 10;
        }
        for (side = 0; side < 2; side++) {
            if (bothPlayers != 0 || side == player) {
                for (i = start; i <= end; i++) {
                    if (cardId == Ov020_GetSlot(side, i)->card.id &&
                            (Ov020_GetSlot(side, i)->faceUp &
                                    ~((Ov020_GetSlot(side, i)->flags >> 5) & 1) &
                                    ~((Ov020_GetSlot(side, i)->flags >> 1) & 1))) {
                        Ov020_StartScreenCommand(0x21, side, i, cardId);
                        count++;
                    }
                }
            }
        }
        if (count == 0) {
            Ov020_StartScreenCommand(0x21, side, -1, cardId);
        }
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (Ov020_IsScreenCommandBusy(0x21) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
