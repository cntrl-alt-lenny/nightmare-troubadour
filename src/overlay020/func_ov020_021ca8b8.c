typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x38];
    Unk_021ca8b8 unk38[12];
    u8 pad158[0x7cc - 0x158];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];

Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot) {
    return &data_ov020_0228104c[player & 1].unk38[slot];
}
