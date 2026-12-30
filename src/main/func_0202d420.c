typedef struct {
    char pad0[0x34];
    int unk34;
} SoundEntry;

extern short data_021ab714;
extern SoundEntry *data_021ab760[];

int func_0202d420(void) {
    SoundEntry *entry;

    if (data_021ab714 >= 0) {
        entry = data_021ab760[data_021ab714];
        if (entry != 0) {
            return entry->unk34 & 0xffff;
        }
    }
    return -1;
}
