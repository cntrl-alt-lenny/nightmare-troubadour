#include "../game/ov016_shared.h"

/* This copies four words for an indexed lookup. The shared TextOffsets has only two named words. */
typedef struct {
    int unk0[4];
} TextOffsets;

typedef struct {
    int unk0[3][6];
} TextTable;

extern const TextOffsets data_ov016_0227f61c;
extern const TextTable data_ov016_0227fe50;
extern const TextTable data_ov016_0227fe98;
extern char *GameText_Get(int id);
extern void func_ov000_021bebc4(char *string, int waits);

void func_ov016_02278314(int index) {
    Ov016Work *work = &data_ov016_022800a0;
    TextOffsets offsets = data_ov016_0227f61c;

    switch (work->unk898) {
    case 0:
    case 1:
        if (work->unk890_24 != 0) {
            return;
        }
        func_ov000_021bebc4(GameText_Get(index + 0x141 + offsets.unk0[work->unk898]), 0);
        return;
    case 2: {
        TextTable table = data_ov016_0227fe50;

        if (work->unk890_24 != 0) {
            func_ov000_021bebc4(GameText_Get(table.unk0[work->unk890_0][work->unk890_16]), 0);
        } else {
            func_ov000_021bebc4(GameText_Get(table.unk0[0][work->unk890_0]), 0);
        }
        return;
    }
    case 3: {
        TextTable table = data_ov016_0227fe98;

        if (work->unk890_24 != 0) {
            func_ov000_021bebc4(GameText_Get(table.unk0[work->unk890_0][work->unk890_16]), 0);
        } else {
            func_ov000_021bebc4(GameText_Get(table.unk0[0][work->unk890_0]), 0);
        }
        return;
    }
    }
}
