typedef struct {
    char pad0[0x4c];
    unsigned short unk4c;
    signed char unk4e;
    char pad4f[9];
} Unk021ab8f4;

extern Unk021ab8f4 data_021ab8f4[26];

int func_0202d81c(void) {
    Unk021ab8f4 *entry = data_021ab8f4;
    int i;

    for (i = 0; i < 26; i++, entry++) {
        if (entry->unk4e >= 0 && (entry->unk4c & 0x11) == 0) {
            return 1;
        }
    }
    return 0;
}
