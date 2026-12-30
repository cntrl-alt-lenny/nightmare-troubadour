#include "game/card_ids.h"
#include "../game/card_rules.h"

int Card_CannotChangeControl(int x) {
    switch (x) {
    case 0x1652:
    case CARD_ID_170A:
    case CARD_ID_17D2:
        return 1;
    }
    return 0;
}
