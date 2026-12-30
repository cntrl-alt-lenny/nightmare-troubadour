typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SoundEntry {
    char pad0[0x27];
    signed char unk27;
    u8 unk28;
    u8 unk29;
    char pad2a[0xa];
    u32 unk34;
    char pad38[0x14];
    u16 unk4c;
    signed char unk4e;
    char pad4f[9];
} SoundEntry;

typedef struct {
    int unk0;
    int unk4;
    short unk8;
    unsigned short unka;
    int unkc;
} CategoryVolume;

typedef struct {
    u16 unk0;
    char pad2[0xe];
} CategoryScale;

extern CategoryVolume data_021ab7a4[];
extern CategoryScale data_021ab7b0[];
extern int Div(int num, int denom);

int func_0202d28c(SoundEntry *entry) {
    int category = 0;
    int volume;

    if (entry->unk34 & 0x1000000) {
        category = 1;
        if (entry->unk34 & 0x2000000) {
            category = 2;
        }
    }
    if (entry->unk29 == 0) {
        return 0;
    }
    volume = Div(entry->unk27 * entry->unk28, 127);
    volume = Div(volume * (data_021ab7a4[category].unk0 >> 8), 127);
    return Div(volume * data_021ab7b0[category].unk0, 127);
}
