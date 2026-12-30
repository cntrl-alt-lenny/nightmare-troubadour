#include "game/ov020_command.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_player_fields.h"

extern u32 Ov020_FindCard(u32 copy);
extern int Ov020_FindInGrave(int player, int idx);
extern void Ov020_MoveGraveCopyToEnd(int player, int copy);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_FindInRemoved(int player, int idx);
extern void Ov020_MoveRemovedCopyToEnd(int player, u16 idx);
extern int Ov020_IsScreenCommandBusy(int kind);
extern void Ov020_AddToDuelRecord(int id, int amount);
extern int Ov020_GetBattlePositionAt(int player, int area, int index);
extern int Ov020_IsCardVisible(int player, int area, int index);
extern void func_ov020_021c4e9c(int player, int area, int index);
extern void func_ov020_021c4d74(int player, int area, int value, Ov020CardWord *card);

void Ov020_CommandMoveCopy(void) {
    Ov020MoveLocation src = gOv020_CommandQueue.current.source;
    int player = src.player;
    int area = src.area;
    u32 copy = src.index;
    u32 location = Ov020_FindCard(copy);
    Ov020MoveLocation dst = gOv020_CommandQueue.current.destination;
    int index = (u16)(location >> 16);
    int targetPlayer = dst.player;
    int targetArea = dst.area;
    int targetIndex = dst.index;
    u16 flags = gOv020_CommandQueue.current.c;
    Ov020CardLocation from;
    Ov020CardLocation to;
    Ov020CardWord *card;
    int placement;

    switch (gOv020_CommandQueue.step) {
    case 0:
        if (area == 14) {
            if (gOv020_Duel_GraveCount[player & 1].value - 1 != Ov020_FindInGrave(player, copy)) {
                Ov020_MoveGraveCopyToEnd(player, (u16)copy);
                Ov020_StartScreenCommand(0x16, player, area, Ov020_GetCopyCardId(copy));
            }
        }
        if (area == 15) {
            if (gOv020_RemovedCounts[player & 1].value - 1 != Ov020_FindInRemoved(player, copy)) {
                Ov020_MoveRemovedCopyToEnd(player, copy);
                Ov020_StartScreenCommand(0x16, player, area, Ov020_GetCopyCardId(copy));
            }
        }
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x16)) {
            return;
        }
        if ((location & 0xff) != player || (((u16)location >> 8) & 0xff) != area) {
            gOv020_CommandQueue.active = 0;
            return;
        }
        card = Ov020_GetCardWord(player, area, index);
        card->opposingEffect = (flags & 1) ? 1 : 0;
        card->destroyed = 0;
        card->battleDestructionMark = 0;
        card->fromEarlierTurn = 0;
        if (area == 11) {
            card->moveMarks = (((flags & 0x20) ? 1 : 0) << 1) | ((flags & 0x10) ? 1 : 0);
        }
        switch (targetArea) {
        case 11:
        case 12:
        case 13:
            card->marked = 0;
            card->moveMarks = 0;
            card->used = 0;
            break;
        }
        Ov020_CopyCardWord(&gOv020_MovingCard, card);
        if (targetArea == 11) {
            targetIndex = gOv020_HandCounts[targetPlayer & 1].value;
        }
        if (player == (gOv020_DuelInfo.localPlayer ^ 1) && (flags & 1)) {
            if (targetArea == 15) {
                Ov020_AddToDuelRecord(0x10, 1);
            }
            if (area == 11) {
                Ov020_AddToDuelRecord(0x11, 1);
            }
        }
        from.player = (u16)player;
        from.area = (u16)area;
        from.index = (u16)index;
        from.battlePosition = (u16)Ov020_GetBattlePositionAt(from.player, from.area, from.index);
        from.faceUp = (u16)Ov020_IsCardVisible(from.player, from.area, from.index);
        to.player = (u16)targetPlayer;
        to.area = (u16)targetArea;
        to.index = (u16)targetIndex;
        func_ov020_021c4e9c(from.player, from.area, index);
        placement = targetArea == 15 ? 0 : to.index;
        if (flags & 0x80) {
            placement = 0x80;
        }
        func_ov020_021c4d74(to.player, to.area, placement, &gOv020_MovingCard);
        to.battlePosition = (u16)Ov020_GetBattlePositionAt(to.player, to.area, to.index);
        to.faceUp = (u16)Ov020_IsCardVisible(to.player, to.area, to.index);
        Ov020_StartScreenCommand(0x18, gOv020_CommandQueue.card.id, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (!Ov020_IsScreenCommandBusy(-1)) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
