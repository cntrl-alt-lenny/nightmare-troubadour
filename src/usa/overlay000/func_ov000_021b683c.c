#include "../game/ov000_shared.h"
#include "../game/angle_tables.h"

typedef short s16;
typedef long long s64;

#define FX_MUL(a, b) ((int)(((s64)(a) * (b) + 0x800) >> 12))
#define SINE(angle) gSinCosTable[((angle) >> 4) * 2]
#define COSINE(angle) gSinCosTable[((angle) >> 4) * 2 + 1]

void func_ov000_021b683c(Ov000Work *camera) {
    Ov000CameraView *view = &camera->view;
    s16 x, y, z;
    int sinX, cosX, sinY, cosY, sinZ, cosZ;

    Ov000Work *chosen = &data_ov000_0227175c;

    switch (chosen->mode) {
    case 1:
    case 2:
    case 4:
        x = (u16)-chosen->angleX;
        y = (u16)-chosen->angleY;
        z = chosen->angleZ;
        break;
    default:
        x = chosen->angleX;
        y = chosen->angleY;
        z = chosen->angleZ;
        break;
    }
    sinX = SINE((u16)x);
    cosX = COSINE((u16)x);
    sinY = SINE((u16)y);
    cosY = COSINE((u16)y);
    sinZ = SINE((u16)z);
    cosZ = COSINE((u16)z);

    switch (camera->mode) {
    case 0:
        view->position.x = (cosX * camera->distance) >> 12;
        view->position.y = (sinX * camera->distance) >> 12;
        view->position.z = (cosX * camera->distance) >> 12;
        view->position.x = view->target.x + ((view->position.x * sinY) >> 12);
        view->position.y = view->position.y + view->target.y;
        view->position.z = view->target.z + ((view->position.z * cosY) >> 12);
        break;
    case 1:
    case 2:
    case 4:
        view->target.x = (cosX * camera->distance) >> 12;
        view->target.y = (sinX * camera->distance) >> 12;
        view->target.z = (cosX * camera->distance) >> 12;
        view->target.x = view->position.x + ((view->target.x * sinY) >> 12);
        view->target.y = view->target.y + view->position.y;
        view->target.z = view->position.z - ((view->target.z * cosY) >> 12);
        break;
    }
    view->up.x = FX_MUL(sinZ, cosY);
    view->up.y = cosZ;
    view->up.z = -FX_MUL(sinZ, sinY);
}
