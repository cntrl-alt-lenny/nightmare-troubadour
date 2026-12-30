typedef struct {
    char pad0[0xf4];
    unsigned short unkf4;
} Unk_020974a8;

extern Unk_020974a8 data_020974a8;

unsigned int func_02018b18(void) {
    return data_020974a8.unkf4;
}
