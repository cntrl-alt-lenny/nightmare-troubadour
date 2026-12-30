typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SoundEntry {
    char pad0[0x34];
    u32 unk34;
    char pad38[0x14];
    u16 unk4c;
    signed char unk4e;
    char pad4f[9];
} SoundEntry;

extern SoundEntry data_021ab8f4[26];
extern void func_0202e33c(SoundEntry *entry, int frames);

int func_0202efdc(SoundEntry *self, u32 id) {
    u32 i;
    int result;
    SoundEntry *entry = data_021ab8f4;

    if (id == 0) {
        id = self->unk34;
    }
    result = 0;
    for (i = 0; i < 26; i++, entry++) {
        if (entry->unk4e >= 0 && entry->unk34 == id && (entry->unk4c & 0x4000)
                && (entry->unk34 & 0x1000000) && entry != self) {
            result = 1;
            if (id == 0) {
                func_0202e33c(entry, 0);
            }
        }
    }
    return result;
}
