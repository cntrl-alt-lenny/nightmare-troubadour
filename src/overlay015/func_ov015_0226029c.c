typedef unsigned char u8;

typedef struct {
    u8 pad0[0x20];
    u8 unk20;
    u8 pad21[3];
} Ov015Entry;

typedef struct {
    u8 pad0[0x4d8];
    int unk4D8;
} Ov015State;

typedef struct {
    u8 pad0[0x1490];
    u8 unk1490;
    u8 unk1491;
} Ov015Work;

extern Ov015State data_ov015_0226b4a8;
extern Ov015Work data_ov015_0226a4a8;
extern Ov015Entry data_ov015_0226b424[];
extern void func_ov015_02260390(Ov015Entry *entry);
extern int func_ov015_022646f4(void);

void func_ov015_0226029c(int id) {
    Ov015Work *work = &data_ov015_0226a4a8;
    Ov015Entry *entries = data_ov015_0226b424;
    int i;

    if (data_ov015_0226b4a8.unk4D8 != 0) {
        return;
    }
    if (id != 0) {
        for (i = work->unk1491; i < work->unk1490; i++) {
            if (id == entries[i].unk20) {
                func_ov015_02260390(&entries[i]);
            }
        }
    } else {
        for (i = work->unk1491; i < work->unk1490; i++) {
            if (entries[i].unk20 != func_ov015_022646f4()) {
                func_ov015_02260390(&entries[i]);
            }
        }
    }
}
