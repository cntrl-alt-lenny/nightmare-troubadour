#include "../game/ov020_field_counts.h"

int Ov020_CountFreeMonsterZonesFor(const void *unusedEffect, int player) {
    return Ov020_CountFreeMonsterZones(player);
}
