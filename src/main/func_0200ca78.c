#include "nitro/fx_mtx.h"

typedef struct {
    int m[12];
} Matrix43;

typedef struct {
    Matrix43 matrix;
} Object3dView;

typedef struct {
    char pad0[0x41];
    s8 child;
    s8 sibling;
    char pad43[9];
    int scaleX;
    int scaleY;
    int scaleZ;
    u16 rotationX;
    u16 rotationY;
    u16 rotationZ;
    u16 pad5e;
    int x;
    int y;
    int z;
} ModelNode;

typedef struct {
    char pad0[8];
    ModelNode *nodes;
    int *matrixNodes;
    char pad10[0xc];
    int matrixCount;
    char pad20[0xc];
    int scaleShift;
    char pad30[0x58];
    int unk88_0 : 6;
    int nodeFrame : 16;
    int unk88_22 : 10;
    char pad8c[0xb10];
    int unkb9c;
    int unkba0;
    int unkba4;
    int unkba8;
} Object3d;

#define REG_MTX_MODE (*(volatile u32 *)0x4000440)
#define REG_MTX_STORE (*(volatile u32 *)0x400044c)

extern ModelNode data_02117cbc;
extern Matrix43 data_02117c8c;
extern void Object3d_CopyMatrix(Matrix43 *src, Matrix43 *dst);
extern void func_0200da08(Object3d *object, int index, int frame, ModelNode *out);
extern void Object3d_MakeTranslationMatrix(Matrix43 *matrix, int x, int y, int z);
extern void Object3d_MultiplyMatrices(Matrix43 *a, Matrix43 *b, Matrix43 *dst);
extern void Object3d_MakeRotationZ(int *m, int angle);
extern void Object3d_MakeRotationY(int *m, int angle);
extern void func_0201079c(int *m, int angle);
extern void Object3d_MakeScaleMatrix(Matrix43 *matrix, int x, int y, int z);
extern Object3dView *Object3d_GetView(int index);
extern int MTX_Inverse43(const MtxFx43 *src, MtxFx43 *dst);
extern void MTX_Concat43(Matrix43 *left, Matrix43 *right, Matrix43 *out);
extern void G3_LoadMtx43(void *m);
extern void Object3d_ShiftMatrixBasis(int *p, int shift);

void func_0200ca78(Object3d *object, int nodeIndex, Matrix43 position, Matrix43 direction) {
    Matrix43 savedPosition;
    Matrix43 savedDirection;
    int i;
    ModelNode *sample;
    ModelNode *node;

    if (!object) {
        return;
    }
    node = &object->nodes[nodeIndex];
    if (!node) {
        return;
    }
    Object3d_CopyMatrix(&position, &savedPosition);
    Object3d_CopyMatrix(&direction, &savedDirection);
    func_0200da08(object, nodeIndex, object->nodeFrame, &data_02117cbc);
    sample = &data_02117cbc;
    if (sample->x || sample->y || sample->z) {
        Object3d_MakeTranslationMatrix(&data_02117c8c, sample->x, sample->y, sample->z);
        Object3d_MultiplyMatrices(&position, &data_02117c8c, &position);
    }
    if (sample->rotationZ) {
        Object3d_MakeRotationZ(data_02117c8c.m, sample->rotationZ);
        Object3d_MultiplyMatrices(&position, &data_02117c8c, &position);
        Object3d_MultiplyMatrices(&direction, &data_02117c8c, &direction);
    }
    if (sample->rotationY) {
        Object3d_MakeRotationY(data_02117c8c.m, sample->rotationY);
        Object3d_MultiplyMatrices(&position, &data_02117c8c, &position);
        Object3d_MultiplyMatrices(&direction, &data_02117c8c, &direction);
    }
    if (sample->rotationX) {
        func_0201079c(data_02117c8c.m, sample->rotationX);
        Object3d_MultiplyMatrices(&position, &data_02117c8c, &position);
        Object3d_MultiplyMatrices(&direction, &data_02117c8c, &direction);
    }
    if (sample->scaleX != 0x1000 || sample->scaleY != 0x1000 || sample->scaleZ != 0x1000) {
        Object3d_MakeScaleMatrix(&data_02117c8c, sample->scaleX, sample->scaleY, sample->scaleZ);
        Object3d_MultiplyMatrices(&position, &data_02117c8c, &position);
    }
    if (object->unkba8 == nodeIndex) {
        Matrix43 inverse;
        Matrix43 current;

        MTX_Inverse43((const MtxFx43 *)(&Object3d_GetView(0)->matrix), (MtxFx43 *)&inverse);
        current = position;
        MTX_Concat43(&current, &inverse, &inverse);
        object->unkb9c = inverse.m[9];
        object->unkba0 = inverse.m[10];
        object->unkba4 = inverse.m[11];
    }
    node = &object->nodes[nodeIndex];
    if (!node) {
        return;
    }
    if (node->child != -1) {
        func_0200ca78(object, node->child, position, direction);
    }
    for (i = 0; i < object->matrixCount; i++) {
        if (nodeIndex == object->matrixNodes[i]) {
            REG_MTX_MODE = 2;
            G3_LoadMtx43(&direction);
            REG_MTX_STORE = i;
            REG_MTX_MODE = 1;
            Object3d_ShiftMatrixBasis(position.m, object->scaleShift);
            G3_LoadMtx43(&position);
            REG_MTX_STORE = i;
            break;
        }
    }
    if (node->sibling != -1) {
        func_0200ca78(object, node->sibling, savedPosition, savedDirection);
    }
}
