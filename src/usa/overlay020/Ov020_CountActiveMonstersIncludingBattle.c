#include "../game/ov020_field_counts.h"

int Ov020_CountActiveMonstersIncludingBattle(int cardId) {
    return Ov020_CountActiveMonstersOfIncludingBattle(0, cardId) +
            Ov020_CountActiveMonstersOfIncludingBattle(1, cardId);
}
