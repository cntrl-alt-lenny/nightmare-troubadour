typedef unsigned int u32;

extern int func_ov020_021eef38(u32 packed, int copy, int value);
extern void func_ov020_021e0530(int queue, u32 packed, int copy, u32 value);

int func_ov020_021e04ec(u32 packed, int copy, int value) {
    if (func_ov020_021eef38(packed, copy, value) == 0) {
        return 0;
    }
    func_ov020_021e0530(0, packed, copy, value);
    return 1;
}
