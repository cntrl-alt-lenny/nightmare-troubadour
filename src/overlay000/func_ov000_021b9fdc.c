typedef struct {
    char pad0[0x54];
    void *unk54;
    int unk58;
    char pad5c[0x58];
    unsigned int unkb4_0 : 1;
    unsigned int unkb4_1 : 1;
} Obj;

extern void func_ov000_021b9018(void *);

void func_ov000_021b9fdc(Obj *obj)
{
    func_ov000_021b9018(obj->unk54);
    obj->unk58 = 0;
    obj->unkb4_1 = 0;
}
