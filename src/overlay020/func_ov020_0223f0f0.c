typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0x12];
    u16 unk12_0 : 1;
    u16 unk12_1 : 1;
    u16 unk12_2 : 14;
} Ov020Summon;

extern Ov020Summon data_ov020_0227f840;
extern int func_ov020_0223f928(void);

int func_ov020_0223f0f0(void) {
    if (data_ov020_0227f840.unk12_1) {
        return 1;
    }
    return func_ov020_0223f928();
}
