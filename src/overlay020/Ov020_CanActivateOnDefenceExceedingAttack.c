#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
    u8 pad4[0x14 - 0x4];
    u16 stats[2];
} Ov020EffectView;

extern Ov020DuelView data_ov020_0228204c;
extern Ov020_0227f948 data_ov020_0227f948[];

int Ov020_CanActivateOnDefenceExceedingAttack(Ov020EffectView *effect) {
    int defendingPlayer = 1 - data_ov020_0228204c.turnPlayer;
    u32 event = effect->event;
    Ov020_0227f948 *defender = &data_ov020_0227f948[defendingPlayer];
    u16 *stats = effect->stats;

    if (event == 0xd && effect->player == defendingPlayer) {
        if (defender->unk8 != 0 && stats[0] < stats[1]) {
            return 1;
        }
    }
    return 0;
}
