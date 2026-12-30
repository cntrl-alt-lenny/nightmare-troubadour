#include "../game/ov020_effect.h"

extern u32 Card_GetIcon(int id);

/* Both removal cards (0x132d and 0x137c) test the opposing effect's icon. */
int Ov020_AiShouldRemoveOpposingBackRow(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    switch (Card_GetIcon(previous->id)) {
    case 2:
    case 3:
    case 4:
        return 1;
    }
    return 0;
}
