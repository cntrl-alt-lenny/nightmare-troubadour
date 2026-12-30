typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    void *unk0;
    u32 unk4_0 : 1;
    u32 unk4_1 : 2;
    u32 unk4_3 : 29;
} Ov000Unk;

typedef struct {
    int unk0[2][2][5];
} IndexTable;

typedef struct {
    u8 pad0[0x70];
    u8 unk70[0xb00];
    Ov000Unk *unkB70[4];
} Ov015Work;

typedef struct {
    u8 pad0[0x494];
    u32 unk494_0 : 5;
    u32 unk494_5 : 27;
} Ov015State;

extern Ov015Work data_ov015_0226a4a8;
extern IndexTable data_ov015_02269ecc;
extern Ov015State data_ov015_0226b4a8;
extern void func_02037148(void *obj, void *value);
extern void func_02037224(void *obj, void *value);
extern void func_ov000_021b8c98(Ov000Unk *obj, unsigned int value);

static inline int GetIndex(IndexTable table, int row, int column) {
    return table.unk0[data_ov015_0226b4a8.unk494_0][row][column];
}

void func_ov015_0226390c(int arg0, int arg1) {
    Ov015Work *work = &data_ov015_0226a4a8;
    int i;

    for (i = 0; i < 2; i++) {
        IndexTable table = data_ov015_02269ecc;
        int next = GetIndex(table, i, arg0);
        int prev = GetIndex(table, i, arg1);

        if (next != -1) {
            func_02037148(work->unk70, work->unkB70[prev]->unk0);
        }
        if (next != -1) {
            func_02037224(work->unk70, work->unkB70[next]->unk0);
            func_ov000_021b8c98(work->unkB70[next], 1);
        }
    }
}
