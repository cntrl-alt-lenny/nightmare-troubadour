typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SoundLoad {
    char pad0[0x5a];
    signed char unk5a;
} SoundLoad;

typedef struct SoundEntry {
    SoundLoad *unk0;
    char pad4[0x30];
    u32 unk34;
    char pad38[0x14];
    u16 unk4c;
    signed char unk4e;
    char pad4f[4];
    signed char unk53;
    char pad54[4];
} SoundEntry;

typedef struct SoundDef {
    u8 unk0;
    char pad1[7];
} SoundDef;

extern SoundDef *data_021ab734;
extern SoundEntry data_021ab9a4[16];
extern void func_0202e5a4(void *p, int a);

int func_0202dfbc(u32 id) {
    int i;
    SoundEntry *best;
    int limit;
    int priority;
    SoundEntry *entry;
    SoundEntry *other;
    int order;
    u32 entryId;
    SoundDef *def;

    if (((id >> 20) & 0xf) != 3) {
        return 0;
    }
    priority = data_021ab734[id & 0xffff].unk0 & 0x7f;
    other = 0;
    best = 0;
    entry = data_021ab9a4;
    limit = 0x8000;
    for (i = 0; i < 16; i++, entry++) {
        if (entry->unk4e < 0) {
            continue;
        }
        entryId = entry->unk34;
        def = &data_021ab734[entryId & 0xffff];
        order = entry->unk53;
        if (order < 0 || order >= limit) {
            continue;
        }
        if (((entryId >> 20) & 0xf) != 3) {
            continue;
        }
        if ((def->unk0 & 0x7f) > priority) {
            continue;
        }
        if (entry->unk0->unk5a == 1) {
            limit = order;
            best = entry;
        } else {
            other = entry;
        }
    }
    if (best == 0) {
        if (other == 0) {
            return 0;
        }
        id = other->unk34;
        entry = data_021ab9a4;
        for (i = 0; i < 16; i++, entry++) {
            if (entry->unk4e >= 0 && entry->unk34 == id) {
                func_0202e5a4(entry, 0);
            }
        }
        return 1;
    }
    func_0202e5a4(best, 0);
    return 1;
}
