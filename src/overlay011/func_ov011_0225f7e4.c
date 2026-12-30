typedef struct {
    char pad0[0x54];
    void *unk54;
    int unk58;
    char pad5c[0x58];
    unsigned int unkb4_0 : 1;
    unsigned int unkb4_1 : 1;
    char padb8[0x24];
} Obj;

extern void func_ov000_021b9fdc(Obj *obj);

void func_ov011_0225f7e4(Obj *objs)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        func_ov000_021b9fdc(&objs[i]);
    }
}
