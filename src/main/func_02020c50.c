typedef unsigned short u16;

typedef struct Vec3 {
    int x, y, z;
} Vec3;

typedef struct Matrix43 {
    int m[12];
} Matrix43;

typedef struct Object3dView {
    Matrix43 position;
    Matrix43 direction;
    Vec3 eye;
    Vec3 target;
    Vec3 up;
    char pad84[0x1c];
    float unkA0;
} Object3dView;

typedef struct ScriptCamera {
    char pad0[0x68];
    Vec3 eye;
    Vec3 target;
    Vec3 up;
    Vec3 shake;
    char pad98[0x36];
    u16 active : 1;
} ScriptCamera;

#define REG_MTX_MODE (*(volatile unsigned int *)0x04000440)
#define REG_MTX_IDENTITY (*(volatile unsigned int *)0x04000454)

extern void G3i_LookAt_(Vec3 *eye, Vec3 *up, Vec3 *target, int load, int *out);
extern Object3dView *Object3d_GetView(int index);
extern void func_020422d8(int *in, int *out);
extern int func_0201f37c(const Matrix43 *src);
extern void G3i_PerspectiveW_(int a, int b, int aspect, int nearz, int farz, int scale, int load, int *out);

int func_02020c50(ScriptCamera *camera) {
    Matrix43 matrix, billboard;
    Vec3 eye, target;
    Object3dView *view;

    if (!camera->active) {
        return 1;
    }
    camera->eye.x <<= 4;
    camera->eye.y <<= 4;
    camera->eye.z <<= 4;
    camera->target.x <<= 4;
    camera->target.y <<= 4;
    camera->target.z <<= 4;
    camera->shake.x <<= 4;
    camera->shake.y <<= 4;
    camera->shake.z <<= 4;
    eye.x = camera->eye.x + camera->shake.x;
    eye.y = camera->eye.y + camera->shake.y;
    eye.z = camera->eye.z + camera->shake.z;
    target.x = camera->target.x + camera->shake.x;
    target.y = camera->target.y + camera->shake.y;
    target.z = camera->target.z + camera->shake.z;
    G3i_LookAt_(&eye, &camera->up, &target, 1, matrix.m);
    view = Object3d_GetView(0);
    view->position = matrix;
    view->direction = matrix;
    view->eye = eye;
    view->target = target;
    view->up = camera->up;
    view->unkA0 = 30.0f;
    Object3d_GetView(1);
    billboard = matrix;
    billboard.m[9] = 0;
    billboard.m[10] = 0;
    billboard.m[11] = 0;
    func_020422d8(billboard.m, billboard.m);
    func_0201f37c(&billboard);
    REG_MTX_MODE = 0;
    REG_MTX_IDENTITY = 0;
    G3i_PerspectiveW_(0x800, 0xddb, 0x1555, 0x100, 0x190000, 0x1000, 1, 0);
    REG_MTX_MODE = 3;
    REG_MTX_IDENTITY = 0;
    camera->eye.x >>= 4;
    camera->eye.y >>= 4;
    camera->eye.z >>= 4;
    camera->target.x >>= 4;
    camera->target.y >>= 4;
    camera->target.z >>= 4;
    camera->shake.x >>= 4;
    camera->shake.y >>= 4;
    camera->shake.z >>= 4;
    return 1;
}
