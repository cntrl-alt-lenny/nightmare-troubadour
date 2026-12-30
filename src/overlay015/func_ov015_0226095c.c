#include "game/ov000_shared.h"
#include "game/ov015_shared.h"

typedef struct {
    u8 unk0[2];
} Indices;

struct SoundEntry;

extern const Indices data_ov015_02269cc0;
extern Ov015State data_ov015_0226b4a8;
extern Ov000Unk *data_ov015_0226b018[];
extern Ov015Work data_ov015_0226a4a8;
extern u8 data_ov015_0226a56c[];
extern void func_ov015_02260bd0(int index);
extern Ov000Unk *func_ov015_02260ca0(int index);
extern int func_ov015_02260cd0(void);
extern void func_ov000_021b8c98(Ov000Unk *obj, unsigned int value);
extern void func_ov000_021b8c44(void *obj, void **value);
extern void func_ov000_021b8c34(void *obj, void **value);
extern void func_ov000_021b8c74(Ov000Unk *obj, int value);
extern void func_ov000_021b8c1c(Ov000Unk *obj, u32 value);
extern unsigned int func_ov000_021b8cb0(Ov000Unk *obj);
extern int func_ov000_021b8c54(Ov000Unk *obj);

int func_ov015_0226095c(void) {
    Indices indices = data_ov015_02269cc0;
    Ov000Unk *obj = data_ov015_0226b018[indices.unk0[data_ov015_0226b4a8.unk494_0]];
    Ov015Work *work = &data_ov015_0226a4a8;
    void *list = data_ov015_0226a56c;
    int phase = data_ov015_0226b4a8.unk49C_8;
    int done = 0;

    switch (phase) {
    case 0:
        break;
    case 1:
        func_ov015_02260bd0(0);
        func_ov000_021b8c98(func_ov015_02260ca0(0), 0);
        func_ov000_021b8c44(list, (void **)obj);
        func_ov000_021b8c98(obj, 1);
        func_ov000_021b8c74(obj, 0);
        func_ov000_021b8c1c(obj, 0);
        phase++;
    case 2:
        if (func_ov000_021b8cb0(obj) == 2) {
            func_ov000_021b8c34(list, (void **)obj);
            func_ov000_021b8c98(func_ov015_02260ca0(0), 1);
            work->unk14B0_20 = 1;
            Sound_PlayEffect(0x5b, -1, 0, 1);
            phase++;
        }
        break;
    case 3:
        if (!func_ov015_02260cd0()) {
            done = 1;
            phase = 0;
        }
        break;
    case 8:
        func_ov015_02260bd0(1);
        Sound_PlayEffect(0x5b, -1, 0, 1);
        phase++;
    case 9:
        if (!func_ov015_02260cd0()) {
            func_ov000_021b8c44(list, (void **)obj);
            func_ov000_021b8c98(obj, 1);
            func_ov000_021b8c74(obj, func_ov000_021b8c54(obj) - 0x1000);
            func_ov000_021b8c1c(obj, 1);
            work->unk14B0_20 = 0;
            phase++;
        }
        break;
    case 10:
        if (func_ov000_021b8cb0(obj) == 2) {
            func_ov000_021b8c34(list, (void **)obj);
            done = 1;
            phase = 0;
        }
        break;
    }
    work->unk149C_8 = (u8)phase;
    return done;
}
