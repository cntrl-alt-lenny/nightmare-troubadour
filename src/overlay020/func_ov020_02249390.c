typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 data_ov020_02281084[5];
extern Unk_021ca8b8 data_ov020_02281850[5];

extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);

void func_ov020_02249390(Unk_021ca8b8 (*backup)[5], int unusedPlayer) {
    Ov020_CopyDuelBytes(backup[0], data_ov020_02281084, sizeof(backup[0]));
    Ov020_CopyDuelBytes(backup[1], data_ov020_02281850, sizeof(backup[1]));
}
