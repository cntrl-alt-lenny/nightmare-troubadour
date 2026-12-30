typedef unsigned char u8;
typedef unsigned int u32;
typedef long long s64;

typedef struct {
    u8 pad0[4];
    int unk4;
    int unk8;
    u8 padC[0x10];
    u32 unk1C_0 : 8;
    u32 unk1C_8 : 4;
    u32 unk1C_12 : 9;
    u32 unk1C_21 : 1;
    u32 unk1C_22 : 1;
    u8 pad20[4];
} Ov015Entry;

typedef struct {
    u8 pad0[0x490];
    u8 unk490;
} Ov015State;

typedef struct {
    u8 pad0[0x1000];
    Ov015State unk1000;
} Ov015Work;

extern Ov015State data_ov015_0226b4a8;
extern Ov015Work data_ov015_0226a4a8;
extern Ov015Entry data_ov015_0226b424[];
extern int FX_Sqrt(int x);
extern u32 func_ov015_0226480c(Ov015Entry *self);

int func_ov015_02264470(int x, int y) {
    Ov015Work *work = &data_ov015_0226a4a8;
    int i;
    int best;
    Ov015Entry *entry;

    entry = data_ov015_0226b424;
    best = 0x7fffffff;
    i = 0;
    if (i < data_ov015_0226b4a8.unk490) {
        do {
            int dy = entry->unk8 - y;
            int dx = entry->unk4 - x;
            int distance = FX_Sqrt((int)(((s64)dx * dx + 0x800) >> 12) + (int)(((s64)dy * dy + 0x800) >> 12));

            if (distance < best && !func_ov015_0226480c(entry)) {
                best = distance;
            }
            i++;
            entry++;
        } while (i < work->unk1000.unk490);
    }
    return best;
}
