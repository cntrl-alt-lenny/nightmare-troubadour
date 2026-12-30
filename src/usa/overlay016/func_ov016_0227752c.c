typedef unsigned int u32;

extern u32 func_ov000_021bf020(void);
extern void func_ov000_021bdf7c(void);
extern void func_ov000_021bdfc0(void);

void func_ov016_0227752c(int arg0) {
    switch (arg0) {
    case 0:
        if (func_ov000_021bf020() != 0) {
            func_ov000_021bdf7c();
        }
        break;
    case 1:
        if (func_ov000_021bf020() == 0) {
            func_ov000_021bdfc0();
        }
        break;
    }
}
