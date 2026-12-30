#include "game/model_resources.h"
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int frame;
    char pad4[4];
    G3dJointResource *resource;
} AnmObject;

extern void func_0203c258(G3dJointResource *resource, u32 index, int frame, G3dJointResult *result);

void func_0203c870(G3dJointResult *result, AnmObject *object, u32 index) {
    int frame;

    if (object->frame >= object->resource->numFrames << 12) {
        frame = (object->resource->numFrames << 12) - 1;
    } else if (object->frame < 0) {
        frame = 0;
    } else {
        frame = object->frame;
    }
    func_0203c258(object->resource, index, frame, result);
}
