typedef struct {
    char pad0[0x18];
} Struct_ov008_021b6f70;

extern Struct_ov008_021b6f70 data_ov008_021b6f70;

extern int func_ov008_021b6cf4(Struct_ov008_021b6f70 *self);
extern int func_0201f2cc(void);
extern void func_02026f24(void);
extern void func_02027bd4(void);
extern void func_02005be4(void);
extern void func_020074b8(void);

int func_ov008_021b6488(void) {
    func_ov008_021b6cf4(&data_ov008_021b6f70);
    func_0201f2cc();
    func_02026f24();
    func_02027bd4();
    func_02005be4();
    func_020074b8();
    return 1;
}
