typedef struct {
    unsigned short unk0;
    unsigned char pad2[0x22];
} Unk021b1ce0;

extern Unk021b1ce0 data_021af778[];

int func_0203db70(int index) {
    return data_021af778[index].unk0;
}
