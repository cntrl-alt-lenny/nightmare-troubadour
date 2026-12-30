typedef struct ThreadInfo {
    char pad0[0x14];
    void *unk14[16];
} ThreadInfo;

extern ThreadInfo data_021b2dd8;

int func_02048a10(void) {
    int i;

    for (i = 0; i < 16; i++) {
        if (data_021b2dd8.unk14[i] == 0) {
            return i;
        }
    }
    return -1;
}
