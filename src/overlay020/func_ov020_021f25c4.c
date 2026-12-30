typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount data_ov020_02281058[];

int func_ov020_021f25c4(Ov020Effect *effect) {
    return data_ov020_02281058[(1 - effect->player) & 1].unk0 != 0;
}
