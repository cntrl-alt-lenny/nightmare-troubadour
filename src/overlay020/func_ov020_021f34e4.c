typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
} Ov020Effect;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} Unk_Player;

extern Unk_Player data_ov020_0228105c[];

int func_ov020_021f34e4(Ov020Effect *effect) {
    return data_ov020_0228105c[(effect->player ^ effect->swapPlayer) & 1].unk0 != 0;
}
