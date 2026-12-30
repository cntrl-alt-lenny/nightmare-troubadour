typedef unsigned int u32;

extern u32 func_ov000_021c10e4(void);
extern void func_ov000_021c0028(void);
extern void func_ov000_021c006c(void);

void func_ov016_0226050c(int arg0) {
    switch (arg0) {
    case 0:
        if (func_ov000_021c10e4() != 0) {
            func_ov000_021c0028();
        }
        break;
    case 1:
        if (func_ov000_021c10e4() == 0) {
            func_ov000_021c006c();
        }
        break;
    }
}
