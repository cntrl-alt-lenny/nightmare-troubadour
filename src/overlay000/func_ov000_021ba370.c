typedef struct {
    char pad0[0x64];
    int unk64, unk68;
} Object;

void func_ov000_021ba370(Object *obj, int *x, int *y)
{
    *x = obj->unk64;
    *y = obj->unk68;
}
