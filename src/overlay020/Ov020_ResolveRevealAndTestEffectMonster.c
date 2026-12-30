typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 2;
    u16 unk4_2 : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

extern UnkState data_ov020_02280274;
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern void func_ov020_021d5e88(int player, int slot, int faceUp);
extern void func_ov020_021ddb08(int player, u16 card);
extern void Ov020_QueueWait(int threshold);
extern int Card_IsEffectMonster(int id);
extern int Ov020_TryDestroyFirstTarget(Ov020Effect *effect);

int Ov020_ResolveRevealAndTestEffectMonster(Ov020Effect *effect) {
    int target = Ov020_GetTargetSlot(effect, 0);
    int player = target & 0xff;
    int slot = ((u16)target >> 8) & 0xff;
    u16 card = func_ov020_021ca8b8(player, slot)->unk0;

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_IsTargetStillThere(effect, 0, 0) != 0 &&
                func_ov020_021ca8b8(player, slot)->unkC == 0 &&
                func_ov020_021ca8b8(player, slot)->unk8 != 0) {
            func_ov020_021d5e88(player, slot, 1);
            return 0x7f;
        }
        return 0;
    case 0x7f:
        func_ov020_021ddb08(player, card);
        Ov020_QueueWait(0x1e);
        return 0x7e;
    case 0x7e:
        if (Card_IsEffectMonster(card) != 0) {
            if (Ov020_TryDestroyFirstTarget(effect) != 0) {
                return 0;
            }
        }
        func_ov020_021d5e88(player, slot, 0);
        return 0;
    }
    return 0;
}
