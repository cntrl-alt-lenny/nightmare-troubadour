typedef struct {
    unsigned char pad0[0x3c];
    unsigned int unk3c_0 : 16;
    unsigned int unk3c_16 : 1;
    unsigned int unk3c_17 : 15;
} Struct_ov000_0225d1d4;

extern Struct_ov000_0225d1d4 data_ov000_0225d1d4;

int func_ov000_021c308c(void) {
    return data_ov000_0225d1d4.unk3c_16;
}
