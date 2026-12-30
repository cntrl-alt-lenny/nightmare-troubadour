typedef struct {
    unsigned int unk0 : 24;
    unsigned int unk3 : 1;
    unsigned int pad3 : 7;
} Struct_ov000_0225cf34;

extern Struct_ov000_0225cf34 data_ov000_0225cf34;

void func_ov000_021c1c90(int value) {
    data_ov000_0225cf34.unk3 = value;
}
