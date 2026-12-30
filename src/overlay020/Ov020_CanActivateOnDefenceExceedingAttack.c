#include "game/ov020_effect.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x8];
    int unk8;
    u8 padC[0x28 - 0xc];
} Unk_0227f948;

extern Unk_0227f948 data_ov020_0227f948[];

int Ov020_CanActivateOnDefenceExceedingAttack(Ov020Effect *effect) {
    int defendingPlayer = 1 - data_ov020_0228204c.turnPlayer;
    u32 event = effect->event;
    Unk_0227f948 *defender = &data_ov020_0227f948[defendingPlayer];
    u16 *stats = effect->stats;

    if (event == 0xd && effect->player == defendingPlayer) {
        if (defender->unk8 != 0 && stats[0] < stats[1]) {
            return 1;
        }
    }
    return 0;
}
