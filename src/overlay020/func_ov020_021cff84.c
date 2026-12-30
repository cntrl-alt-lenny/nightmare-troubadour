typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 command;
    u16 a;
    u16 b;
    u16 c;
    u8 pad8[0x80c - 0x8];
    int active;
    int step;
} UnkCommandQueue;

typedef struct {
    u8 pad0[0x7cc];
} UnkPlayer;

typedef struct {
    UnkPlayer players[2];
    int unkF98;
    int unkF9C;
    int unkFA0;
} UnkDuel;

extern UnkCommandQueue gOv020_CommandQueue;
extern UnkDuel data_ov020_0228104c;

void func_ov020_021cff84(void) {
    u16 enabled = gOv020_CommandQueue.b;
    u16 bit = gOv020_CommandQueue.a;

    if (enabled != 0) {
        data_ov020_0228104c.unkF98 |= 1u << bit;
    } else {
        data_ov020_0228104c.unkF98 &= ~(1u << bit);
    }
    gOv020_CommandQueue.active = 0;
}
