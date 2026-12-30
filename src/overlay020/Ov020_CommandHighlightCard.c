typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x804];
    int unk80c;
} UnkCommandQueue;

extern UnkCommandQueue gOv020_CommandQueue;
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void Ov020_CommandHighlightCard(void) {
    int player = (gOv020_CommandQueue.unk0 & 0x8000) ? 1 : 0;

    Ov020_StartScreenCommand(7, player, gOv020_CommandQueue.unk2, gOv020_CommandQueue.unk4);
    gOv020_CommandQueue.unk80c = 0;
}
