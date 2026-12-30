typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x10];
    unsigned int unk10;
    char pad14[0xc];
} Unk0202fa88;

typedef struct {
    char pad0[7];
    u8 unk7;
} Unk021ab734;

typedef struct SoundEntry {
    int unk0;
    void *unk4;
    char pad8[4];
    void *unkc;
    char pad10[0xe];
    u16 unk1e;
    char pad20[0xc];
    signed char unk2c;
    char pad2d[7];
    u32 unk34;
    char pad38[4];
    int unk3c;
    char pad40[0xc];
    u16 unk4c;
    signed char unk4e;
    char pad4f;
    signed char unk50;
    signed char unk51;
    char pad52[6];
} SoundEntry;

extern u16 data_021ab708;
extern u16 data_021ab718;
extern Unk021ab734 *data_021ab734;
extern SoundEntry data_021ab8f4[26];

extern int func_0202ddd8(u32 id, int slot, u32 limit, int isEffect);
extern int func_0202e1b4(u32 id, int number);
extern int func_0202efdc(SoundEntry *self, u32 id);
extern void func_0202e5a4(void *p, int a);
extern int func_0202fe50(int a, int b);
extern void func_0202e118(SoundEntry *entry, u32 id);
extern int func_0202dfbc(u32 id);
extern int func_0202fe44(int a, int b, int c);
extern int func_02031fe0(void **owner, int stream, u32 id, int arg);
extern void func_0202e7a0(SoundEntry *p);
extern void func_0202dcc4(SoundEntry *p, int clear);
extern int func_0202cb2c(int id, int wantSize);
extern Unk0202fa88 *func_0202fa88(unsigned int id);

SoundEntry *func_0202d92c(u32 id, int slot, int value, int flags) {
    Unk021ab734 *def;
    int isEffect;
    u32 index;
    u32 kind;
    int load;
    int stream;
    int limit;
    Unk0202fa88 *block;
    int sameSound = 1;
    SoundEntry *entry;
    int number;

    if (!(data_021ab708 & 0x4000)) return 0;
    index = id & 0xffff;
    def = &data_021ab734[index];
    isEffect = id & 0x1000000;
    if (!isEffect && slot >= 0) {
        if (slot < 0x8000) return 0;
        slot &= 0xf;
    }
    limit = flags & 0xff;
    if (limit == 0) limit = 1;
    number = func_0202ddd8(id, slot, limit, flags & 0x1000);
    if (number < 0) return 0;
    if (!func_0202e1b4(id, number)) return 0;
    entry = &data_021ab8f4[number];
    kind = (id >> 20) & 0xf;
    if (func_0202efdc(entry, id)) return 0;
    if (kind == 4 || entry->unk34 != id) {
        sameSound = 0;
        func_0202e5a4(entry, sameSound);
    }
    if (isEffect && entry->unk34 == id && entry->unk2c != 0) {
        if (entry->unk2c - data_021ab718 > 0) return 0;
    }
    switch (kind) {
    case 1:
        load = func_0202fe50(id, flags);
        if (load) {
            func_0202e118(entry, id);
            entry->unk0 = load;
            entry->unk51 = slot;
            entry->unk1e = value;
            entry->unk4e = number;
        } else {
            return 0;
        }
        break;
    case 2:
        load = func_0202fe50(id, flags);
        if (load) {
            func_0202e118(entry, id);
            entry->unk0 = load;
            entry->unk51 = slot;
            entry->unk1e = value;
            entry->unk4e = number;
            sameSound = 0;
        } else {
            func_0202e5a4(entry, 0);
            return 0;
        }
        break;
    case 3:
        for (;;) {
            load = func_0202fe50(id, flags);
            if (load) {
                func_0202e118(entry, id);
                entry->unk0 = load;
                entry->unk51 = slot;
                entry->unk1e = value;
                entry->unk4e = number;
                break;
            }
            if (!func_0202dfbc(id)) return 0;
        }
        break;
    case 4:
        stream = number - 18;
        load = func_0202fe44(id, flags, stream);
        if (!load) return 0;
        if (!func_02031fe0(&entry->unk4, stream, id, 0)) {
            func_0202e5a4(entry, 0);
            return 0;
        }
        func_0202e118(entry, id);
        entry->unk0 = load;
        entry->unk51 = slot;
        entry->unk1e = value;
        entry->unk50 = stream;
        entry->unk4e = number;
        break;
    case 0:
    case 5:
    default:
        return 0;
    }
    entry->unk3c = flags;
    entry->unk2c = (def->unk7 & 0xf) * 2;
    if (sameSound) func_0202e7a0(entry);
    func_0202dcc4(entry, 0);
    if (func_0202cb2c(id, 1) > 0) {
        block = func_0202fa88(index | 0x8c00000);
        if (block) entry->unkc = block + 1;
    }
    return entry;
}
