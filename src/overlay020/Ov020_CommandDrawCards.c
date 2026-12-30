#include "game/ov020_areas.h"
#include "game/ov020_command.h"
#include "game/ov020_duel.h"
#include "game/ov020_piles.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_slot_stats.h"

/* failedDraw of the first player */
extern Ov020PlayerWord data_ov020_0228106c[];
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void Ov020_CommandDrawCards(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    Ov020CardLocation from, to;

    switch (gOv020_CommandQueue.step) {
    case 0:
        if (gOv020_CommandQueue.current.b == 0) {
            gOv020_CommandQueue.active = 0;
            return;
        }
        gOv020_CommandQueue.step++;
        if (gOv020_Duel_DeckCount[player & 1].value != 0) {
            return;
        }
        data_ov020_0228106c[player & 1].value = 1;
        gOv020_CommandQueue.active = 0;
        return;
    case 1:
        Ov020_CopyCardWord(&gOv020_MovingCard, &gOv020_Duel.players[player & 1].deck[0]);
        Ov020_MoveDeckTopToHand(player);
        from.player = (u16)player;
        to.player = (u16)player;
        from.area = DECK;
        to.area = HAND;
        from.index = 0;
        to.index = (u16)(gOv020_HandCounts[player & 1].value - 1);
        to.battlePosition = 0;
        from.battlePosition = 0;
        from.faceUp = 0;
        to.faceUp = (u16)Ov020_IsCardVisible(to.player, to.area, to.index);
        Ov020_StartScreenCommand(0x18, gOv020_CommandQueue.card.id, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (--gOv020_CommandQueue.current.b != 0) {
            gOv020_CommandQueue.step--;
            return;
        }
        break;
    }
    if ((gOv020_Duel.flags >> 2) & 1) {
        Ov020_SetPlayerFlag(player, 2, 1);
    }
    gOv020_CommandQueue.active = 0;
}
