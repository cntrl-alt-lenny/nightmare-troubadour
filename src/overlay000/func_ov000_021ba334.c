typedef struct {
    char pad0[0x6c];
    int unk6c;
} Object;

int func_ov000_021ba334(Object *obj)
{
    return -obj->unk6c >> 12;
}
