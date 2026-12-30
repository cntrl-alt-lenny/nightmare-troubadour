#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWordView;

typedef struct {
    u8 pad0[0xc];
    u32 handCount;
    u8 pad10[0x158 - 0x10];
    Ov020CardWordView hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern Ov020DuelView data_ov020_0228204c;
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_0223cbec(int player, int copy);

int Ov020_CanActivateUltimateOffering(Ov020Effect *effect, int unused) {
    int allowedPhase;
    u32 i;

    if (data_ov020_0228204c.turnPlayer == effect->player) {
        allowedPhase = data_ov020_0228204c.phase == 2 || data_ov020_0228204c.phase == 4;
    } else {
        allowedPhase = data_ov020_0228204c.phase == 3;
    }
    if (allowedPhase) {
        i = 0;
        if (i < data_ov020_02281058[effect->player & 1].unk0) {
            do {
                if (func_ov020_0223cbec(effect->player,
                        data_ov020_0228104c[effect->player & 1].hand[i].player +
                        data_ov020_0228104c[effect->player & 1].hand[i].index * 2)) {
                    return 2;
                }
                i++;
            } while (i < data_ov020_0228104c[effect->player & 1].handCount);
        }
    }
    return effect->category != 3;
}
