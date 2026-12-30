typedef struct {
    char pad0[0x54];
    void *unk54;
    int *unk58;
    char pad5c[0x58];
    int unkb4;
} Model;

extern void func_ov000_021b91b4(int *);
extern void func_02036c2c(void *obj);
extern void func_02036a10(void *obj);
extern void DC_StoreAll(void);
extern void func_02036c94(void *obj, int, int, int);
extern void func_02036a68(void *obj, int, int, int);

void func_ov000_021ba008(Model *model, int *res)
{
    void *obj = model->unk54;

    func_ov000_021b91b4(res);
    func_02036c2c(obj);
    func_02036a10(obj);
    DC_StoreAll();
    func_02036c94(obj, *res, 0, 0);
    func_02036a68(obj, *res, 0, 0);
    model->unk58 = res;
    model->unkb4 |= 2;
}
