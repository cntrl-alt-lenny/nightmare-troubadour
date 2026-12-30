typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int m[12];
} Matrix43;

typedef struct Object3dView {
    Matrix43 position;
    Matrix43 direction;
    char pad60[0x48];
    int enabled;
    char padac[4];
    void (*update)(struct Object3dView *view);
} Object3dView;

typedef struct {
    int x;
    int y;
    int z;
    u16 rotationX;
    u16 rotationY;
    u16 rotationZ;
    u16 pad12;
    int scaleX;
    int scaleY;
} Transform;

typedef struct Object3d {
    char pad0[0x30];
    Transform transform;
    char pad4c[0x10];
    void (*draw)(struct Object3d *object, int unk1);
    char pad60[8];
    u32 used : 1;
    u32 uploading : 1;
    u32 ready : 1;
    u32 unk68_3 : 7;
    u32 rotateXFirst : 1;
    u32 unk68_11 : 21;
    char pad6c[0x14];
    u32 unk80_0 : 21;
    u32 view : 4;
    u32 unk80_25 : 7;
    void *nodeAnimation;
    int nodeAnimationOn : 1;
    int unk88_1 : 31;
    char pad8c[0xcd8];
    struct Object3d *parent;
} Object3d;

#define REG_MTX_MODE (*(volatile u32 *)0x4000440)
#define REG_MTX_IDENTITY (*(volatile u32 *)0x4000454)

extern Object3d data_02117d28[0x80];

extern Object3dView *Object3d_GetView(int index);
extern void func_0200a1c0(void);
extern void Object3d_CopyMatrix(Matrix43 *src, Matrix43 *dst);
extern void Object3d_MakeTranslationMatrix(Matrix43 *matrix, int x, int y, int z);
extern void Object3d_MultiplyMatrices(Matrix43 *a, Matrix43 *b, Matrix43 *dst);
extern void func_0201079c(int *m, int angle);
extern void Object3d_MakeRotationY(int *m, int angle);
extern void Object3d_MakeRotationZ(int *m, int angle);
extern void Object3d_MakeScaleMatrix(Matrix43 *matrix, int x, int y, int z);
extern void func_0200ca78(Object3d *object, int nodeIndex, Matrix43 position, Matrix43 direction);
extern void func_0200ce18(Object3d *object, int nodeIndex, Matrix43 position, Matrix43 direction);

void func_0200aec4(void) {
    int viewIndex, i;
    Object3dView *view;
    Object3d *object;
    Transform *transform;
    Matrix43 position, direction, temp, viewPosition, viewDirection;

    Object3d_GetView(0);
    func_0200a1c0();
    for (viewIndex = 0; viewIndex < 2; viewIndex++) {
        view = Object3d_GetView(viewIndex);
        if (view->enabled) {
            if (view->update) {
                view->update(view);
            }
            REG_MTX_MODE = 3;
            REG_MTX_IDENTITY = 0;
            REG_MTX_MODE = 2;
            Object3d_CopyMatrix(&view->position, &viewPosition);
            Object3d_CopyMatrix(&view->direction, &viewDirection);
            for (i = 0; i < 0x80; i++) {
                object = &data_02117d28[i];
                if (object->view == viewIndex && (!object->parent || !object->parent->uploading) &&
                    !object->uploading && object->used && object->ready) {
                    transform = &object->transform;
                    Object3d_CopyMatrix(&viewPosition, &position);
                    Object3d_CopyMatrix(&viewDirection, &direction);
                    if (transform->x || transform->y || transform->z) {
                        Object3d_MakeTranslationMatrix(&temp, transform->x, transform->y,
                            transform->z);
                        Object3d_MultiplyMatrices(&position, &temp, &position);
                    }
                    if (object->rotateXFirst) {
                        if (transform->rotationX) {
                            func_0201079c(temp.m, transform->rotationX);
                            Object3d_MultiplyMatrices(&position, &temp, &position);
                            Object3d_MultiplyMatrices(&direction, &temp, &direction);
                        }
                        if (transform->rotationY) {
                            Object3d_MakeRotationY(temp.m, transform->rotationY);
                            Object3d_MultiplyMatrices(&position, &temp, &position);
                            Object3d_MultiplyMatrices(&direction, &temp, &direction);
                        }
                        if (transform->rotationZ) {
                            Object3d_MakeRotationZ(temp.m, transform->rotationZ);
                            Object3d_MultiplyMatrices(&position, &temp, &position);
                            Object3d_MultiplyMatrices(&direction, &temp, &direction);
                        }
                    } else {
                        if (transform->rotationZ) {
                            Object3d_MakeRotationZ(temp.m, transform->rotationZ);
                            Object3d_MultiplyMatrices(&position, &temp, &position);
                            Object3d_MultiplyMatrices(&direction, &temp, &direction);
                        }
                        if (transform->rotationY) {
                            Object3d_MakeRotationY(temp.m, transform->rotationY);
                            Object3d_MultiplyMatrices(&position, &temp, &position);
                            Object3d_MultiplyMatrices(&direction, &temp, &direction);
                        }
                        if (transform->rotationX) {
                            func_0201079c(temp.m, transform->rotationX);
                            Object3d_MultiplyMatrices(&position, &temp, &position);
                            Object3d_MultiplyMatrices(&direction, &temp, &direction);
                        }
                    }
                    if (transform->scaleX != 0x1000 || transform->scaleY != 0x1000) {
                        /* The Y scale is used for Z too. */
                        Object3d_MakeScaleMatrix(&temp, transform->scaleX, transform->scaleY,
                            transform->scaleY);
                        Object3d_MultiplyMatrices(&position, &temp, &position);
                    }
                    if (object->nodeAnimation) {
                        if (object->nodeAnimationOn) {
                            func_0200ca78(object, 0, position, direction);
                        }
                    } else {
                        func_0200ce18(object, 0, position, direction);
                    }
                    object->draw(object, 0);
                }
            }
        }
    }
}
