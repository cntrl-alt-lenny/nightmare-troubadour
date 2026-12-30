/* The shared bitfields change the instructions that access the packed word. */
typedef struct {
    int unk0_0 : 4;
    int unk0_4 : 4;
    unsigned int unk0_8 : 16;
    unsigned int unk3 : 1;
    unsigned int pad3 : 7;
} Struct_ov000_0225cf34;

extern Struct_ov000_0225cf34 data_ov000_0225cf34;

int func_ov000_021c1c34(void) {
    return data_ov000_0225cf34.unk0_0 != data_ov000_0225cf34.unk0_4;
}
