typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 targetCount : 3;
    u16 unk6_3 : 13;
    u16 targets[3];
} Ov020Effect;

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

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

extern UnkState data_ov020_02280274;

extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);
extern int Card_IsToken(int id);
extern int func_ov020_021c06bc(int player, int slot, int a);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern u32 Ov020_FindCard(u32 copy);
extern int func_ov020_021bdbe4(int copy);
extern int Ov020_FindFreeMonsterZone(int player);
extern void func_ov020_021d483c(int player, int copy);
extern void func_ov020_021d4654(int sourcePlayer, int area, int copy, int targetPlayer, int slot,
        int faceUp, int battlePosition);
extern int Card_IsMonster(int id);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern void func_ov020_021da788(int player, int slot, int bit, int enabled);

int Ov020_ResolveTemporarilyRemoveMonster(Ov020Effect *effect) {
    if (effect->category == 0) {
        if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
            int target = Ov020_GetTargetSlot(effect, 0);
            int player = (u8)target;
            int slot = (u8)((u16)target >> 8);

            if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
                int removed = func_ov020_021ca8b8(player, slot)->copyLow +
                        func_ov020_021ca8b8(player, slot)->copyHigh * 2;

                if (Ov020_RemoveSlotFromPlay(effect, player, slot, 0) == 0) {
                    return 0;
                }
                if (Card_IsToken(func_ov020_021ca8b8(player, slot)->id) == 0) {
                    int position = func_ov020_021ca8b8(player, slot)->unk8;
                    int controller = func_ov020_021c06bc(player, slot, 1);

                    Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1,
                            (u16)((u8)removed | ((u8)(position + controller * 2) << 8)));
                }
            }
        }
        return 0;
    }
    if (effect->targetCount == 2) {
        int copy = effect->targets[0];
        int position = effect->targets[1] & 1;
        int controller = effect->targets[1] >> 1;
        int location = Ov020_FindCard(copy);
        int id = func_ov020_021bdbe4(copy);

        switch (data_ov020_02280274.unk4a0) {
        case 0x80: {
            int removedPlayer = (u8)location;
            int freeSlot = Ov020_FindFreeMonsterZone(effect->player);
            int area = (u8)((u16)location >> 8);

            data_ov020_02280274.unk4a4 = freeSlot;
            if (area != 0xf) {
                return 0;
            }
            if (freeSlot < 0) {
                func_ov020_021d483c(removedPlayer, copy);
                return 0;
            }
            func_ov020_021d4654(removedPlayer, 0xf, copy, effect->player, freeSlot, 1, position);
            return 0x7f;
        }
        case 0x7f:
            if (Card_IsMonster(id) == 0) {
                Ov020_DestroySlotBySourceId(effect->player, data_ov020_02280274.unk4a4, 0,
                        effect->id);
            } else if (effect->player != controller) {
                func_ov020_021da788(effect->player, data_ov020_02280274.unk4a4, 0,
                        !(func_ov020_021ca8b8(effect->player, data_ov020_02280274.unk4a4)->unk14 & 1));
            }
            return 0;
        }
    }
    return 0;
}
