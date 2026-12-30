typedef unsigned int u32;

extern u32 func_ov000_021bef24(void);
extern void func_ov000_021bde80(void);
extern void func_ov000_021bdec4(void);

void func_ov016_0227534c(int arg0) {
    switch (arg0) {
    case 0:
        if (func_ov000_021bef24() != 0) {
            func_ov000_021bde80();
        }
        break;
    case 1:
        if (func_ov000_021bef24() == 0) {
            func_ov000_021bdec4();
        }
        break;
    }
}
