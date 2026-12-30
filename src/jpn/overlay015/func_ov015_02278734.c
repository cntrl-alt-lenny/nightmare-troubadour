#include "../game/ov000_shared.h"
#include "../game/ov015_shared.h"
#include "../game/library_objects.h"

typedef struct {
    int unk0[2][2][5];
} IndexTable;

extern IndexTable data_ov015_0227eb2c;
extern void func_02034fbc(G3dRenderObj *obj, G3dAnmObj *arg);
extern void func_02035098(G3dRenderObj *render, G3dAnmObj *obj);

static inline int GetIndex(IndexTable table, int row, int column) {
    return table.unk0[data_ov015_02280108.unk494_0][row][column];
}

void func_ov015_02278734(int arg0, int arg1) {
    Ov015Work *work = &data_ov015_0227f108;
    int i;

    for (i = 0; i < 2; i++) {
        IndexTable table = data_ov015_0227eb2c;
        int next = GetIndex(table, i, arg0);
        int prev = GetIndex(table, i, arg1);

        if (next != -1) {
            func_02034fbc(work->unk70, work->unkB70[prev]->unk0);
        }
        if (next != -1) {
            func_02035098(work->unk70, work->unkB70[next]->unk0);
            func_ov000_021b6aec(work->unkB70[next], 1);
        }
    }
}
