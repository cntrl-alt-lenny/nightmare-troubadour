typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x804];
    int unk80c;
    int unk810;
} UnkCommandQueue;

typedef struct {
    u32 amount;
    int source;
    int slot;
    int target;
    int targetSlot;
} Unk_0227f998;

typedef struct {
    u8 pad0[0x78];
    Unk_0227f998 damage[2];
} Ov020Battle;

extern UnkCommandQueue gOv020_CommandQueue;
extern Ov020Battle gOv020_Battle;
extern Unk_0227f998 data_ov020_0227f998[];
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void func_ov020_021d2540(void) {
    int player = (gOv020_CommandQueue.unk0 & 0x8000) ? 1 : 0;
    int i;

    for (i = 0; i < 2; i++) {
        if (player == gOv020_Battle.damage[i].target) {
            data_ov020_0227f998[i].amount = 0;
            break;
        }
    }
    Ov020_StartScreenCommand(0xf, 0, 0, 0);
    gOv020_CommandQueue.unk80c = 0;
}
