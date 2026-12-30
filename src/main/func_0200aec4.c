#include "game/object3d.h"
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
    ObjectTransform *transform;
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
                        if (object->nodeState.on) {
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
