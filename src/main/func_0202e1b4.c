typedef unsigned char u8;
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

typedef struct SoundDef {
    u8 unk0;
    char pad1[7];
} SoundDef;

extern SoundEntry data_021ab8f4[26];
extern SoundDef *data_021ab734;

int func_0202e1b4(u32 id, int number) {
    SoundEntry *entry = &data_021ab8f4[number];
    int priority;
    int entryPriority;

    if (entry->unk4e < 0) {
        return 1;
    }
    priority = data_021ab734[id & 0xffff].unk0 & 0x7f;
    entryPriority = data_021ab734[entry->unk34 & 0xffff].unk0 & 0x7f;
    return priority >= entryPriority;
}
