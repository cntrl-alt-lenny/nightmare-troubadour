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

extern int data_021ab740;
extern SoundEntry data_021ab8f4[26];
extern int data_021ab73c;
extern int data_021ab738;
extern SoundEntry *func_0202d3b4(u32 id);
extern void func_0202e33c(SoundEntry *entry, int frames);

int func_0202e214(u32 id, int frames) {
    SoundEntry *found;
    int i;
    u32 mask;
    u32 wanted;
    SoundEntry *entry;
    u32 bits;

    found = func_0202d3b4(id);
    if (found != 0) {
        func_0202e33c(found, frames);
        return 1;
    }
    mask = 0;
    switch (id) {
    case 0x8f00000:
        wanted = 0;
        data_021ab740 = 0;
        break;
    case 0x8f00001:
        wanted = 0x1000000;
        break;
    case 0x8f00003:
        mask = 0x1000000;
    case 0x8f00002:
        wanted = 0x3000000;
        break;
    case 0x8f00004:
        wanted = -1;
        data_021ab740 = 0;
        break;
    default:
        return 0;
    }
    entry = data_021ab8f4;
    for (i = 0; i < 26; i++, entry++) {
        if (entry->unk4e < 0) {
            continue;
        }
        bits = entry->unk34 & 0x3000000;
        if (bits == wanted || (bits & mask)) {
            if (entry->unk4c & 0x11) {
                data_021ab73c = 0;
                data_021ab738 = -1;
            }
            func_0202e33c(entry, frames);
        }
    }
    return 1;
}
