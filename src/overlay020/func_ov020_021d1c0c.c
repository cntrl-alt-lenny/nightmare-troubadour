typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x804];
    int unk80c;
    int unk810;
} UnkCommandQueue;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9a8];
    int unk9A8;
} Unk_0228204c;

extern UnkCommandQueue gOv020_CommandQueue;
extern Unk_0228204c data_ov020_0228204c;

extern unsigned int Ov020_Random(unsigned int upperBound);
extern void func_ov020_021bd034(int oldSource, u16 newSource);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

static inline u16 pack(int side, int slot) {
    return (u8)side | ((u8)slot << 8);
}

void func_ov020_021d1c0c(void) {
    int side = (gOv020_CommandQueue.unk0 & 0x8000) ? 1 : 0;
    int seed = gOv020_CommandQueue.unk2 | (gOv020_CommandQueue.unk4 << 16);
    int mask = gOv020_CommandQueue.unk6;
    int count;
    int i;
    Unk_021ca8b8 saved[5];
    int original[5];
    int shuffled[5];

    switch (gOv020_CommandQueue.unk810) {
    case 0:
        count = 0;
        for (i = 0; i < 5; i++) {
            if ((mask >> i) & 1) {
                shuffled[count] = i;
                original[count] = shuffled[count];
                count++;
            }
        }
        if (count <= 1) {
            gOv020_CommandQueue.unk80c = 0;
            return;
        }
        data_ov020_0228204c.unk9A8 = seed;
        for (i = count - 1; i > 0; i--) {
            int j = Ov020_Random(i + 1);
            int swap = shuffled[i];
            shuffled[i] = shuffled[j];
            shuffled[j] = swap;
        }
        for (i = 0; i < count; i++) {
            func_ov020_021bd034(pack(side, original[i]), pack(side + 2, original[i]));
        }
        for (i = 0; i < count; i++) {
            int slot = original[i];
            Ov020_CopyDuelBytes(&saved[slot], func_ov020_021ca8b8(side, slot), sizeof(Unk_021ca8b8));
        }
        for (i = 0; i < count; i++) {
            Ov020_CopyDuelBytes(func_ov020_021ca8b8(side, shuffled[i]), &saved[original[i]], sizeof(Unk_021ca8b8));
        }
        for (i = 0; i < count; i++) {
            func_ov020_021bd034(pack(side + 2, original[i]), pack(side, shuffled[i]));
        }
        Ov020_StartScreenCommand(0x27, side, mask, 0);
        gOv020_CommandQueue.unk810++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x27) == 0) {
            gOv020_CommandQueue.unk80c = 0;
        }
        return;
    }
}
