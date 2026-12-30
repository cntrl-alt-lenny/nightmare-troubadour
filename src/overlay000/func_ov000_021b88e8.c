typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef long long s64;

typedef struct {
    int x;
    int y;
    int z;
} Vec3;

typedef struct {
    Vec3 position;
    Vec3 target;
    Vec3 up;
} CameraView;

typedef struct {
    char pad0[0x24];
    CameraView view;
    char pad48[0xd8];
    int distance;
    char pad124[8];
    s16 angleX;
    s16 angleY;
    s16 angleZ;
    char pad132[0xe];
    s32 mode : 4;
    s32 unk140_4 : 28;
} Ov000Work;

#define FX_MUL(a, b) ((int)(((s64)(a) * (b) + 0x800) >> 12))
#define SINE(angle) gSinCosTable[((angle) >> 4) * 2]
#define COSINE(angle) gSinCosTable[((angle) >> 4) * 2 + 1]

extern Ov000Work data_ov000_0225a6fc;
extern const short gSinCosTable[];

void func_ov000_021b88e8(Ov000Work *camera) {
    CameraView *view = &camera->view;
    s16 x, y, z;
    int sinX, cosX, sinY, cosY, sinZ, cosZ;

    Ov000Work *chosen = &data_ov000_0225a6fc;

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
