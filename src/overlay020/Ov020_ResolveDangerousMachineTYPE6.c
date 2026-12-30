#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020EffectView;

typedef int (*Ov020SlotTest)(Ov020EffectView *effect, int player, int slot);

typedef struct {
    char pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    char pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

typedef struct {
    char pad0[0xa2c];
    int unka2c;
    int unka30;
    int unka34;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_02282a4c data_ov020_02282a4c;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;

extern void Ov020_RequestCardPrompt(int player, int effectId);
extern void Ov020_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect);
extern int Ov020_QueueEffectDraw(int player, int count);
extern int Ov020_CountSlotsWhere(Ov020EffectView *effect, Ov020SlotTest test);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_FitsSlotDestroyOpposingMonsters(Ov020EffectView *effect, int player, int slot);
extern void func_ov020_0224e1c8(int player, int id, Ov020SlotTest test);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c53c(Ov020SlotTest filter);
extern int func_ov020_0222c4dc(void);

int Ov020_ResolveDangerousMachineTYPE6(Ov020EffectView *effect) {
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        Ov020_RequestCardPrompt(effect->player, effect->slot);
        return 0x7f;
    case 0x7f:
        switch (data_ov020_02282a4c.unk6c) {
        case 1:
            Ov020_RequestDiscard(effect->player, 1, 0, 0);
            return 0;
        case 2:
            Ov020_RequestDiscard(1 - effect->player, 1, 0, 1);
            return 0;
        case 3:
            Ov020_QueueEffectDraw(effect->player, 1);
            return 0;
        case 4:
            Ov020_QueueEffectDraw(1 - effect->player, 1);
            return 0;
        case 5:
            return Ov020_CountSlotsWhere(effect, Ov020_FitsSlotDestroyOpposingMonsters) ? 0x7e : 0;
        case 6:
            Ov020_DestroySlot((Ov020Effect *)effect, effect->player, effect->slot);
            return 0;
        default:
            return 0;
        }
    case 0x7e:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, Ov020_FitsSlotDestroyOpposingMonsters);
        } else {
            func_ov020_021b8a00(effect->player, 0x62);
            func_ov020_0222c53c(Ov020_FitsSlotDestroyOpposingMonsters);
        }
        return 0x7d;
    case 0x7d:
        if (func_ov020_0222c4dc() == 0) {
            return 0x7e;
        }
        Ov020_DestroySlot((Ov020Effect *)effect, data_ov020_0228204c.unka2c, data_ov020_0228204c.unka30 + data_ov020_0228204c.unka34);
        return 0;
    default:
        return 0;
    }
}
