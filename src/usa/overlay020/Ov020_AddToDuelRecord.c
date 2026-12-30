#include "../game/ov020_records.h"

void Ov020_AddToDuelRecord(int id, int amount) {
    int previous = Ov020_GetDuelRecord(id);

    Ov020_SetDuelRecord(id, amount + previous);
}
