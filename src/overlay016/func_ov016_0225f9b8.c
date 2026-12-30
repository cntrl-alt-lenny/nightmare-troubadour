#include "game/memory_clear.h"

typedef struct {
    char pad0[0x754];
    int unk754;
    char pad758[0x138];
    signed int unk890_0 : 24;
    signed int unk890_24 : 4;
    signed int unk890_28 : 4;
    char pad894;
    unsigned char unk895;
} Ov016Work;

extern Ov016Work data_ov016_02269080;
extern void *G2_GetBG2ScrPtr(void);
extern void func_ov000_021b86fc(int arg0);
extern void func_ov000_021b86dc(int arg0);

void func_ov016_0225f9b8(void) {
    Ov016Work *work = &data_ov016_02269080;

    MI_CpuClearFast(G2_GetBG2ScrPtr(), 0x800);
    if (work->unk890_24 != 0) {
        work->unk895 = 10;
        work->unk754 = 0;
        return;
    }
    work->unk895 = 8;
    func_ov000_021b86fc(4);
    func_ov000_021b86dc(0);
}
