typedef struct {
    char pad0[0x5c];
    int unk5c, unk60;
} Object;

void func_ov000_021ba2f0(Object *obj, int x, int y)
{
    obj->unk5c = x;
    obj->unk60 = y;
}
