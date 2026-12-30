#include "../game/ov000_shared.h"
#include "../game/ov015_shared.h"
#include "../game/library_objects.h"

typedef struct {
    int unk0[2][2][5];
} IndexTable;

extern IndexTable data_ov015_02280d6c;
extern void func_02034ffc(G3dRenderObj *obj, G3dAnmObj *arg);
extern void func_020350d8(G3dRenderObj *render, G3dAnmObj *obj);

static inline int GetIndex(IndexTable table, int row, int column) {
    return table.unk0[data_ov015_02282348.unk494_0][row][column];
}

void func_ov015_0227a914(int arg0, int arg1) {
    Ov015Work *work = &data_ov015_02281348;
    int i;

    for (i = 0; i < 2; i++) {
        IndexTable table = data_ov015_02280d6c;
        int next = GetIndex(table, i, arg0);
        int prev = GetIndex(table, i, arg1);

        if (next != -1) {
            func_02034ffc(work->unk70, work->unkB70[prev]->unk0);
        }
        if (next != -1) {
            func_020350d8(work->unk70, work->unkB70[next]->unk0);
            func_ov000_021b6bec(work->unkB70[next], 1);
        }
    }
}
