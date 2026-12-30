#include "game/ov020_effect.h"

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
    u8 pad9b4[4];
    u32 unk9b8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

int Ov020_CanActivateDuringEnemyTurnThroughBattle(Ov020Effect *effect) {
    if (data_ov020_0228204c.unk9b0 != 1 - effect->player) {
        return 0;
    }
    return data_ov020_0228204c.unk9b8 <= 3;
}
