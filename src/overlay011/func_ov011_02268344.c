typedef struct {
    unsigned char pad0[0x334];
    unsigned char unk334;
} UnkStruct_0227d6c8;

extern UnkStruct_0227d6c8 data_ov011_0227d6c8;
extern void func_ov011_02267a38(void);

void func_ov011_02268344(void) {
    data_ov011_0227d6c8.unk334 = 10;
    func_ov011_02267a38();
}
