/* Interior labels at the same member of each duel slot. */
#ifndef GAME_OV020_SLOT_ROWS_H_
#define GAME_OV020_SLOT_ROWS_H_

#include "ov020_player.h"

typedef struct {
    u16 faceUp;
    char pad2[sizeof(Ov020Slot) - sizeof(u16)];
} Ov020SlotFace;

typedef struct {
    Ov020SlotFace slots[12];
    char padF0[sizeof(Ov020Player) - 12 * sizeof(Ov020Slot)];
} Ov020FaceUpRow;

#endif
