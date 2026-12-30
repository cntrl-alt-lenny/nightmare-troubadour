#ifndef GAME_OV020_DUEL_INFO_H_
#define GAME_OV020_DUEL_INFO_H_

#include "deck_cards.h"

typedef struct {
    int randomSeed;
    int localPlayer;
    int playerType[2];
    int startingPlayer;             /* 0x10: as gSharedState.firstPlayer */
    union { char pad14[0x210]; DeckCards startingDecks[2]; };
    int winner;
    int result;
} Ov020DuelInfo;

extern Ov020DuelInfo gOv020_DuelInfo;

#endif
