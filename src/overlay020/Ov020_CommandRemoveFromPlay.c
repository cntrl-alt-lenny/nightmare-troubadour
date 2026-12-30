#include "game/ov020_command.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_player_fields.h"

extern u32 Ov020_FindCard(u32 copy);
extern int Ov020_FindInGrave(int player, int idx);
extern void Ov020_MoveGraveCopyToEnd(int player, int copy);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern int Ov020_GetRawCardIdAt(int player, int slot, int index);
extern void Ov020_AddToDuelRecord(int id, int amount);
extern int Ov020_GetBattlePositionAt(int player, int area, int index);
extern int Ov020_IsCardVisible(int player, int area, int index);
extern void func_ov020_021c4e9c(int player, int area, int index);
extern void func_ov020_021c4d74(int player, int area, int value, Ov020CardWord *card);

void Ov020_CommandRemoveFromPlay(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int area = gOv020_CommandQueue.current.a & 0xff;
    int copy = area > 10 ? (gOv020_CommandQueue.current.a >> 8) & 0xff : 0;
    int index = area <= 10 ? (gOv020_CommandQueue.current.a >> 8) & 0xff
                           : (u16)(Ov020_FindCard(copy) >> 16);
    int flags = gOv020_CommandQueue.current.b;
    int opposing = flags & 1;
    int marks = (((flags & 0x20) ? 1 : 0) << 1) | ((flags & 0x10) ? 1 : 0);
    Ov020CardLocation from, to;

    switch (gOv020_CommandQueue.step) {
    case 0:
        if (area == 14 &&
            gOv020_Duel_GraveCount[player & 1].value - 1 != Ov020_FindInGrave(player, copy)) {
            Ov020_MoveGraveCopyToEnd(player, (u16)copy);
            Ov020_StartScreenCommand(0x16, player, area, Ov020_GetCopyCardId(copy));
        }
        gOv020_CommandQueue.step++;
        return;
    case 1: {
        int cardId;

        if (Ov020_IsScreenCommandBusy(0x16) != 0) {
            return;
        }
        cardId = Ov020_GetRawCardIdAt(player, area, index);
        if (cardId != 0) {
            Ov020_StartScreenCommand(0x20, player, (u16)((u8)area | ((u8)index << 8)), cardId);
        } else {
            gOv020_CommandQueue.active = 0;
        }
        gOv020_CommandQueue.step++;
        return;
    }
    case 2: {
        Ov020CardWord *card;
        int value;

        if (Ov020_IsScreenCommandBusy(0x20) != 0) {
            return;
        }
        card = Ov020_GetCardWord(player, area, index);
        card->opposingEffect = opposing;
        card->destroyed = 0;
        card->battleDestructionMark = 0;
        card->fromEarlierTurn = 0;
        card->moveMarks = marks;
        card->used = 0;
        Ov020_CopyCardWord(&gOv020_MovingCard, card);
        if (player == (gOv020_DuelInfo.localPlayer ^ 1) && opposing != 0) {
            Ov020_AddToDuelRecord(0x10, 1);
        }
        from.player = (u16)player;
        from.area = (u16)area;
        from.index = (u16)index;
        from.battlePosition = (u16)Ov020_GetBattlePositionAt(player, area, index);
        from.faceUp = (u16)Ov020_IsCardVisible(player, area, index);
        to.player = (u16)gOv020_CommandQueue.card.player;
        to.area = 15;
        to.index = (u16)gOv020_RemovedCounts[to.player & 1].value;
        func_ov020_021c4e9c(from.player, from.area, index);
        value = 0;
        if (flags & 0x80) {
            value = 0x80;
        }
        if (flags & 0x40) {
            u8 origin = area & 15;
            u8 position = (player | ((from.battlePosition << 2) | (from.faceUp << 1))) & 15;

            value = (u16)(0x40 | ((u8)((origin << 4) | position) << 8));
        }
        func_ov020_021c4d74(to.player, to.area, value, &gOv020_MovingCard);
        to.battlePosition = (u16)Ov020_GetBattlePositionAt(to.player, to.area, to.index);
        to.faceUp = (u16)Ov020_IsCardVisible(to.player, to.area, to.index);
        Ov020_StartScreenCommand(0x19, gOv020_CommandQueue.card.id, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    }
    case 3:
        if (opposing != 0 && area + index <= 10) {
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
