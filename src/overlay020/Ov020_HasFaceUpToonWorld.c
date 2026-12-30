#include "game/ov020_ai_cards.h"
#include "game/ov020_field_counts.h"

int Ov020_HasFaceUpToonWorld(int arg) {
    return func_ov020_021c4ac8(arg, TOON_WORLD) >= 0;
}
