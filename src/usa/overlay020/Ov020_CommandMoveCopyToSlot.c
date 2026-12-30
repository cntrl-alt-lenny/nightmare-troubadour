#include "game/ov020_areas.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_command.h"
#include "../game/ov020_piles.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_screen.h"
#include "../game/ov020_screen_command.h"
#include "../game/ov020_slot_stats.h"

extern int func_ov020_02255320(int command, int first, int second, int third);

extern void func_ov020_021c2cb8(int player, int area, int value, Ov020CardWord *card);
extern void func_ov020_021c2de0(int player, int area, int index);

/* Moves a card copy to a slot. A Graveyard or removed card is first brought to the top of its
 * pile. */
void Ov020_CommandMoveCopyToSlot(void) {
    Ov020MoveLocation source;
    Ov020MoveLocation target;
    Ov020CardLocation from;
    Ov020CardLocation to;
    int player;
    int area;
    int copy;
    int index;
    int targetPlayer;
    int targetArea;
    int targetIndex;
    int faceUp;
    int battlePosition;
    Ov020CardWord *card;

    source = COMMAND.source;
    player = source.player;
    area = source.area;
    copy = source.index;
    index = (u16)(Ov020_FindCard(copy) >> 16);
    target = COMMAND.destination;
    targetPlayer = target.player;
    targetArea = target.area;
    targetIndex = target.index;
    faceUp = (u8)COMMAND.c;
    battlePosition = (u8)(COMMAND.c >> 8);

    switch (COMMAND_QUEUE.step) {
    case 0:
        if (area == GRAVE && Ov020_FindInGrave(player, copy) != gOv020_Duel_GraveCount[player & 1].value - 1) {
            Ov020_MoveGraveCopyToEnd(player, (u16)copy);
            func_ov020_02255320(SCREEN_REORDER_PILE, player, area, Ov020_GetCopyCardId(copy));
        }
        if (area == REMOVED && Ov020_FindInRemoved(player, copy) != gOv020_RemovedCounts[player & 1].value - 1) {
            Ov020_MoveRemovedCopyToEnd(player, (u16)copy);
            func_ov020_02255320(SCREEN_REORDER_PILE, player, area, Ov020_GetCopyCardId(copy));
        }
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov020_IsScreenCommandBusy(SCREEN_REORDER_PILE)) {
            return;
        }
        card = Ov020_GetCardWord(player, area, index);
        card->opposingEffect = 0;
        card->destroyed = 0;
        card->battleDestructionMark = 0;
        card->fromEarlierTurn = 0;
        card->used = 0;
        Ov020_CopyCardWord(&gOv020_MovingCard, card);
        from.player = player;
        from.area = area;
        from.index = index;
        from.battlePosition = Ov020_GetBattlePositionAt(from.player, from.area, from.index);
        from.faceUp = Ov020_IsCardVisible(from.player, from.area, from.index);
        to.player = targetPlayer;
        to.area = targetArea + targetIndex;
        to.index = 0;
        to.battlePosition = battlePosition;
        to.faceUp = faceUp;
        func_ov020_021c2de0(from.player, from.area, from.index);
        func_ov020_021c2cb8(to.player, to.area, (u16)((u8)faceUp | ((u8)battlePosition << 8)), &gOv020_MovingCard);
        func_ov020_02255320(0x18, COMMAND_QUEUE.card.id, *(u16 *)&from, *(u16 *)&to);
        COMMAND_QUEUE.step++;
        break;
    case 2:
        COMMAND_QUEUE.active = 0;
        break;
    }
}
