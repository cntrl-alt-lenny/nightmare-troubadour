typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x100];
    int unk100;
    u32 unk104_0 : 1;
    u32 unk104_1 : 4;
    u32 unk104_5 : 27;
} Ov011_02279a78;

extern Ov011_02279a78 data_ov011_02279a78;

void func_ov011_02265530(void) {
    data_ov011_02279a78.unk104_1 = 1;
}
