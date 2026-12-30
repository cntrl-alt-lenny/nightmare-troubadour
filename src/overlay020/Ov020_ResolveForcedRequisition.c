typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 unk12;
} Unk_021ca8b8;

extern UnkState data_ov020_02280274;
extern UnkCount data_ov020_02281058[];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021da788(int player, int slot, int bit, int enabled);
extern void Ov020_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect);

int Ov020_ResolveForcedRequisition(Ov020Effect *effect) {
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        func_ov020_021da788(effect->player, effect->slot, 4, 0);
        return 0x7f;
    case 0x7f: {
        u32 discards = func_ov020_021ca8b8(effect->player, effect->slot)->unk10 + 1;
        int other = 1 - effect->player;
        u32 handCount = data_ov020_02281058[other & 1].unk0;

        Ov020_RequestDiscard(other, discards < handCount ? discards : handCount, 0, 1);
        return 0;
    }
    default:
        return 0;
    }
}
