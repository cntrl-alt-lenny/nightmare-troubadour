typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x9a8];
    u32 randomSeed;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

int Ov020_NextDuelRandom15(void) {
    u32 seed = data_ov020_0228204c.randomSeed;

    seed = seed * 0x5d588b65 + 0x75bcd15;
    data_ov020_0228204c.randomSeed = seed;
    return (seed >> 16) & 0x7fff;
}
