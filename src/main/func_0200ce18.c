typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int m[12];
} Matrix43;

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
} Object3d;

#define REG_MTX_MODE (*(volatile u32 *)0x4000440)
#define REG_MTX_STORE (*(volatile u32 *)0x400044c)

extern Matrix43 data_02117c8c;
extern void Object3d_CopyMatrix(Matrix43 *src, Matrix43 *dst);
extern void Object3d_MakeTranslationMatrix(Matrix43 *matrix, int x, int y, int z);
extern void Object3d_MultiplyMatrices(Matrix43 *a, Matrix43 *b, Matrix43 *dst);
extern void Object3d_MakeRotationZ(int *m, int angle);
extern void Object3d_MakeRotationY(int *m, int angle);
extern void func_0201079c(int *m, int angle);
extern void Object3d_MakeScaleMatrix(Matrix43 *matrix, int x, int y, int z);
extern void G3_LoadMtx43(void *m);
extern void Object3d_ShiftMatrixBasis(int *p, int shift);

void func_0200ce18(Object3d *object, int nodeIndex, Matrix43 position, Matrix43 direction) {
    Matrix43 savedPosition;
    Matrix43 savedDirection;
    ModelNode *node;
    int i;

    if (!object) {
        return;
    }
    node = &object->nodes[nodeIndex];
    if (!node) {
        return;
    }
    Object3d_CopyMatrix(&position, &savedPosition);
    Object3d_CopyMatrix(&direction, &savedDirection);
    if (node->x || node->y || node->z) {
        Object3d_MakeTranslationMatrix(&data_02117c8c, node->x, node->y, node->z);
        Object3d_MultiplyMatrices(&position, &data_02117c8c, &position);
    }
    if (node->rotationZ) {
        Object3d_MakeRotationZ(data_02117c8c.m, node->rotationZ);
        Object3d_MultiplyMatrices(&position, &data_02117c8c, &position);
        Object3d_MultiplyMatrices(&direction, &data_02117c8c, &direction);
    }
    if (node->rotationY) {
        Object3d_MakeRotationY(data_02117c8c.m, node->rotationY);
        Object3d_MultiplyMatrices(&position, &data_02117c8c, &position);
        Object3d_MultiplyMatrices(&direction, &data_02117c8c, &direction);
    }
    if (node->rotationX) {
        func_0201079c(data_02117c8c.m, node->rotationX);
        Object3d_MultiplyMatrices(&position, &data_02117c8c, &position);
        Object3d_MultiplyMatrices(&direction, &data_02117c8c, &direction);
    }
    if (node->scaleX != 0x1000 || node->scaleY != 0x1000 || node->scaleZ != 0x1000) {
        Object3d_MakeScaleMatrix(&data_02117c8c, node->scaleX, node->scaleY, node->scaleZ);
        Object3d_MultiplyMatrices(&position, &data_02117c8c, &position);
    }
    node = &object->nodes[nodeIndex];
    if (!node) {
        return;
    }
    if (node->child != -1) {
        func_0200ce18(object, node->child, position, direction);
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
        func_0200ce18(object, node->sibling, savedPosition, savedDirection);
    }
}
