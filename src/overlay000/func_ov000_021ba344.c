typedef struct {
    char pad0[0x6c];
    int unk6c;
} Object;

void func_ov000_021ba344(Object *obj, int z)
{
    obj->unk6c = -z << 12;
}
