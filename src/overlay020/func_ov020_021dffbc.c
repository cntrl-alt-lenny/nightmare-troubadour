#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 copyFlags;
    u16 unk6;
    u32 unk8[3];
    u32 value;
} Ov020EffectView;

typedef struct {
    u8 pad0[0x4c8];
    u32 eventCount;
    u8 pad4cc[4];
    u8 events[0x20];
    u32 details[1];
} UnkState;

extern UnkState data_ov020_02280274;
extern u32 data_ov020_02280764[];

extern int func_ov020_0222b798(Ov020Effect *effect, Ov020Effect *context);
extern void func_ov020_021e0530(int queue, u32 trigger, int copy, u32 value);

void func_ov020_021dffbc(u32 trigger, int copy, Ov020EffectView *previous) {
    Ov020EffectView effect = {0};
    u32 i;
    u16 player, swapPlayer, category, slot;

    player = (trigger & 0x80000000) >> 31;
    swapPlayer = (trigger & 0x1000000) >> 24;
    category = (trigger & 0xe00000) >> 21;
    slot = (trigger & 0x1f0000) >> 16;
    effect.player = player;
    effect.swapPlayer = swapPlayer;
    effect.category = category;
    effect.id = trigger;
    effect.slot = slot;
    effect.copyFlags = (effect.copyFlags & ~0x1fe0) | ((copy & 0xff) << 5);
    if (data_ov020_02280274.eventCount != 0) {
        for (i = 0; i < data_ov020_02280274.eventCount; i++) {
            effect.event = data_ov020_02280274.events[i];
            effect.value = data_ov020_02280274.details[i];
            if (func_ov020_0222b798((Ov020Effect *)&effect, (Ov020Effect *)previous)) {
                func_ov020_021e0530(1,
                        ((effect.player << 31) & 0x80000000) | ((effect.event << 25) & 0x7e000000) |
                                ((effect.swapPlayer << 24) & 0x1000000) |
                                ((effect.category << 21) & 0xe00000) |
                                ((effect.slot << 16) & 0x1f0000) | (effect.id & 0xffff),
                        copy, data_ov020_02280764[i]);
                return;
            }
        }
    } else if (func_ov020_0222b798((Ov020Effect *)&effect, (Ov020Effect *)previous)) {
        func_ov020_021e0530(1,
                ((effect.player << 31) & 0x80000000) | ((effect.swapPlayer << 24) & 0x1000000) |
                        ((effect.category << 21) & 0xe00000) | ((effect.slot << 16) & 0x1f0000) |
                        (effect.id & 0xffff),
                copy, 0);
    }
}
