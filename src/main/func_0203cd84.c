typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int frame;
    char pad4[4];
    void *resource;
} AnmObject;

typedef struct {
    u32 flags;
    char pad4[0xc];
    u32 unk10;
} MaterialResult;

extern void func_0203ce90(void *resource, u16 index, int frame, MaterialResult *result);

void func_0203cd84(MaterialResult *result, AnmObject *object, u32 index) {
    func_0203ce90(object->resource, (u16)index, object->frame >> 12, result);
    result->unk10 &= ~0xc0000000;
    result->unk10 |= 0x40000000;
    result->flags |= 8;
}
