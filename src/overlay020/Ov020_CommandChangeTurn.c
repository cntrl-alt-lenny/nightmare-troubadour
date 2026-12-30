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
    u8 pad0[0x9b0];
    int turnPlayer;
    int unk9B4;
    int unk9B8;
    u8 pad9BC[0x9dc - 0x9bc];
    int unk9DC;
    int unk9E0;
} Unk_0228204c;

extern UnkCommandQueue gOv020_CommandQueue;
extern Unk_0228204c data_ov020_0228204c;
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void Ov020_CommandChangeTurn(void) {
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;

    data_ov020_0228204c.turnPlayer ^= 1;
    data_ov020_0228204c.unk9B4 += 1;
    data_ov020_0228204c.unk9DC = 0;
    data_ov020_0228204c.unk9E0 = 0;
    data_ov020_0228204c.unk9B8 = 7;
    Ov020_StartScreenCommand(5, 1 - player, 0, 0);
    gOv020_CommandQueue.active = 0;
}
