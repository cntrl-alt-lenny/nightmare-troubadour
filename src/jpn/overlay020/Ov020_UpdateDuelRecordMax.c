#include "../game/ov020_records.h"

void Ov020_UpdateDuelRecordMax(int id, int value) {
    int previous = Ov020_GetDuelRecord(id);

    if (value <= previous) {
        return;
    }
    Ov020_SetDuelRecord(id, value);
}
