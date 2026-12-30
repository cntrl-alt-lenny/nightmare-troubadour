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
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_FindFreeSpellZone(int player);
extern int func_ov020_021d74d4(Ov020EffectView *effect, int player, int slot, int otherPlayer, int kind);
extern void func_ov020_021d6554(int player, u16 source, u16 target, int kind);
extern int Ov020_FindFreeMonsterZone(int player);
extern int Ov020_CanSpecialSummon(int player);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int Ov020_ResolveFormationUnion(Ov020EffectView *effect) {
    int target, player, slot, otherPlayer, otherSlot;

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        switch (effect->targets[2]) {
        case 1:
        case 3:
            if (Ov020_IsTargetStillThere((Ov020Effect *)effect, 0, 0) != 0 &&
                    Ov020_IsTargetStillThere((Ov020Effect *)effect, 1, 0) != 0) {
                target = Ov020_GetTargetSlot((Ov020Effect *)effect, 0);
                player = (u8)target;
                slot = ((u16)target >> 8) & 0xff;
                target = Ov020_GetTargetSlot((Ov020Effect *)effect, 1);
                otherPlayer = (u8)target;
                otherSlot = ((u16)target >> 8) & 0xff;
                /* the slot test reads the option: test each target under its own */
                effect->targets[2] = 1;
                if (Ov020_EffectStillFitsSlot((Ov020Effect *)effect, player, slot) == 0) {
                    return 0;
                }
                effect->targets[2] = 3;
                if (Ov020_EffectStillFitsSlot((Ov020Effect *)effect, otherPlayer, otherSlot) == 0) {
                    return 0;
                }
                data_ov020_02280274.unk4a8 = Ov020_SlotHasEffect(player, slot, 0xfb6);
                data_ov020_02280274.unk4a4 = Ov020_FindFreeSpellZone(effect->player);
                if (data_ov020_02280274.unk4a4 >= 0) {
                    func_ov020_021d74d4(effect, player, slot, player, data_ov020_02280274.unk4a4);
                    func_ov020_021d6554(effect->player,
                            (u8)player | ((u8)data_ov020_02280274.unk4a4 << 8),
                            (u8)otherPlayer | ((u8)otherSlot << 8), 11);
                    return 0x7f;
                }
            }
            break;
        case 2:
            if (Ov020_IsTargetStillThere((Ov020Effect *)effect, 0, 0) != 0) {
                target = Ov020_GetTargetSlot((Ov020Effect *)effect, 0);
                player = (u8)target;
                slot = ((u16)target >> 8) & 0xff;
                if (Ov020_EffectStillFitsSlot((Ov020Effect *)effect, player, slot) != 0) {
                    data_ov020_02280274.unk4a8 = Ov020_SlotHasEffect(player, slot, 0xfb6);
                    data_ov020_02280274.unk4a4 = Ov020_FindFreeMonsterZone(effect->player);
                    if (data_ov020_02280274.unk4a4 >= 0 &&
                            Ov020_CanSpecialSummon(effect->player) != 0) {
                        func_ov020_02241118(effect->player,
                                &func_ov020_021ca8b8(player, slot)->card, 1, 0, 0);
                        return 0x7f;
                    }
                }
            }
            break;
        }
        return 0;
    case 0x7f:
        if (data_ov020_02280274.unk4a8 != 0) {
            Ov020_QueueAddSlotEffect(effect->player, data_ov020_02280274.unk4a4, 0xfb6, 2, 0);
        }
        return 0;
    }
    return 0;
}
