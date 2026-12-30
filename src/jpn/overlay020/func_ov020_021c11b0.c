#include "../game/ov020_field_counts.h"

/* Include the field zone in the count. */

int func_ov020_021c11b0(int a) {
    return Ov020_CountSpellsAndTrapsWithFilters(a, 0, 0, 1);
}
