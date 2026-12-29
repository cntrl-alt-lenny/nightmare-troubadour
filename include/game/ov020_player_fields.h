/* Interior labels in the duel players. Each row advances by one player. */
#ifndef GAME_OV020_PLAYER_FIELDS_H_
#define GAME_OV020_PLAYER_FIELDS_H_

#include "ov020_slot_rows.h"

typedef struct {
    u32 value;
    char pad4[sizeof(Ov020Player) - sizeof(u32)];
} Ov020PlayerWord;

typedef struct {
    u16 battlePosition;
    char pad2[sizeof(Ov020Slot) - sizeof(u16)];
} Ov020SlotPosition;

typedef struct {
    Ov020SlotPosition slots[12];
    char padF0[sizeof(Ov020Player) - 12 * sizeof(Ov020Slot)];
} Ov020PositionRow;

typedef struct {
    u32 value;
    char pad4[sizeof(Ov020Slot) - sizeof(u32)];
} Ov020SlotWord;

typedef struct {
    Ov020SlotWord cells[12];
    char padF0[sizeof(Ov020Player) - 12 * sizeof(Ov020Slot)];
} Ov020SlotWordRow;

#endif
