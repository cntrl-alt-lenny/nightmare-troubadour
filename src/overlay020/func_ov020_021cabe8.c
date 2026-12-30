typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0x9ec];
    int unk9EC;
    int unk9F0;
} Unk_0228204c;

typedef struct {
    u16 command;
    u16 a;
    u16 b;
    u16 c;
    u8 pad8[0x80c - 0x8];
    int active;
    int step;
} UnkCommandQueue;

extern Unk_0228204c data_ov020_0228204c;
extern UnkCommandQueue gOv020_CommandQueue;
extern void Ov020_RefreshBattleStats(int apply);

void func_ov020_021cabe8(void) {
    Ov020_RefreshBattleStats(0);
    data_ov020_0228204c.unk9EC = 9;
    data_ov020_0228204c.unk9F0 = 0;
    gOv020_CommandQueue.active = 0;
}
