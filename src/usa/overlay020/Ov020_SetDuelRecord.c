#include "../game/ov020_records.h"

/* Interior label at the two flag words following the counters. */
extern u32 data_ov020_0227d538[2];

void Ov020_SetDuelRecord(int id, int value) {
    int bit;

    if (id < RECORD_COUNTERS) {
        gOv020_DuelRecordCounters.counters[id] = value;
        return;
    }
    bit = id - FIRST_RECORD_BIT;
    if (value != 0) {
        data_ov020_0227d538[bit / 32] |= 1u << (bit % 32);
    } else {
        data_ov020_0227d538[bit / 32] &= ~(1u << (bit % 32));
    }
}
