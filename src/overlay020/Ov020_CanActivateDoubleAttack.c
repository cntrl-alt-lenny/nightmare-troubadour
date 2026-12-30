#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020EffectView;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x7cc - 0x10];
} UnkPlayer;

extern Ov020DuelView data_ov020_0228204c;
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];

extern int Ov020_CountActiveCards(int id);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateDoubleAttack(Ov020EffectView *effect) {
    u32 i;

    if (data_ov020_0228204c.phase != 2) {
        return 0;
    }
    if (Ov020_CountActiveCards(0x1332) > 0) {
        return 0;
    }
    i = 0;
    if (i < data_ov020_02281058[effect->player & 1].unk0) {
        do {
            if (Ov020_CountListableCards(effect->player, effect->id, i) != 0) {
                return 2;
            }
            i++;
        } while (i < data_ov020_0228104c[effect->player & 1].unkC);
    }
    return 0;
}
