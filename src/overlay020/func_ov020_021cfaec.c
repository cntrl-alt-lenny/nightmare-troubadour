typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x804];
    int unk80c;
    int unk810;
} UnkCommandQueue;

extern UnkCommandQueue gOv020_CommandQueue;
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void func_ov020_021cfaec(void) {
    int player = (gOv020_CommandQueue.unk0 & 0x8000) ? 1 : 0;
    int source = gOv020_CommandQueue.unk2;
    int roll = gOv020_CommandQueue.unk4;

    if (gOv020_CommandQueue.unk810 == 0) {
        Ov020_StartScreenCommand(0x38, player, source, roll);
        gOv020_CommandQueue.unk810++;
    } else {
        if (Ov020_IsScreenCommandBusy(0x38) == 0) {
            gOv020_CommandQueue.unk80c = 0;
        }
    }
}
