#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 unk6;
    u16 targets[3];
} Ov020EffectView;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
    int unk4a8;
} UnkState;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern UnkState data_ov020_02280274;
extern void Ov020_BeginEventGroup(void);
extern u16 func_ov020_021bc6d8(int player, int slot, int requireActive);
extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_FindFreeMonsterZone(int player);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveCombinationAttack(Ov020EffectView *effect, Ov020EffectView *previous) {
    int target = Ov020_GetTargetSlot((Ov020Effect *)effect, 0);
    int player = (u8)target;
    int slot = ((u16)target >> 8) & 0xff;

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_IsTargetStillThere((Ov020Effect *)effect, 0, 0) == 0) {
            return 0;
        }
        effect->targets[1] = 0;
        Ov020_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (Ov020_EffectStillFitsSlot((Ov020Effect *)effect, player, slot) != 0) {
            target = func_ov020_021bc6d8(player, slot, 0);
            player = (u8)target;
            slot = ((u16)target >> 8) & 0xff;
            if (Ov020_CanActivateSpecialSummonWithFreeZone((Ov020Effect *)effect, (Ov020Effect *)previous) != 0) {
                data_ov020_02280274.unk4a8 = Ov020_SlotHasEffect(player, slot, 0xfb6);
                data_ov020_02280274.unk4a4 = Ov020_FindFreeMonsterZone(effect->player);
                func_ov020_022410f8(player, &func_ov020_021ca8b8(player, slot)->card, 1, 0);
                return 0x7e;
            }
        }
        return 0x7d;
    case 0x7e:
        if (data_ov020_02280274.unk4a8 != 0) {
            Ov020_QueueAddSlotEffect(effect->player, data_ov020_02280274.unk4a4, 0xfb6, 2, 0);
        }
        return 0x7f;
    case 0x7d:
        if (func_ov020_021ca8b8(player, slot)->card.id != 0) {
            Ov020_QueueCommand((player != 0 ? 0x8000 : 0) | 0x1a, slot, 0, 0);
        }
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
