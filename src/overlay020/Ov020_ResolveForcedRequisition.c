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

extern UnkState gOv020_Chain;
extern UnkCount gOv020_HandCounts[];

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern void Ov020_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect);

int Ov020_ResolveForcedRequisition(Ov020Effect *effect) {
    switch (gOv020_Chain.unk4a0) {
    case 0x80:
        Ov020_QueueSetSlotFlag(effect->player, effect->slot, 4, 0);
        return 0x7f;
    case 0x7f: {
        u32 discards = Ov020_GetSlot(effect->player, effect->slot)->unk10 + 1;
        int other = 1 - effect->player;
        u32 handCount = gOv020_HandCounts[other & 1].unk0;

        Ov020_RequestDiscard(other, discards < handCount ? discards : handCount, 0, 1);
        return 0;
    }
    default:
        return 0;
    }
}
