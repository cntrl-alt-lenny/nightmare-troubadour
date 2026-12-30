#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 1;
    u16 trapsProtected : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern u32 Card_GetType(int id);
extern void func_ov020_021d5e88(int player, int slot, int faceUp);
extern void func_ov020_021ddb08(int player, u16 cardId);
extern void Ov020_QueueWait(int threshold);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveTrapProtection(Ov020EffectView *effect, Ov020EffectView *previous) {
    int location;
    int player;
    int slot;
    u16 id;
    int i;

    if (effect->effectNegated) {
        return 0;
    }
    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->copyLow
            + func_ov020_021ca8b8(effect->player, effect->slot)->copyHigh * 2) {
        return 0;
    }
    switch (previous->id) {
    case 0xffa:
    case 0x1086:
    case 0x12e6:
    case 0x132d:
    case 0x134c:
    case 0x134d:
    case 0x1364:
    case 0x149b:
    case 0x16b8:
        Ov020_IsTargetStillThere((Ov020Effect *)previous, 0, &location);
        player = location & 0xff;
        slot = ((u16)location >> 8) & 0xff;
        id = func_ov020_021ca8b8(player, slot)->id;
        if (id == 0) {
            return 0;
        }
        if (player == effect->player && slot == effect->slot) {
            return 0;
        }
        if (Card_GetType(id) == 0x17) {
            if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
                func_ov020_021d5e88(player, slot, 1);
                func_ov020_021ddb08(effect->player, id);
                Ov020_QueueWait(30);
                func_ov020_021d5e88(player, slot, 0);
            }
            Ov020_DestroySlot((Ov020Effect *)effect, effect->player, effect->slot);
        }
        previous->trapsProtected = 1;
        return 0;
    case 0x11f0:
        for (i = 0; i < 2; i++) {
            Ov020_IsTargetStillThere((Ov020Effect *)previous, i, &location);
            player = location & 0xff;
            slot = ((u16)location >> 8) & 0xff;
            id = func_ov020_021ca8b8(player, slot)->id;
            /* The original tests unkC twice. */
            if (id != 0 && Card_GetType(id) == 0x17
                    && func_ov020_021ca8b8(player, slot)->unkC == 0
                    && func_ov020_021ca8b8(player, slot)->unkC == 0) {
                func_ov020_021d5e88(player, slot, 1);
                func_ov020_021ddb08(effect->player, id);
                Ov020_QueueWait(30);
                func_ov020_021d5e88(player, slot, 0);
            }
        }
        previous->trapsProtected = 1;
        return 0;
    case 0x1246:
    case 0x131b:
    case 0x131c:
    case 0x1321:
        for (i = 5; i <= 10; i++) {
            id = func_ov020_021ca8b8(effect->player, i)->id;
            if (id != 0 && Card_GetType(id) == 0x17
                    && func_ov020_021ca8b8(effect->player, i)->unkC == 0) {
                func_ov020_021d5e88(effect->player, i, 1);
                func_ov020_021ddb08(effect->player, id);
                Ov020_QueueWait(30);
                func_ov020_021d5e88(effect->player, i, 0);
            }
        }
        previous->trapsProtected = 1;
        return 0;
    }
    return 0;
}
