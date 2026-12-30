#include "game/ov000_shared.h"
#include "game/ov015_shared.h"

typedef unsigned char u8;
typedef unsigned int u32;

int func_ov015_0226053c(int index) {
    Ov015Work *work = &data_ov015_0226a4a8;
    int mode = data_ov015_0226b4a8.unk494_0;
    int flags = 0;
    int i;
    Ov000Unk *obj;

    if (index == data_ov015_0226b4a8.unk498 && work->unk14D0_24) {
        work->unk14D0_16 = 0;
        work->unk1498 = work->unk14D0_0;
    } else {
        work->unk14D0_0 = index;
    }
    work->unk14D0_24 = 0;

    for (i = 0; i < work->unkE9C; i++) {
        obj = work->unkB70[i];
        switch (mode) {
        case 0:
            switch (i) {
            case 3:
            case 4:
            case 24:
            case 25:
                continue;
            case 0:
            case 2:
            case 5:
            case 14:
            case 15:
            case 16:
            case 21:
            case 22:
            case 23:
            case 26:
            case 35:
            case 36:
            case 37:
                func_ov000_021b8c80(obj, 1);
                func_ov000_021b8c98(obj, 1);
                break;
            case 38:
            case 39:
                break;
            }
            if (index != -1 && index != work->unk1498) {
                if (i == index + 6 && work->unk14D0_16 == 0) {
                    func_ov000_021b8c1c(obj, 0);
                    func_ov000_021b8c98(obj, 1);
                    flags |= 1;
                }
                if (i == index + 0x1b && work->unk14D0_16 == 0) {
                    func_ov000_021b8c1c(obj, 0);
                    func_ov000_021b8c98(obj, 1);
                    flags |= 2;
                }
                if (i == work->unk1498 + 6) {
                    func_ov000_021b8c1c(obj, 1);
                    func_ov000_021b8c98(obj, 1);
                    func_ov000_021b8c74(obj, 15);
                    flags |= 4;
                }
                if (i == work->unk1498 + 0x1b) {
                    func_ov000_021b8c1c(obj, 1);
                    func_ov000_021b8c98(obj, 1);
                    func_ov000_021b8c74(obj, 15);
                    flags |= 8;
                }
            }
            break;
        case 1:
            switch (i) {
            case 3:
            case 4:
            case 24:
            case 25:
                continue;
            case 0:
            case 2:
            case 14:
            case 15:
            case 16:
            case 21:
            case 22:
            case 23:
            case 26:
            case 27:
            case 28:
            case 29:
                func_ov000_021b8c80(obj, 1);
                func_ov000_021b8c98(obj, 1);
                break;
            case 30:
            case 31:
                break;
            }
            if (index != -1 && index != work->unk1498) {
                if (i == index + 6 && work->unk14D0_16 == 0) {
                    func_ov000_021b8c1c(obj, 0);
                    func_ov000_021b8c98(obj, 1);
                    flags |= 1;
                }
                if (i == work->unk1498 + 6) {
                    func_ov000_021b8c1c(obj, 1);
                    func_ov000_021b8c98(obj, 1);
                    func_ov000_021b8c74(obj, 15);
                    flags |= 2;
                }
            }
            break;
        }
        func_ov000_021b8cec(obj);
    }

    if (flags != 0 && work->unk14D0_16 == 0) {
        work->unk1498 = work->unk1494_26;
        work->unk1494_26 = index;
    }
    if (work->unk14D0_16 != 0) {
        work->unk14D0_16--;
    }
    return 1;
}
