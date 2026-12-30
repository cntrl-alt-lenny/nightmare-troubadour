typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u8 pad2[6];
    u16 targets[2];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6e];
    u16 unk6e;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_02238ce8(int player, int effectId, int value);
extern void func_ov020_02238da8(int player);
extern void *Ov020_GetCardWordByCopy(int copy);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveMagiciansCircle(Ov020Effect *self) {
    int side = data_ov020_0228204c.unk9b0 ^ data_ov020_02280274.unk4a4;

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        data_ov020_02280274.unk4a4 = 0;
        self->targets[0] = 0;
        self->targets[1] = 0;
        return 0x7f;
    case 0x7f:
        if (Ov020_CanSpecialSummon(side) == 0) {
            return 0x78;
        }
        if (Ov020_CountFreeMonsterZones(side) == 0) {
            return 0x78;
        }
        if (Ov020_CountListableCards(side, self->id, 0) == 0) {
            return 0x79;
        }
        func_ov020_02238ce8(side, self->id, 0);
        return 0x7e;
    case 0x7e:
        self->targets[side] = data_ov020_02282a4c.unk6e;
        return 0x78;
    case 0x79:
        func_ov020_02238da8(1 - side);
        return 0x78;
    case 0x78:
        if (++data_ov020_02280274.unk4a4 < 2) {
            return 0x7f;
        }
        data_ov020_02280274.unk4a4 = 0;
        return 0x77;
    case 0x77:
        if (self->targets[side] != 0) {
            func_ov020_02241118(side, Ov020_GetCardWordByCopy(self->targets[side]), 1, 0, (u32)self->id << 16);
        }
        if (++data_ov020_02280274.unk4a4 < 2) {
            return 0x77;
        }
        return 0x6e;
    case 0x6e:
        Ov020_QueueDeckShuffle(data_ov020_0228204c.unk9b0);
        Ov020_QueueDeckShuffle(1 - data_ov020_0228204c.unk9b0);
        return 0;
    }
    return 0;
}
