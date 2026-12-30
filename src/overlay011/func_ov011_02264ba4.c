typedef struct {
    char pad0[0xc2b8];
    char unkc2b8[0x73c];
    unsigned int unkc9f4_0 : 16;
    unsigned int unkc9f4_16 : 3;
    unsigned int unkc9f4_19 : 13;
} Ov011_0226d06c;

extern Ov011_0226d06c data_ov011_0226d06c;
extern int func_ov011_02264ca0(void);
extern unsigned short func_ov000_021bb784(int arg0, int index);
extern int func_ov000_021bcdf0(int id, int index);
extern int func_ov000_021bbe7c(int arg0, int arg1, int arg2);
extern void func_ov011_0226472c(int index, int value);
extern int func_ov000_021bc7e0(int arg0, int arg1);
extern void func_ov011_022630a0(void);
extern void func_ov011_0226314c(int value);
extern void func_ov011_022658f0(void);
extern int func_ov000_021b6bc8(void *);
extern void func_ov011_02262fac(int value);

int func_ov011_02264ba4(int from, int index, int to)
{
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    int id;
    int value;

    if (to != -1 && from != to) {
        if (func_ov011_02264ca0()) {
            id = func_ov000_021bb784(from, index);
        } else {
            id = func_ov000_021bcdf0(from, index);
        }
        if (func_ov000_021bbe7c(from, id, to) == 0) {
            func_ov011_0226472c(work->unkc9f4_16, 0);
            value = 2;
            if (func_ov000_021bc7e0(from, id) == 0) {
                value = 1;
            }
            if (func_ov011_02264ca0()) {
                func_ov011_022630a0();
            } else {
                func_ov011_0226314c(value);
            }
            func_ov011_022658f0();
            func_ov011_02262fac(func_ov000_021b6bc8(work->unkc2b8));
            return 1;
        }
    }
    return 0;
}
