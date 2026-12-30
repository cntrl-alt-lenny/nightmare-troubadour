extern void VBlank_ClearCallback(void);
extern void func_020062a8(int);
extern void func_020074b8(void);

int func_ov012_0225e320(void) {
    VBlank_ClearCallback();
    func_020062a8(1);
    func_020062a8(2);
    func_020074b8();
    return 1;
}
