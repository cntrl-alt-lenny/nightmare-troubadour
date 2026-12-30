typedef unsigned char u8;

typedef struct {
    u8 pad0[0x80c];
    int active;
    int step;
} UnkCommandQueue;

extern UnkCommandQueue gOv020_CommandQueue;

void func_ov020_021cf6d4(void) {
    gOv020_CommandQueue.active = 0;
}
