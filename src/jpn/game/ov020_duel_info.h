#ifndef GAME_OV020_DUEL_INFO_H_
#define GAME_OV020_DUEL_INFO_H_

#include "game/deck_cards.h"

typedef struct {
    int randomSeed;
    int localPlayer;
    int playerType[2];
    int startingPlayer;             /* 0x10: as gSharedState.firstPlayer */
    DeckCards startingDecks[2];
    int winner;                     /* 0x1e4 */
    int result;                     /* 0x1e8 */
} Ov020DuelInfo;                    /* 0x1ec bytes */

extern Ov020DuelInfo gOv020_DuelInfo;

#endif
