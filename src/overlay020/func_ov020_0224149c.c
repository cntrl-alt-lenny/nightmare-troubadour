typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0x12];
    u16 unk12_0 : 4;
    u16 unk12_4 : 1;
    u16 unk12_5 : 1;
    u16 unk12_6 : 10;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
} Ov020Summon;

extern Ov020Summon data_ov020_0227f840;

void func_ov020_0224149c(void) {
    data_ov020_0227f840.unk14 = 0;
    data_ov020_0227f840.unk15 = 0;
    data_ov020_0227f840.unk12_4 = 1;
    data_ov020_0227f840.unk16 = 0;
    data_ov020_0227f840.unk17 = 0;
    data_ov020_0227f840.unk12_5 = 1;
}
