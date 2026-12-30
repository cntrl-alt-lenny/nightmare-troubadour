typedef struct {
    char pad0[0x2c];
    void *unk2c;
} Unk02096f64;

extern Unk02096f64 data_02096f64;
extern void *func_0203b23c(void *arg0, int arg1);
extern int func_02037508(void *arg0, void *arg1);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *arg0, int arg1);
extern void func_0203745c(void *arg0, void *arg1, void *arg2, int arg3);

void *func_ov000_021b8f88(void *arg0, int arg1, void **arg2, void **arg3, int arg4) {
    void *unk = *arg2;
    void *res = func_0203b23c(arg0, arg1);
    void *obj = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, func_02037508(res, unk), 4);

    if (obj != 0) {
        func_02007564(obj, 0);
    }
    func_0203745c(obj, res, unk, arg4);
    *arg3 = obj;
    return obj;
}
