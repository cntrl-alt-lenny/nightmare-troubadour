typedef unsigned char u8;

typedef struct {
    u8 pad0[0x14];
    u8 unk14;
} Ov020Summon;

extern Ov020Summon data_ov020_0227f840;
extern int func_ov020_0223f928(void);

int func_ov020_0223f530(void) {
    if (data_ov020_0227f840.unk14 == 0) {
        data_ov020_0227f840.unk14 = 30;
    }
    return func_ov020_0223f928();
}
