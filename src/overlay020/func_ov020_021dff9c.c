typedef unsigned int u32;

extern void func_ov020_021e0530(int queue, u32 trigger, int copy, u32 value);

void func_ov020_021dff9c(u32 trigger, int copy) {
    func_ov020_021e0530(0, trigger, copy, 0);
}
