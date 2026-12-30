typedef unsigned char u8;

typedef struct {
    u8 pad0[0x5cc];
    u8 unk5cc : 3;
    u8 pad5cc : 5;
} Struct_02096fa8;

extern Struct_02096fa8 data_02096fa8;

int func_ov000_021c2288(int *args) {
    data_02096fa8.unk5cc = args[1];
    return 1;
}
