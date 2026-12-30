#include "game/library_objects.h"
#include "game/ov000_shared.h"
#include "game/ov015_shared.h"

extern Ov015State data_ov015_0226b4a8;
extern Ov015Work data_ov015_0226a4a8;
extern void G3d_SetAllLightMasks(G3dModel *model, int lights);

void func_ov015_02262528(void) {
    Ov015Work *work = &data_ov015_0226a4a8;
    int lights;
    u32 i = 0;

    if (data_ov015_0226b4a8.unk494_13 == 0) {
        return;
    }
    do {
        switch (i) {
        case 0:
            lights = 8;
            break;
        case 0x12:
            lights = 6;
            break;
        default:
            lights = 7;
            break;
        }
        G3d_SetAllLightMasks(work->unkAF0[i], lights);
        i++;
    } while (i < work->unk1000.unk494_13);
}
