typedef struct {
    char pad0[0x5c];
    int unk5c, unk60;
} Object;

void func_ov000_021ba2dc(Object *obj, int *x, int *y)
{
    *x = obj->unk5c;
    *y = obj->unk60;
}
