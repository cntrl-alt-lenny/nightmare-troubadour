/* Interior labels in the duel players. Each row advances by one player. */
#ifndef GAME_OV020_PLAYER_FIELDS_H_
#define GAME_OV020_PLAYER_FIELDS_H_

#include "game/types.h"
#include "game/ov020_player.h"

typedef struct {
    u32 value;
    char unk04[sizeof(Ov020Player) - sizeof(u32)];
} Ov020PlayerWord;

/* graveCount of the first player */
extern Ov020PlayerWord gOv020_Duel_GraveCount[];
/* handCount of the first player */
extern Ov020PlayerWord gOv020_HandCounts[];
/* extraCount and removedCount of the first player */
extern Ov020PlayerWord gOv020_ExtraCounts[];
extern Ov020PlayerWord gOv020_RemovedCounts[];
/* deckCount of player 0 */
extern Ov020PlayerWord gOv020_Duel_DeckCount[];

#endif
