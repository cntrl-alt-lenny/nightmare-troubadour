typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
    u16 unk6;
    u16 targets[2];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern UnkState data_ov020_02280274;
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021ddb08(int player, u16 cardId);
extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);
extern void Ov020_QueueWait(int threshold);
extern int Card_IsMonster(int id);
extern int func_0202b314(int id);
extern u32 Card_GetType(int id);
extern void func_ov020_021dbb48(int player, int cardId, int all, int opposing);
extern void func_ov020_02238da8(int player);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveRemoveTargetAndDeckCopies(Ov020Effect *effect) {
    int packed;
    int id, side, slot;

    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_IsTargetStillThere(effect, 0, &packed) == 0) {
            return 0;
        }
        side = (u8)packed;
        slot = (u8)((u16)packed >> 8);
        if (func_ov020_021ca8b8(side, slot)->unk0 == 0) {
            return 0;
        }
        if (func_ov020_021ca8b8(side, slot)->unkC != 0) {
            return 0;
        }
        effect->targets[1] = func_ov020_021ca8b8(side, slot)->unk0;
        id = effect->targets[1];
        func_ov020_021ddb08(side, id);
        if (Ov020_RemoveSlotFromPlay(effect, side, slot, 2) == 0) {
            return 0;
        }
        Ov020_QueueWait(30);
        switch (effect->id) {
        case 0x1363:
            if (Card_IsMonster(id) != 0) {
                if (func_0202b314(id) == 1) {
                    return 0x7f;
                }
            }
            return 0;
        case 0x1364:
            return Card_GetType(id) == 0x17 ? 0x7f : 0;
        }
        return 0;
    case 0x7f:
        func_ov020_021dbb48(effect->player, effect->targets[1], 1, 0);
        return 0x7e;
    case 0x7e:
        func_ov020_021dbb48(1 - effect->player, effect->targets[1], 1, 1);
        return 0x7d;
    case 0x7d:
        func_ov020_02238da8(effect->player);
        return 0x7c;
    case 0x7c:
        func_ov020_02238da8(1 - effect->player);
        return 0x7b;
    case 0x7b:
        Ov020_QueueDeckShuffle(effect->player);
        return 0x7a;
    case 0x7a:
        Ov020_QueueDeckShuffle(1 - effect->player);
        return 1;
    }
    return 0;
}
