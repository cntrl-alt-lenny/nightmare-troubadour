#include "game/ov020_effect.h"

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    int unk9B4;
    u32 unk9B8;
    u8 pad9BC[0x9dc - 0x9bc];
    int unk9DC;
    int unk9E0;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov020_ResolveApplyOwnPlayerEffectByTurn(Ov020Effect *effect, Ov020Effect *unused1) {
    int turns;
    u8 parameter;

    if (effect->player == data_ov020_0228204c.turnPlayer) {
        turns = (data_ov020_0228204c.unk9B8 >= 1) << 1;
    } else {
        turns = 1;
    }
    parameter = turns & 0xf;
    Ov020_QueueAddPlayerEffect(effect->player, effect->id, (u16)((parameter << 4) | 1), 0);
    return 0;
}
