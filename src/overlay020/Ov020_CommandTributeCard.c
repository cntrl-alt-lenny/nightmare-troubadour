#include "game/ov020_command.h"
#include "game/ov020_player.h"

extern int Ov020_IsScreenCommandBusy(int kind);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Card_IsToken(int id);
extern void func_ov020_021c4e9c(int player, int area, int index);
extern void func_ov020_021c4d74(int player, int area, int value, Ov020CardWord *card);
extern int Ov020_GetBattlePositionAt(int player, int loc, int idx);
extern int Ov020_IsCardVisible(int player, int loc, int idx);

void Ov020_CommandTributeCard(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int area = gOv020_CommandQueue.current.a;
    int removed = gOv020_CommandQueue.current.b;
    Ov020CardWord *card;
    Ov020CardLocation from, to;

    switch (gOv020_CommandQueue.step) {
    case 0:
        if (Ov020_IsScreenCommandBusy(0x2a) != 0) {
            return;
        }
        gOv020_CommandQueue.step++;
        return;
    case 1:
        Ov020_StartScreenCommand(0x2a, player, area, 0);
        gOv020_CommandQueue.step++;
        gOv020_CommandQueue.remaining = 0;
        return;
    case 2:
        if (Ov020_IsScreenCommandBusy(0x2a) != 0) {
            return;
        }
        gOv020_CommandQueue.step++;
        return;
    case 3:
        card = Ov020_GetCardWord(player, area, 0);
        card->fromEarlierTurn = 0;
        card->battleDestructionMark = 0;
        card->destroyed = 0;
        card->opposingEffect = 0;
        if (player == card->player && area < 5 && removed == 0 && Card_IsToken(card->id) == 0) {
            Ov020_GetSlot(player, 0xb)->flags |= 0x1000000;
        }
        Ov020_CopyCardWord(&gOv020_MovingCard, card);
        from.player = (u16)player;
        from.area = (u16)area;
        from.index = 0;
        from.battlePosition = (u16)Ov020_GetSlot(player, area)->battlePosition;
        from.faceUp = (u16)Ov020_GetSlot(player, area)->faceUp;
        to.player = (u16)gOv020_CommandQueue.card.player;
        to.area = (u16)(removed ? 0xf : 0xe);
        to.index = 1;
        func_ov020_021c4e9c(from.player, from.area, from.index);
        func_ov020_021c4d74(to.player, to.area, removed ? 0 : to.index, &gOv020_MovingCard);
        to.battlePosition = (u16)Ov020_GetBattlePositionAt(to.player, to.area, to.index);
        to.faceUp = (u16)Ov020_IsCardVisible(to.player, to.area, to.index);
        Ov020_StartScreenCommand(0x19, gOv020_CommandQueue.card.id, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    default:
        gOv020_CommandQueue.active = 0;
        return;
    }
}
