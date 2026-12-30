#include "../game/ov020_field_counts.h"

/* Include the field zone in the count. */

int Ov020_CountSpellsAndTraps(int a) {
    return Ov020_CountSpellsAndTrapsWithFilters(a, 0, 0, 1);
}
