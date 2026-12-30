typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x7cc];
} UnkPlayer;

typedef struct {
    UnkPlayer unk0[2];
    u32 unkF98;
} UnkDuel;

typedef struct {
    u8 pad0[0x80c];
    int unk80c;
} UnkCommandQueue;

extern UnkDuel data_ov020_0228104c;
extern UnkCommandQueue gOv020_CommandQueue;

extern void func_ov020_021bd300(void);

void func_ov020_021cac28(void) {
    data_ov020_0228104c.unkF98 &= ~1;
    func_ov020_021bd300();
    gOv020_CommandQueue.unk80c = 0;
}
