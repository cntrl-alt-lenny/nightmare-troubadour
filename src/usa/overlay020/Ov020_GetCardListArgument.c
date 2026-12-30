#include "../game/ov020_effect.h"

extern int Ov020_GetCopyCardId(int copy);
extern u32 Card_GetLevel(int id);

int Ov020_GetCardListArgument(Ov020Effect *effect) {
    switch (effect->id) {
    case 0x140b:
    case 0x15a3:
    case 0x1768:
        return effect->targets[0];
    case 0x169f:
        return Card_GetLevel(Ov020_GetCopyCardId(effect->eventCopy));
    case 0x17f5:
        return effect->targets[1];
    case 0x179a:
    case 0x18c5:
        return effect->copy;
    case 0x187f:
        return Ov020_GetCopyCardId(effect->eventCopy);
    }
    return 0;
}
