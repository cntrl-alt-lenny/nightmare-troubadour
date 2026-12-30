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
    u8 pad0[0x6c];
    u16 unk6C;
    u16 unk6E;
    u16 unk70;
    u16 unk72;
} Unk_02282a4c;

extern UnkCommandQueue gOv020_CommandQueue;
extern Unk_02282a4c data_ov020_02282a4c;
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void Ov020_CommandShowFusionMaterial(void) {
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;

    Ov020_StartScreenCommand(0x2b, player, gOv020_CommandQueue.a, gOv020_CommandQueue.b);
    data_ov020_02282a4c.unk6C = 0;
    data_ov020_02282a4c.unk6E = 0;
    data_ov020_02282a4c.unk70 = 0;
    data_ov020_02282a4c.unk72 = 0;
    gOv020_CommandQueue.active = 0;
}
