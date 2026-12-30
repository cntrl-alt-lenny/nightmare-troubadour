typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x80c];
    int unk80c;
    u8 pad67C[0x5c];
    u32 unk6D8_0 : 1;
    u32 unk6D8_1 : 1;
    u32 unk6D8_2 : 1;
} Ov000State;

extern Ov000State gOv020_CommandQueue;

void func_ov020_021cf760(void) {
    gOv020_CommandQueue.unk80c = 0;
}
