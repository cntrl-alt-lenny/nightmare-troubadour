typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 pad2_6 : 10;
} Ov020Effect;

typedef struct {
    u32 count;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount data_ov020_02281058[];

int Ov020_CanActivateTrapDustshoot(Ov020Effect *effect) {
    return data_ov020_02281058[(1 - effect->player) & 1].count >= 4;
}
