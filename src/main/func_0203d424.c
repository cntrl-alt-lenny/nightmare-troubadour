typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[6];
    u16 numNodes;
    char pad8[4];
    u32 bits[];
} VisibilityResource;

typedef struct {
    int frame;
    char pad4[4];
    VisibilityResource *resource;
} AnmObject;

void func_0203d424(u32 *result, AnmObject *object, u32 index) {
    VisibilityResource *resource = object->resource;
    u32 bit = (object->frame >> 12) * resource->numNodes + index;

    *result = resource->bits[bit >> 5] & (1u << (bit & 0x1f));
}
