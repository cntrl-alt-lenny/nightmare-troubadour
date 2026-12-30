#include "game/ov020_command.h"
#include "game/ov020_duel.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_player_fields.h"

extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern void Ov020_AddToDuelRecord(int id, int amount);
extern void func_ov020_021c4e9c(int player, int area, int index);
extern void func_ov020_021c4d74(int player, int area, int value, Ov020CardWord *card);

void Ov020_CommandSendDeckTop(void) {
    int player;
    int removeFromPlay;
    u16 opposing;
    u16 count;
    Ov020CardWord *card;
    Ov020CardLocation from, to;

    player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    count = gOv020_CommandQueue.current.a;
    removeFromPlay = gOv020_CommandQueue.current.b;
    opposing = gOv020_CommandQueue.current.c;
    switch (gOv020_CommandQueue.step) {
    case 0:
        gOv020_CommandQueue.remaining = count;
        if (count == 0) {
            gOv020_CommandQueue.active = 0;
        } else {
            gOv020_CommandQueue.step++;
        }
        return;
    case 1:
        if (gOv020_Duel_DeckCount[player & 1].value == 0) {
            gOv020_CommandQueue.active = 0;
            return;
        }
        if (removeFromPlay) {
            Ov020_StartScreenCommand(0x20, player, 0xd, gOv020_Duel.players[player & 1].deck[0].id);
        }
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (Ov020_IsScreenCommandBusy(0x20)) {
            return;
        }
        card = Ov020_GetCardWord(player, 0xd, 0);
        card->fromEarlierTurn = 0;
        card->opposingEffect = opposing;
        Ov020_CopyCardWord(&gOv020_MovingCard, card);
        if (player == (gOv020_DuelInfo.localPlayer ^ 1) && opposing) {
            Ov020_AddToDuelRecord(0x12, 1);
            if (removeFromPlay) {
                Ov020_AddToDuelRecord(0x10, 1);
            }
        }
        from.player = player;
        from.area = 0xd;
        from.index = 0;
        from.battlePosition = 0;
        from.faceUp = 1;
        to.player = gOv020_CommandQueue.card.player;
        to.area = removeFromPlay ? 0xf : 0xe;
        to.index = 1;
        to.battlePosition = 0;
        to.faceUp = 1;
        func_ov020_021c4e9c(from.player, from.area, from.index);
        func_ov020_021c4d74(to.player, to.area, removeFromPlay ? 0 : to.index, &gOv020_MovingCard);
        if (removeFromPlay) {
            Ov020_StartScreenCommand(0x19, gOv020_CommandQueue.card.id, *(u16 *)&from, *(u16 *)&to);
        } else {
            Ov020_StartScreenCommand(0x18, gOv020_CommandQueue.card.id, *(u16 *)&from, *(u16 *)&to);
        }
        gOv020_CommandQueue.step++;
        return;
    case 3:
        if (--gOv020_CommandQueue.remaining) {
            gOv020_CommandQueue.step--;
        } else {
            gOv020_CommandQueue.step++;
        }
        return;
    default:
        gOv020_CommandQueue.active = 0;
        return;
    }
}
