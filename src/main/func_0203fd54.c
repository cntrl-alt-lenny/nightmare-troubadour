typedef struct {
    unsigned short unk0;
    unsigned char pad2[0x22];
} Unk021b1ce0;

extern Unk021b1ce0 data_021b1ce0[];

int func_0203fd54(int index) {
    return data_021b1ce0[index].unk0;
}
