#include "../game/display_load.h"
#include "../game/script_objects.h"
#include <nitro/io.h>
typedef unsigned short u16;

extern void func_02041670(int *in, int *out);
extern int func_0201f1d4(const Matrix43 *src);

int func_02020aa8(ScriptCamera *camera) {
    Matrix43 matrix, billboard;
    Vec3 eye, target;
    Object3dView *view;

    if (!camera->active) {
        return 1;
    }
    camera->eye.x = (u32)camera->eye.x << 4;
    camera->eye.y = (u32)camera->eye.y << 4;
    camera->eye.z = (u32)camera->eye.z << 4;
    camera->target.x = (u32)camera->target.x << 4;
    camera->target.y = (u32)camera->target.y << 4;
    camera->target.z = (u32)camera->target.z << 4;
    camera->shake.x = (u32)camera->shake.x << 4;
    camera->shake.y = (u32)camera->shake.y << 4;
    camera->shake.z = (u32)camera->shake.z << 4;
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
    func_02041670(billboard.m, billboard.m);
    func_0201f1d4(&billboard);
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
