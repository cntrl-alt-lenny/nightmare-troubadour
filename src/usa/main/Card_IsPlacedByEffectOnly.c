#include "game/card_ids.h"
#include "../game/card_tests.h"

int Card_IsPlacedByEffectOnly(int card) {
    switch (card) {
    case SPIRIT_MESSAGE_I:
    case SPIRIT_MESSAGE_N:
    case SPIRIT_MESSAGE_A:
    case SPIRIT_MESSAGE_L:
    case CARD_ID_17AD:
    case CARD_ID_17AE:
        return 1;
    }
    return 0;
}
