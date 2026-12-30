typedef unsigned char u8;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    u8 padC[0x14];
    u8 unk20;
    u8 unk21;
    u8 pad22[2];
} Ov015Entry;

typedef struct {
    u8 pad0[0x490];
    u8 unk490;
} Ov015State;

typedef struct {
    u8 pad0[0xf7c];
    Ov015Entry unkF7C[34];
    u8 pad1444[0xc];
    int unk1450;
    int unk1454;
} Ov015Work;

extern Ov015State data_ov015_0226b4a8;
extern Ov015Work data_ov015_0226a4a8;
extern void func_ov015_02261680(void);
extern void func_ov015_02261200(int value);
extern void func_ov015_0226171c(int value);

int func_ov015_022615ac(int kind, int id) {
    Ov015Work *work = &data_ov015_0226a4a8;
    int i;
    int found;
    Ov015Entry *entry;

    for (i = 0; i < data_ov015_0226b4a8.unk490; i++) {
        entry = &work->unkF7C[i];
        found = 1;
        if (entry->unk21 == kind) {
            if (kind == 0 && entry->unk20 != id) {
                found = 0;
            }
            if (found) {
                work->unk1450 = entry->unk4;
                work->unk1454 = entry->unk8;
                func_ov015_02261680();
                func_ov015_02261200(1);
                func_ov015_0226171c(5);
                return 1;
            }
        }
    }
    return 0;
}
