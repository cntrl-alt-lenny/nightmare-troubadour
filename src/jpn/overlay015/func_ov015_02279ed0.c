#include "../game/ov000_shared.h"
#include "../game/ov015_shared.h"

typedef struct {
    int unk0[4];
} Indices;

extern const Indices data_ov015_0227e970;

int func_ov015_02279ed0(int frame, int arg1, int arg2) {
    Indices indices = data_ov015_0227e970;
    int i;

    for (i = 0; i < 4; i++) {
        Ov000Unk *obj = data_ov015_0227f108.unkB70[indices.unk0[i]];

        if (frame != -1) {
            func_ov000_021b6ac8(obj, frame << 12);
        }
        if (arg1 != -1) {
            func_ov000_021b6ad4(obj, arg1);
        }
        if (arg2 != -1) {
            func_ov000_021b6aec(obj, arg2);
        }
        func_ov000_021b6b40(obj);
    }
    return 1;
}
