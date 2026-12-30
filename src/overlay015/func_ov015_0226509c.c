#include "game/ov000_shared.h"
#include "game/ov015_shared.h"

typedef struct {
    int unk0[4];
} Indices;

extern const Indices data_ov015_02269d10;
extern Ov015Work data_ov015_0226a4a8;
extern void func_ov000_021b8c74(Ov000Unk *obj, int value);
extern void func_ov000_021b8c80(Ov000Unk *obj, u32 value);
extern void func_ov000_021b8c98(Ov000Unk *obj, unsigned int value);
extern void func_ov000_021b8cec(Ov000Unk *obj);

int func_ov015_0226509c(int frame, int arg1, int arg2) {
    Indices indices = data_ov015_02269d10;
    int i;

    for (i = 0; i < 4; i++) {
        Ov000Unk *obj = data_ov015_0226a4a8.unkB70[indices.unk0[i]];

        if (frame != -1) {
            func_ov000_021b8c74(obj, frame << 12);
        }
        if (arg1 != -1) {
            func_ov000_021b8c80(obj, arg1);
        }
        if (arg2 != -1) {
            func_ov000_021b8c98(obj, arg2);
        }
        func_ov000_021b8cec(obj);
    }
    return 1;
}
