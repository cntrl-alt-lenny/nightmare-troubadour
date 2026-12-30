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
} UnkCommandQueue;

typedef struct {
    u8 pad0[0x9ec];
    int unk9ec;
    int unk9f0;
} Unk_0228204c;

typedef struct {
    u8 pad0[0xf98];
    u32 unkf98;
} Unk_0228104c;

extern UnkCommandQueue gOv020_CommandQueue;
extern Unk_0228204c data_ov020_0228204c;
extern Unk_0228104c gOv020_Duel;

void Ov020_CommandStartBattleCalculation(void) {
    data_ov020_0228204c.unk9ec = 6;
    data_ov020_0228204c.unk9f0 = (gOv020_CommandQueue.unk2 & 1) == 0;
    gOv020_Duel.unkf98 |= 1;
    gOv020_CommandQueue.unk80c = 0;
}
