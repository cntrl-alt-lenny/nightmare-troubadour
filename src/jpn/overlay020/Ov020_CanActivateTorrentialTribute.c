#include "../game/ov020_effect.h"

int Ov020_CanActivateTorrentialTribute(Ov020Effect *p, Ov020Effect *unusedContext) {
    switch (p->event) {
    case 6:
    case 7:
    case 8:
        return 1;
    }
    return 0;
}
