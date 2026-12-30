#include "../game/ov020_effect.h"
#include "../game/ov020_field_counts.h"

int func_ov020_021f2bc0(Ov020Effect *unusedEffect, Ov020Effect *unusedContext) {
    return Ov020_CountActiveCards(0x1332) <= 0;
}
