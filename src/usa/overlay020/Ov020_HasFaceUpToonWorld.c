#include "game/ov020_ai_cards.h"
#include "../game/ov020_field_counts.h"

int Ov020_HasFaceUpToonWorld(int arg) {
    return Ov020_FindFaceUpSpellOrTrap(arg, TOON_WORLD) >= 0;
}
