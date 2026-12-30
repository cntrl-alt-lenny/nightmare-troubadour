typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SoundRamp {
    int current;
    int target;
    s16 step;
    s16 frames;
} SoundRamp;

typedef struct SoundParams {
    int unk0;
    SoundRamp unk4;
    s16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u8 unk18;
    u8 unk19;
    u8 unk1a;
    signed char unk1b;
    u8 unk1c;
    u8 unk1d;
    u8 unk1e;
    u8 unk1f;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
    u8 unk24;
    char pad25[3];
} SoundParams;

typedef struct SoundEntry {
    char pad0[0xc];
    SoundParams unkc;
    u32 unk34;
    int unk38;
    int unk3c;
    SoundRamp unk40;
    u16 unk4c;
    signed char unk4e;
    char pad4f[2];
    signed char unk51;
    char pad52[6];
} SoundEntry;

extern s16 data_021ab714;
extern int data_021ab738;
extern SoundEntry *data_021ab73c;
extern SoundEntry *data_021ab740;
extern SoundEntry *data_021ab760[];
extern void func_0202e5cc(SoundEntry *entry, int frames);
extern int func_0202d1d0(u32 id, int volume, int frames);
extern int func_0202cbe8(SoundEntry *entry, int a, int b, int c, int d);
extern SoundEntry *func_0202d92c(u32 id, int slot, int value, int flags);
extern int func_0202d81c(void);
extern int func_0202d85c(void);

void func_0202e33c(SoundEntry *entry, int frames) {
    SoundEntry *pending;

    if (entry == 0) {
        return;
    }
    func_0202e5cc(entry, frames);
    for (;;) {
        if (data_021ab73c == 0 && data_021ab740 == 0) {
            return;
        }
        pending = data_021ab740;
        if (pending == 0 && data_021ab73c != 0) {
            SoundEntry *paused;
            int pausedCount;
            int total;
            int playing;
            SoundEntry *current;

            paused = 0;
            total = 0;
            pausedCount = 0;
            playing = 0;
            current = data_021ab760[0];
            if (current != 0 && current->unk4e >= 0) {
                total++;
                if (current->unk4c & 1) {
                    playing++;
                } else if (current->unk4c & 0x10) {
                    pausedCount++;
                    paused = current;
                }
            }
            current = data_021ab760[1];
            if (current != 0 && current->unk4e >= 0) {
                total++;
                if (current->unk4c & 1) {
                    playing++;
                } else if (current->unk4c & 0x10) {
                    pausedCount++;
                    paused = current;
                }
            }
            if (total >= 2) {
                break;
            }
            if (paused != 0 && pausedCount == 1) {
                paused->unk4c &= ~0x10;
                paused->unkc.unk1d = 127;
                /* the original passes the entry itself where an id is expected */
                func_0202d1d0((u32)paused, paused->unkc.unk1b, paused->unkc.unk23);
            }
            if (playing == 1) {
                func_0202cbe8(data_021ab73c, 0, entry->unkc.unk22, entry->unkc.unk24, data_021ab73c->unkc.unk23);
            }
            data_021ab73c = 0;
            data_021ab738 = -1;
            break;
        }
        if ((data_021ab760[0] != 0 && data_021ab760[0]->unk4e >= 0 && (data_021ab760[0]->unk4c & 0x11) == 0) ||
            (data_021ab760[1] != 0 && data_021ab760[1]->unk4e >= 0 && (data_021ab760[1]->unk4c & 0x11) == 0)) {
            pending = 0;
        }
        if (pending == 0) {
            break;
        }
        entry = func_0202d92c(pending->unk34, pending->unk51 | 0x8000, pending->unkc.unk12, pending->unk3c & ~0x6000);
        if (entry != 0) {
            data_021ab740 = 0;
            entry->unkc = pending->unkc;
            data_021ab714 = pending->unk51;
            data_021ab760[data_021ab714] = entry;
            pending->unk4c = 0;
            pending->unk4e = -1;
            pending->unk34 = 0;
            break;
        }
        if (func_0202d81c() != 0) {
            break;
        }
        data_021ab740 = 0;
    }
    func_0202d85c();
}
