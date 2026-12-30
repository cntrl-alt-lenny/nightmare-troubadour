typedef struct {
    unsigned char pad0[0x330];
    unsigned char unk330;
} UnkStruct_0227d6c8;

extern UnkStruct_0227d6c8 data_ov011_0227d6c8;

void func_ov011_0226ad30(void) {
    data_ov011_0227d6c8.unk330 = 1;
}
