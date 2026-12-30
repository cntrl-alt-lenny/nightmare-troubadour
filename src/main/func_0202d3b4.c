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
extern unsigned int func_0202f68c(unsigned int id);

/* The argument is either a sound id or already the address of an entry. */
SoundEntry *func_0202d3b4(u32 id) {
    SoundEntry *entry = data_021ab8f4;
    int i;

    if (id > 0xffff && (id & 0x8000000) == 0) {
        return (SoundEntry *)id;
    }
    id = func_0202f68c(id);
    for (i = 0; i < 26; i++, entry++) {
        if (entry->unk4e >= 0 && entry->unk34 == id) {
            return entry;
        }
    }
    return 0;
}
