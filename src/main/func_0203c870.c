typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[4];
    u16 numFrames;
} AnmResource;

typedef struct {
    int frame;
    char pad4[4];
    AnmResource *resource;
} AnmObject;

extern void func_0203c258(AnmResource *resource, u32 index, int frame, void *result);

void func_0203c870(void *result, AnmObject *object, u32 index) {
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
