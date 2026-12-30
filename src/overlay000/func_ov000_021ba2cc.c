typedef struct {
    char pad0[0xb4];
    unsigned unkB4_0 : 1;
    unsigned unkB4_1 : 1;
} Object;

unsigned func_ov000_021ba2cc(Object *obj)
{
    return obj->unkB4_1;
}
