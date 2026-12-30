typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x9f0];
    u32 unk9f0_0 : 4;
    u32 unk9f0_4 : 28;
    u32 unk9f4_0 : 16;
    u32 unk9f4_16 : 3;
    u32 unk9f4_19 : 6;
    u32 unk9f4_25 : 3;
    u32 unk9f4_28 : 1;
    u32 unk9f4_29 : 1;
    u32 unk9f4_30 : 2;
} Ov011_0227906c;

typedef struct {
    u8 pad0[0xc2b8];
    u8 unkc2b8[4];
} Ov011_0226d06c;

extern Ov011_0227906c data_ov011_0227906c;
extern Ov011_0226d06c data_ov011_0226d06c;

extern void func_ov011_0226472c(int index, int value);
extern unsigned int func_ov011_02260584(void);
extern void func_ov011_022630a0(void);
extern void func_ov011_0226314c(int value);
extern void func_ov011_022658f0(void);
extern int func_ov000_021b6bc8(void *);
extern void func_ov011_02262fac(int value);
extern void func_ov011_0226554c(void);

void func_ov011_022604c4(void) {
    Ov011_0226d06c *work = &data_ov011_0226d06c;

    func_ov011_0226472c(data_ov011_0227906c.unk9f4_16, 1);
    if (func_ov011_02260584() == 2) {
        func_ov011_022630a0();
    } else {
        func_ov011_0226314c(1);
    }
    func_ov011_022658f0();
    func_ov011_02262fac(func_ov000_021b6bc8(work->unkc2b8));
    func_ov011_0226554c();
}
