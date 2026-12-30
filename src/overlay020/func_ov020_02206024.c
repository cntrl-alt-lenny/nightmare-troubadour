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
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021d5e88(int player, int slot, int faceUp);
extern void func_ov020_021ddb08(int player, u16 card);
extern void Ov020_QueueWait(int threshold);

int func_ov020_02206024(Ov020Effect *effect) {
    int location;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &location) != 0) {
        int player = location & 0xff;
        int slot = ((u16)location >> 8) & 0xff;
        u16 card = func_ov020_021ca8b8(player, slot)->unk0;

        if (card != 0 && player != effect->player
                && func_ov020_021ca8b8(player, slot)->unkC == 0) {
            func_ov020_021d5e88(player, slot, 1);
            func_ov020_021ddb08(player, card);
            Ov020_QueueWait(0x1e);
            func_ov020_021d5e88(player, slot, 0);
        }
    }
    return 0;
}
