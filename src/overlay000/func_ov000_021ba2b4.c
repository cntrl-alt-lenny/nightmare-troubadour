typedef struct {
    char pad0[0xb4];
    unsigned unkB4_0 : 1;
    unsigned unkB4_1 : 1;
} Object;

void func_ov000_021ba2b4(Object *obj, unsigned value)
{
    obj->unkB4_1 = value;
}
