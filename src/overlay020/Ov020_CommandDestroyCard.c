#include "game/ov020_command.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_player.h"

extern int func_ov020_021bde6c(int player, int copy);
extern int func_ov020_021bdde0(int player, int copy);
extern int Ov020_FindInHand(int player, int copy);
extern int Ov020_GetRawCardIdAt(int player, int slot, int index);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern int Card_IsToken(int id);
extern void Ov020_AddToDuelRecord(int id, int amount);
extern int Ov020_GetBattlePositionAt(int player, int loc, int idx);
extern int Ov020_IsCardVisible(int player, int loc, int idx);
extern void func_ov020_021c4e9c(int player, int area, int index);
extern void func_ov020_021c4d74(int player, int area, int value, Ov020CardWord *card);

void Ov020_CommandDestroyCard(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int area = gOv020_CommandQueue.current.a & 0xff;
    int index = (gOv020_CommandQueue.current.a >> 8) & 0xff;
    int removeFromPlay = gOv020_CommandQueue.current.b;
    int opposing = gOv020_CommandQueue.current.c & 1;
    int skipCheck = gOv020_CommandQueue.current.c & 8;
    Ov020CardLocation from, to;

    switch (area) {
    case 13:
        index = func_ov020_021bde6c(player, index);
        break;
    case 12:
        index = func_ov020_021bdde0(player, index);
        break;
    case 11:
        index = Ov020_FindInHand(player, index);
        break;
    }
    switch (gOv020_CommandQueue.step) {
    case 0:
        gOv020_CommandQueue.step++;
        return;
    case 1: {
        int cardId = Ov020_GetRawCardIdAt(player, area, index);

        if (cardId) {
            Ov020_StartScreenCommand(0x1e, player, (u16)((u8)area | ((u8)index << 8)), cardId);
        } else {
            gOv020_CommandQueue.active = 0;
        }
        gOv020_CommandQueue.step++;
        return;
    }
    case 2: {
        Ov020CardWord *card;

        if (Ov020_IsScreenCommandBusy(0x1e)) {
            return;
        }
        card = Ov020_GetCardWord(player, area, index);
        card->opposingEffect = opposing;
        card->destroyed = 1;
        card->battleDestructionMark = 0;
        card->fromEarlierTurn = 0;
        if (skipCheck) {
            card->marked = 0;
        }
        if (player == card->player && area < 5 && removeFromPlay == 0 && skipCheck == 0 &&
            !Card_IsToken(card->id)) {
            Ov020_GetSlot(player, 0xb)->flags |= 0x1000000;
        }
        Ov020_CopyCardWord(&gOv020_MovingCard, card);
        if (player == (gOv020_DuelInfo.localPlayer ^ 1) && opposing) {
            Ov020_AddToDuelRecord(5, 1);
            if (removeFromPlay && !Card_IsToken(card->id)) {
                Ov020_AddToDuelRecord(0x10, 1);
            }
        }
        from.player = (u16)player;
        from.area = (u16)area;
        from.index = (u16)index;
        from.battlePosition = (u16)Ov020_GetBattlePositionAt(player, area, index);
        from.faceUp = (u16)Ov020_IsCardVisible(player, area, index);
        to.player = (u16)gOv020_CommandQueue.card.player;
        to.area = (u16)(removeFromPlay ? 0xf : 0xe);
        to.index = 1;
        func_ov020_021c4e9c(from.player, from.area, index);
        func_ov020_021c4d74(to.player, to.area, removeFromPlay ? 0 : to.index,
                            &gOv020_MovingCard);
        to.battlePosition = (u16)Ov020_GetBattlePositionAt(to.player, to.area, to.index);
        to.faceUp = (u16)Ov020_IsCardVisible(to.player, to.area, to.index);
        Ov020_StartScreenCommand(0x19, gOv020_CommandQueue.card.id, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    }
    case 3:
        if (opposing && area + index <= 10) {
            Ov020_StartScreenCommand(0x47, player, gOv020_CommandQueue.card.id, 0);
        }
        gOv020_CommandQueue.step++;
        return;
    case 4:
        if (Ov020_IsScreenCommandBusy(0x47) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
