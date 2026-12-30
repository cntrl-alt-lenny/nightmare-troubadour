#include "game/ov020_field_counts.h"

int Ov020_CountActiveMonstersIncludingBattle(int cardId) {
    return func_ov020_021c4610(0, cardId) +
            func_ov020_021c4610(1, cardId);
}
