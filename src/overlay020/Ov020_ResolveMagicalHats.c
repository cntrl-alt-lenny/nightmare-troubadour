typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 player : 1;
    u16 slot : 4;
    u16 copy : 8;
    u16 unk0_13 : 3;
} Ov020PackedTarget;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 pad2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 2;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    union {
        u16 targets[5];
        Ov020PackedTarget packedTargets[5];
    } u;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u32 unk0 : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 unk4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u32 copy : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 position : 1;
    u32 faceUp : 1;
    u32 unk0_15 : 1;
    u32 unk0_16 : 16;
} Ov020SummonEvent;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
    int unk4a8;
} UnkState;

extern UnkState data_ov020_02280274;
extern int Ov020_CanActivateSetTwoCardsDuringEnemyBattle(Ov020Effect *effect, Ov020Effect *context);
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021d595c(int player, int slot, u16 id, int opposing);
extern int Ov020_FindFreeMonsterZone(int player);
extern void func_ov020_021b9a54(int index);
extern void Ov020_QueueWait(int threshold);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern void func_ov020_021d4470(int player, u32 mask);
extern void Ov020_BeginEventGroup(void);
extern void func_ov020_02220e5c(int event, u32 details);
extern void Ov020_EndEventGroup(void);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveMagicalHats(Ov020Effect *effect, Ov020Effect *context) {
    Ov020SummonEvent details;
    int packed, count, slot;
    int i, j, event;

    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 128:
        if (!Ov020_CanActivateSetTwoCardsDuringEnemyBattle(effect, context)) {
            return 0;
        }
        if (!Ov020_IsTargetStillThere(effect, 0, 0)) {
            return 0;
        }
        if (Ov020_CountListableCards(effect->player, effect->id, 0) < 2) {
            func_ov020_021b8a00(effect->player, 13);
            return 0;
        }
        effect->u.targets[4] = effect->u.packedTargets[0].copy;
        packed = Ov020_GetTargetSlot(effect, 0);
        effect->u.targets[0] = (u8)((u16)packed >> 8);
        return 126;
    case 126:
        func_ov020_021b8a00(effect->player, 32);
        return 125;
    case 125:
        func_ov020_021b9ef0(effect->player, 8, effect->id, 0);
        return 124;
    case 124:
        data_ov020_02280274.unk4a8 = func_ov020_021ca8b8(effect->player, effect->u.targets[0])->unkC
                + func_ov020_021ca8b8(effect->player, effect->u.targets[0])->unk8 * 2;
        func_ov020_021d595c(effect->player, effect->u.targets[0], effect->id, 0);
        data_ov020_02280274.unk4a4 = 0;
        return 123;
    case 123:
        count = data_ov020_02280274.unk4a4;
        if (count < 2) {
            slot = Ov020_FindFreeMonsterZone(effect->player);
            func_ov020_021b9a54(count + 1);
            Ov020_QueueWait(15);
            func_ov020_02241118(effect->player, Ov020_GetChosenListCard(), 0, 1, 0);
            effect->u.targets[count + 1] = slot;
            data_ov020_02280274.unk4a4++;
            return 123;
        }
        data_ov020_02280274.unk4a4 = 0;
        return 122;
    case 122:
        for (i = 0; i < 3; i++) {
            Ov020_QueueAddSlotEffect(effect->player, effect->u.targets[i], effect->id, 1, 0);
        }
        return 121;
    case 121:
        func_ov020_021d4470(effect->player,
                (1 << effect->u.targets[0]) | (1 << effect->u.targets[1]) | (1 << effect->u.targets[2]));
        return 120;
    case 120:
        Ov020_BeginEventGroup();
        for (j = 0; j < 3; j++) {
            slot = effect->u.targets[j];
            details.player = effect->player;
            details.slot = slot;
            details.faceUp = func_ov020_021ca8b8(effect->player, slot)->unkC;
            details.position = func_ov020_021ca8b8(effect->player, slot)->unk8;
            details.copy = func_ov020_021ca8b8(effect->player, slot)->index * 2
                    + func_ov020_021ca8b8(effect->player, slot)->player;
            details.unk0_15 = 0;
            if (details.copy == effect->u.targets[4]) {
                if (data_ov020_02280274.unk4a8 != details.faceUp + (details.position << 1)) {
                    event = 0;
                    if (details.faceUp != (data_ov020_02280274.unk4a8 & 1)) {
                        if (!details.faceUp) {
                            event = 9;
                        }
                    } else {
                        event = 11;
                    }
                    if (event) {
                        func_ov020_02220e5c((u16)event, *(u32 *)&details);
                    }
                }
            } else {
                func_ov020_02220e5c(8, *(u32 *)&details);
            }
        }
        Ov020_EndEventGroup();
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    default:
        return 0;
    }
}
