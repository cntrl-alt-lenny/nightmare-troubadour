#include "../game/ov020_effect.h"

/* Ov020_CanActivateEarthshaker: 1 iff either player's type-1 query (Ov020_CountMonstersWithFilters)
 * is non-zero. */
#include "../game/ov020_field_counts.h"

int Ov020_CanActivateEarthshaker(Ov020Effect *unusedEffect, Ov020Effect *unusedContext) {
    int a = Ov020_CountMonstersWithFilters(0, 1, 0);
    int b = Ov020_CountMonstersWithFilters(1, 1, 0);
    return a + b != 0;
}
