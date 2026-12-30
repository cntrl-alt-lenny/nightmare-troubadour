typedef unsigned char u8;

typedef struct {
    u8 pad0[0x1ad];
    u8 unk1ad;
} UnkStruct_ov014_022601e0;

extern UnkStruct_ov014_022601e0 data_ov014_022601e0;

int func_ov014_0225f25c(void) {
    return data_ov014_022601e0.unk1ad > 14;
}
