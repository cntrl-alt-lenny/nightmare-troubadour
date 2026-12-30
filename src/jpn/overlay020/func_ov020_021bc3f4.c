typedef unsigned char u8;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} Unk_Player;

extern Unk_Player data_ov020_0227e9d0[];
extern Unk_Player data_ov020_0227e9d4[];

int func_ov020_021bc3f4(int player) {
    int index = data_ov020_0227e9d0[player & 1].unk0++;

    if ((unsigned int)data_ov020_0227e9d0[player & 1].unk0 >= 0x80) {
        data_ov020_0227e9d0[player & 1].unk0 = data_ov020_0227e9d4[player & 1].unk0 + 2;
    }
    return index;
}
