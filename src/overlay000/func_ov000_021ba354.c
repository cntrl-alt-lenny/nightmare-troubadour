typedef struct {
    char pad0[0x5c];
    unsigned unk5c, unk60;
    int unk64, unk68;
} Object;

void func_ov000_021ba354(Object *obj, int x, int y)
{
    obj->unk64 = x + (obj->unk5c >> 1);
    obj->unk68 = y + (obj->unk60 >> 1);
}
