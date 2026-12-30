#include "../game/ov015_shared.h"

typedef long long s64;
extern int FX_Sqrt(int x);
extern u32 func_ov015_02279640(Ov015Entry *self);

int func_ov015_022792a4(int x, int y) {
    Ov015Work *work = &data_ov015_0227f108;
    int i;
    int best;
    Ov015Entry *entry;

    entry = data_ov015_02280084;
    best = 0x7fffffff;
    i = 0;
    if (i < data_ov015_02280108.unk490) {
        do {
            int dy = entry->unk8 - y;
            int dx = entry->unk4 - x;
            int distance = FX_Sqrt((int)(((s64)dx * dx + 0x800) >> 12) + (int)(((s64)dy * dy + 0x800) >> 12));

            if (distance < best && !func_ov015_02279640(entry)) {
                best = distance;
            }
            i++;
            entry++;
        } while (i < work->unk1000.unk490);
    }
    return best;
}
