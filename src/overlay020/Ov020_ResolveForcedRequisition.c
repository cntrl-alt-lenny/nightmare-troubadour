#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020EffectView;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 unk12;
} Unk_021ca8b8;

extern Ov020_02280274 data_ov020_02280274;
extern UnkCount data_ov020_02281058[];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021da788(int player, int slot, int bit, int enabled);
extern void Ov020_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect);

int Ov020_ResolveForcedRequisition(Ov020EffectView *effect) {
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        func_ov020_021da788(effect->player, effect->slot, 4, 0);
        return 0x7f;
    case 0x7f: {
        u32 discards = func_ov020_021ca8b8(effect->player, effect->slot)->unk10 + 1;
        int other = 1 - effect->player;
        u32 handCount = data_ov020_02281058[other & 1].unk0;

        Ov020_RequestDiscard(other, discards < handCount ? discards : handCount, 0, 1);
        return 0;
    }
    default:
        return 0;
    }
}
