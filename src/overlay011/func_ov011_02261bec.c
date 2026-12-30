typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xc2b8];
    u8 unkc2b8[0x734];
    u32 unkc9ec_0 : 16;
    u32 unkc9ec_16 : 4;
    u32 unkc9ec_20 : 12;
    u32 unkc9f0_0 : 4;
    u32 unkc9f0_4 : 4;
    u32 unkc9f0_8 : 24;
    u32 unkc9f4_0 : 16;
    u32 unkc9f4_16 : 3;
    u32 unkc9f4_19 : 3;
    u32 unkc9f4_22 : 3;
    u32 unkc9f4_25 : 4;
    u32 unkc9f4_29 : 1;
    u32 unkc9f4_30 : 2;
} Ov011_0226d06c;

struct SoundEntry;

extern Ov011_0226d06c data_ov011_0226d06c;

extern int func_ov011_02262fe0(void);
extern void func_ov011_02263180(void);
extern void func_ov011_02263368(int value);
extern u32 func_ov011_02263058(void);
extern void func_ov011_022630c8(void);
extern void func_ov011_022658f0(void);
extern void func_ov011_0226472c(int index, int value);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int func_ov011_0226303c(void);
extern void func_ov011_02264cec(void);
extern int func_ov000_021b6bc8(void *);
extern void func_ov011_0226314c(int value);
extern void func_ov011_022630a0(void);
extern void func_ov011_02262fac(int value);
extern int func_ov011_0226347c(Ov011_0226d06c *data, int value);
extern void func_ov011_02261db4(void);

int func_ov011_02261bec(void)
{
    Ov011_0226d06c *data = &data_ov011_0226d06c;
    void *list;
    int step;
    int done;

    if (func_ov011_02262fe0() == 0) {
        func_ov011_02263180();
    }
    func_ov011_02263368(data->unkc9f4_22);
    if (func_ov011_02263058() != 0 && func_ov011_02262fe0() == 0) {
        if (data->unkc9f4_19 != data->unkc9f4_16) {
            data->unkc9f4_19 = data->unkc9f4_16;
            func_ov011_022630c8();
            func_ov011_022658f0();
            func_ov011_0226472c(data->unkc9f4_16, 1);
            data->unkc9f4_29 = 1;
            Sound_PlayEffect(0x35, -1, 0, 1);
        }
        func_ov011_0226303c();
        func_ov011_02264cec();
    }
    list = data->unkc2b8;
    if ((data->unkc9f4_0 != func_ov000_021b6bc8(list) || data->unkc9f4_29) && func_ov011_02262fe0() == 0) {
        switch (data->unkc9ec_16) {
        case 0:
        case 1:
            func_ov011_0226314c(0);
            break;
        case 2:
        case 3:
            func_ov011_022630a0();
            break;
        }
        func_ov011_02262fac(func_ov000_021b6bc8(list));
        data->unkc9f4_29 = 0;
    }
    step = data->unkc9f0_4;
    if (step > 0) {
        done = 0;
        done |= func_ov011_0226347c(data, step);
        if (done == 1) {
            step = 0;
        } else {
            step++;
        }
        data->unkc9f0_4 = (u8)step;
    }
    func_ov011_02261db4();
    return 1;
}
