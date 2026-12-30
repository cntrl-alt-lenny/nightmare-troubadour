#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 1;
    u16 unk4_1 : 1;
    u16 unk4_2 : 1;
    u16 unk4_3 : 1;
    u16 unk4_4 : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u16 targets[3];
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u8 pad4[0x10];
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;

extern void Ov020_BeginEventGroup(void);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021bfe00(int player, int slot, int cardId);
extern int func_ov020_021bcb5c(int player, int slot, int sourcePlayer, int sourceSlot);
extern int func_ov020_021bc568(int player, int slot, int targetPlayer, int targetSlot);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveCollectedPower(Ov020EffectView *effect, Ov020EffectView *previous) {
    int target, targetPlayer, targetSlot, i, player, slot;
    u16 id;

    if (effect->unk4_2) {
        return 0;
    }
    if (Ov020_IsTargetStillThere((Ov020Effect *)effect, 0, 0)) {
        target = Ov020_GetTargetSlot((Ov020Effect *)effect, 0);
        targetPlayer = target & 0xff;
        targetSlot = ((int)(u16)target >> 8) & 0xff;
        switch (data_ov020_02280274.unk4a0) {
        case 0x80:
            effect->targets[1] = 0;
            effect->targets[2] = 0;
            Ov020_BeginEventGroup();
            return 0x7f;
        case 0x7f:
            for (i = 0; i < 2; i++) {
                player = data_ov020_0228204c.unk9b0 ^ i;
                for (slot = 5; slot < 10; slot++) {
                    id = func_ov020_021ca8b8(player, slot)->id;
                    if (id != 0 && func_ov020_021bfe00(player, slot, id) &&
                            !func_ov020_021bcb5c(targetPlayer, targetSlot, player, slot)) {
                        if (func_ov020_021bc568(player, slot, targetPlayer, targetSlot)) {
                            if ((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1) {
                                if (player == previous->player && slot == previous->slot) {
                                    previous->targets[0] = effect->targets[0];
                                }
                            } else {
                                Ov020_ChangeEquipTarget((u8)player | ((u8)slot << 8), target);
                                return 0x7f;
                            }
                        } else {
                            effect->targets[player + 1] |= 1 << slot;
                        }
                    }
                }
            }
            return 0x7e;
        case 0x7e:
            Ov020_DestroySlots((Ov020Effect *)effect, effect->targets[1] | (effect->targets[2] << 16));
            Ov020_EndEventGroup();
            return 0;
        }
    }
    return 0;
}
