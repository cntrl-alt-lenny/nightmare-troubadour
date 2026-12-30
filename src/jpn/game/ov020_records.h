#ifndef GAME_OV020_RECORDS_H_
#define GAME_OV020_RECORDS_H_

#include "game/types.h"

/* The original treats IDs below 24 as counters and subtracts 25 for a bit index.
 * No meaning is assumed for the gap at 24. */
enum { RECORD_COUNTERS = 24, FIRST_RECORD_BIT = 25 };

/* Reset clears the counters and the two packed flag words used by the bit operations. */
typedef struct {
    int counters[RECORD_COUNTERS];
    u32 bits[2];
} Ov020DuelRecords;
extern Ov020DuelRecords gOv020_DuelRecordCounters;
int Ov020_GetDuelRecord(int id);
void Ov020_SetDuelRecord(int id, int value);
void Ov020_UpdateDuelRecordMax(int id, int value);
void Ov020_AddToDuelRecord(int id, int amount);

#endif /* GAME_OV020_RECORDS_H_ */
