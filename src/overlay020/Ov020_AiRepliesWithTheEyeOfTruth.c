typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x9b8];
    u32 unk9b8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

int Ov020_AiRepliesWithTheEyeOfTruth(void) {
    return data_ov020_0228204c.unk9b8 > 1;
}
