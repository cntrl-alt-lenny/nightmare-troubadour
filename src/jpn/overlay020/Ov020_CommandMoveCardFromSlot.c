#include "../game/ov020_duel.h"
#include "../game/ov020_command.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_player_fields.h"

extern int Card_IsToken(int id);
extern void Ov020_AddToDuelRecord(int id, int amount);
extern int Ov020_GetBattlePositionAt(int player, int loc, int idx);
extern int Ov020_IsCardVisible(int player, int loc, int idx);
extern void func_ov020_021c2c9c(int player, int area, int index);
extern void func_ov020_021c2b74(int player, int area, int value, Ov020CardWord *card);
extern int func_ov020_02255098(int kind, int a, int b, int c);

void Ov020_CommandMoveCardFromSlot(void) {
    Ov020CardLocation src, dst;
    int player;
    int index;
    int targetPlayer;
    int targetArea;
    int targetIndex;
    int flags;
    Ov020CardWord *card;
    int area;
    int moveMarks;
    int opposing;
    int placement;
    Ov020CardLocation from, to;

    src = gOv020_CommandQueue.current.placement;
    player = src.player;
    area = src.area;
    index = src.index;
    dst = gOv020_CommandQueue.current.handPlacement;
    targetPlayer = dst.player;
    targetArea = dst.area;
    targetIndex = dst.index;
    flags = gOv020_CommandQueue.current.c;
    moveMarks = (((flags & 0x20) ? 1 : 0) << 1) | ((flags & 0x10) ? 1 : 0);
    if (area + index <= 10) {
        area += index;
        index = 0;
    }
    switch (gOv020_CommandQueue.step) {
    case 0:
        card = Ov020_GetCardWord(player, area, index);
        opposing = flags & 1;
        card->opposingEffect = opposing ? 1 : 0;
        card->destroyed = 0;
        card->battleDestructionMark = 0;
        card->fromEarlierTurn = 0;
        card->moveMarks = moveMarks;
        if (player == targetPlayer && area < 5 && targetArea == 14 && !(flags & 8) &&
            !Card_IsToken(card->id)) {
            Ov020_GetSlot(player, 11)->flags |= 0x1000000;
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
        if (player == (gOv020_DuelInfo.localPlayer ^ 1) && opposing) {
            if (targetArea == 15 && !Card_IsToken(card->id)) {
                Ov020_AddToDuelRecord(0x10, 1);
            }
            if (targetArea == 11) {
                Ov020_AddToDuelRecord(0x13, 1);
            }
        }
        switch (targetArea) {
        case 13:
            if (targetIndex > 0) {
                targetIndex = gOv020_Duel_DeckCount[targetPlayer & 1].value;
            }
            break;
        case 12:
            if (targetIndex > 0) {
                targetIndex = gOv020_ExtraCounts[targetPlayer & 1].value;
            }
            break;
        case 14:
            if (targetIndex > 0) {
                targetIndex = gOv020_Duel_GraveCount[targetPlayer & 1].value;
            }
            break;
        case 15:
            if (targetIndex > 0) {
                targetIndex = gOv020_RemovedCounts[targetPlayer & 1].value;
            }
            break;
        case 11:
            targetIndex = gOv020_HandCounts[targetPlayer & 1].value;
            Ov020_SetPlayerFlag(targetPlayer, 2, 1);
            break;
        }
        from.player = (u16)player;
        from.area = (u16)area;
        from.index = (u16)index;
        from.battlePosition = (u16)Ov020_GetBattlePositionAt(from.player, from.area, from.index);
        from.faceUp = (u16)Ov020_IsCardVisible(from.player, from.area, from.index);
        to.player = (u16)targetPlayer;
        to.area = (u16)targetArea;
        to.index = (u16)targetIndex;
        func_ov020_021c2c9c(from.player, from.area, from.index);
        placement = targetArea == 15 ? 0 : to.index;
        if (flags & 0x40) {
            int previousState = ((from.battlePosition << 2) | (from.faceUp << 1)) | player;

            placement = (u16)(0x40 | ((u8)(((u8)(area & 15) << 4) | (u8)(previousState & 15)) << 8));
        }
        func_ov020_021c2b74(to.player, to.area, placement, &gOv020_MovingCard);
        to.battlePosition = (u16)Ov020_GetBattlePositionAt(to.player, to.area, to.index);
        to.faceUp = (u16)Ov020_IsCardVisible(to.player, to.area, to.index);
        func_ov020_02255098(0x18, gOv020_CommandQueue.card.id, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    case 1:
        gOv020_CommandQueue.active = 0;
        return;
    }
}
