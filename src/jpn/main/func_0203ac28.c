#include "../game/library_objects.h"
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int frame;
    char pad4[4];
    void *resource;
} AnmObject;

extern void func_0203ad34(void *resource, u16 index, int frame, G3dMatResult *result);

void func_0203ac28(G3dMatResult *result, AnmObject *object, u32 index) {
    func_0203ad34(object->resource, (u16)index, object->frame >> 12, result);
    result->texImageParam &= ~0xc0000000;
    result->texImageParam |= 0x40000000;
    result->flags |= 8;
}
