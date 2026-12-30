#include "game/ov000_shared.h"
#include "game/ov015_shared.h"

typedef struct {
    int unk0[2][2][5];
} IndexTable;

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
            func_02037148(work->unk70_, work->unkB70[prev]->unk0);
        }
        if (next != -1) {
            func_02037224(work->unk70_, work->unkB70[next]->unk0);
            func_ov000_021b8c98(work->unkB70[next], 1);
        }
    }
}
