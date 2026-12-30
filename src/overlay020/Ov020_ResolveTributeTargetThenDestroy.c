#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020EffectView;

typedef int (*Ov020SlotTest)(Ov020EffectView *effect, int player, int slot);

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

typedef struct {
    u8 pad0[0xa2c];
    int unkA2C;
    int unkA30;
    int unkA34;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_021e5638(Ov020EffectView *effect, int player, int slot);
extern int Ov020_FitsSlotDestroyOpposingMonsters(Ov020EffectView *effect, int player, int slot);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern int Ov020_CountSlotsWhere(Ov020EffectView *effect, Ov020SlotTest test);
extern void Ov020_BeginEventGroup(void);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c53c(Ov020SlotTest filter);
extern int func_ov020_0222c4dc(void);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveTributeTargetThenDestroy(Ov020EffectView *effect, Ov020EffectView *previous) {
    Ov020SlotTest test;
    int limit;
    int text;

    switch (effect->id) {
    case 0x179f:
        test = Ov020_FitsSlotDestroyOpposingMonsters;
        text = 0x62;
        limit = 1;
        break;
    case 0x17b8:
        test = func_ov020_021e5638;
        text = 0x8e;
        limit = 2;
        break;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80: {
        int target;
        int player, slot;

        if (Ov020_IsTargetStillThere((Ov020Effect *)effect, 0, 0) == 0) {
            break;
        }
        target = Ov020_GetTargetSlot((Ov020Effect *)effect, 0);
        player = target & 0xff;
        slot = ((u16)target >> 8) & 0xff;
        if (Ov020_EffectStillFitsSlot((Ov020Effect *)effect, player, slot) == 0) {
            break;
        }
        if (Ov020_TributeOwnSlot(player, slot) == 0) {
            break;
        }
        return Ov020_CountSlotsWhere(effect, test) ? 0x7f : 0;
    }
    case 0x7f:
        if (Ov020_CountSlotsWhere(effect, test) == 0) {
            return 0;
        }
        Ov020_BeginEventGroup();
        data_ov020_02280274.unk4a4 = 0;
        return 0x7e;
    case 0x7e:
        if (data_ov020_02280274.unk4a4 == 0) {
            func_ov020_021b8a00(effect->player, text);
        }
        func_ov020_0222c53c(test);
        return 0x7d;
    case 0x7d:
        if (func_ov020_0222c4dc()) {
            Ov020_DestroySlot((Ov020Effect *)effect, data_ov020_0228204c.unkA2C, data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34);
            data_ov020_02280274.unk4a4++;
            return data_ov020_02280274.unk4a4 < limit ? 0x7e : 0x7c;
        }
        return data_ov020_02280274.unk4a4 ? 0x7c : 0x7e;
    case 0x7c:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
