#include "game/ov000_shared.h"

extern Ov000CameraView data_ov000_0225a720;
extern Ov000CameraView data_ov000_0225a774;
extern Ov000CameraView data_ov000_0225a7c8;
extern const short gSinCosTable[];
extern void func_ov000_021b8668(int x, int y, int z);

#define COSINE(angle) gSinCosTable[((angle) >> 4) * 2 + 1]
/* The way done, 0 to 0x2000, by a cosine: slow at both ends. */
#define WAY(t) (COSINE(((t) + 0x100) << 7) + 0x1000)
#define MOVED(start, delta, t) ((start) + (((delta) * WAY(t)) >> 13))

void func_ov000_021b8220(void) {
    Ov000Work *camera = &data_ov000_0225a6fc;
    Ov000CameraView *view = &data_ov000_0225a720;
    Ov000CameraView *start = &data_ov000_0225a774;
    Ov000CameraView *delta = &data_ov000_0225a7c8;
    int t;
    short x, y, z;

    if (data_ov000_0225a7fc.unk3e == 0) {
        return;
    }
    switch (data_ov000_0225a6fc.mode) {
    case 4:
        if (camera->unk144) {
            camera->unk144(&camera->unk13e);
        }
        return;
    }
    t = 0x100 - camera->unk13e;
    switch (camera->mode) {
    case 1:
    case 2:
    case 4:
        x = (unsigned short)-camera->angleX;
        y = (unsigned short)-camera->angleY;
        z = camera->angleZ;
        break;
    default:
        x = camera->angleX;
        y = camera->angleY;
        z = camera->angleZ;
    }
    if (camera->unk138) {
        x = MOVED(camera->unk132, camera->unk138, t);
    }
    if (camera->unk13a) {
        y = MOVED(camera->unk134, camera->unk13a, t);
    }
    if (camera->unk13c) {
        z = MOVED(camera->unk136, camera->unk13c, t);
    }
    func_ov000_021b8668(x, y, z);
    if (camera->unk128) {
        camera->distance = (short)MOVED(camera->unk124, camera->unk128, t);
    }
    if (delta->position.x) {
        view->position.x = MOVED(start->position.x, delta->position.x, t);
    }
    if (delta->position.y) {
        view->position.y = MOVED(start->position.y, delta->position.y, t);
    }
    if (delta->position.z) {
        view->position.z = MOVED(start->position.z, delta->position.z, t);
    }
    if (delta->target.x) {
        view->target.x = MOVED(start->target.x, delta->target.x, t);
    }
    if (delta->target.y) {
        view->target.y = MOVED(start->target.y, delta->target.y, t);
    }
    if (delta->target.z) {
        view->target.z = MOVED(start->target.z, delta->target.z, t);
    }
    camera->unk13e -= 2;
}
