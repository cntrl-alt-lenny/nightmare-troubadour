#ifndef GAME_OV020_DUEL_INFO_H_
#define GAME_OV020_DUEL_INFO_H_

#include "deck_cards.h"

typedef struct {
    int unk00;
    int localPlayer;
    int playerType[2];
    char unk10[0x1dc];
} Ov020DuelInfo;                    /* 0x1ec bytes */

extern Ov020DuelInfo gOv020_DuelInfo;

#endif
