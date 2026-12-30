#include "game/ov020_records.h"

void Ov020_SetDuelRecord(int id, int value) {
    int bit;

    if (id < RECORD_COUNTERS) {
        gOv020_DuelRecordCounters.counters[id] = value;
        return;
    }
    bit = id - FIRST_RECORD_BIT;
    if (value != 0) {
        gOv020_DuelRecordCounters.bits[bit / 32] |= 1 << (bit % 32);
    } else {
        gOv020_DuelRecordCounters.bits[bit / 32] &= ~(1 << (bit % 32));
    }
}
