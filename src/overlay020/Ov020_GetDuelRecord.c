#include "game/ov020_records.h"

int Ov020_GetDuelRecord(int id) {
    int bit;

    if (id < RECORD_COUNTERS) {
        return gOv020_DuelRecordCounters.counters[id];
    }
    bit = id - FIRST_RECORD_BIT;
    return (gOv020_DuelRecordCounters.bits[bit / 32] >> (bit % 32)) & 1;
}
