#include "../game/ov000_shared.h"

typedef short s16;

void func_ov000_021b64bc(int x, int y, int z) {
    Ov000Work *work = &data_ov000_0226f57c;

    switch (work->mode) {
    case 1:
    case 2:
    case 4:
        work->angleX = -x;
        work->angleY = -y;
        work->angleZ = z;
        return;
    }
    work->angleX = x;
    work->angleY = y;
    work->angleZ = z;
}
