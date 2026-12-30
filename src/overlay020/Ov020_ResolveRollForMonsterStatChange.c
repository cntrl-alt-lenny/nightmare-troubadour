#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020EffectView;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Ov020_02280274 data_ov020_02280274;
extern Ov020_02282a4c data_ov020_02282a4c;
extern void Ov020_RequestCardPrompt(int player, int effectId);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_TryAddSlotEffect(Ov020EffectView *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);

int Ov020_ResolveRollForMonsterStatChange(Ov020EffectView *effect) {
    int slot;
    int player;

    if (effect->effectNegated) {
        return 0;
    }
    switch (effect->id) {
    case 0x12cf:
        player = effect->player;
        break;
    case 0x12d0:
        player = 1 - effect->player;
        break;
    }
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        Ov020_RequestCardPrompt(effect->player, effect->slot);
        return 0x7f;
    case 0x7f:
        for (slot = 0; slot < 5; slot++) {
            if (func_ov020_021ca8b8(player, slot)->unkC != 0
                    && func_ov020_021ca8b8(player, slot)->unk0 != 0) {
                Ov020_TryAddSlotEffect(effect, player, slot, effect->id, 2,
                        data_ov020_02282a4c.unk6c);
            }
        }
        return 0;
    }
    return 0;
}
