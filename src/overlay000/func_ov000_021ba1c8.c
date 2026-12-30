typedef struct {
    char pad0[0x54];
    void *unk54;
    int unk58;
    char pad5c[0x38];
    int unk94[8];
    unsigned int unkb4_0 : 1;
    unsigned int unkb4_1 : 1;
} Obj;

extern char *func_ov000_021b9d3c(void *, int *);

int func_ov000_021ba1c8(Obj *obj)
{
    if (obj->unkb4_0) {
        func_ov000_021b9d3c(obj->unk54, obj->unk94);
        obj->unkb4_0 = 0;
    }
    return 0;
}
