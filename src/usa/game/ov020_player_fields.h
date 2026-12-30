/* Interior labels in the duel players. Each row advances by one player. */
#ifndef GAME_OV020_PLAYER_FIELDS_H_
#define GAME_OV020_PLAYER_FIELDS_H_

#include "game/types.h"
#include "../game/ov020_player.h"

typedef struct {
    union {
        u32 value;
        int signedValue;
    };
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

extern Ov020PlayerWord data_ov020_0227ec8c[];
extern Ov020PlayerWord data_ov020_0227ec90[];
extern Ov020PlayerWord data_ov020_0227ec94[];
extern Ov020PlayerWord data_ov020_0227ec98[];
extern Ov020PlayerWord data_ov020_0227ec9c[];
extern Ov020PlayerWord data_ov020_0227eca0[];

/* Player 0's removedValues, followed at the player stride by player 1's. */
typedef struct {
    u16 values[96];
    char padC0[sizeof(Ov020Player) - 96 * sizeof(u16)];
} Ov020RemovedValues;

extern Ov020RemovedValues data_ov020_0227f378[];

#endif
