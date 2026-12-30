typedef struct {
    char pad0[0x890];
    signed char unk890;
    signed char unk891;
    char pad892[3];
    unsigned char unk895;
    unsigned char unk896;
} Ov016Work;

extern Ov016Work data_ov016_02269080;
extern int func_0201998c(void);
extern int func_ov000_021c3fa8(int arg0, int arg1);
extern void func_ov000_021c3e7c(int arg0);
extern int func_ov000_021c3748(void);
extern void func_ov000_021c1c6c(int value);
extern void func_ov016_0226050c(int arg0);

void func_ov016_0225f4a8(void) {
    Ov016Work *work = &data_ov016_02269080;

    if (work->unk890 != 2) {
        return;
    }
    switch (work->unk896) {
    case 0:
        if (func_0201998c() != 0) {
            return;
        }
        func_ov000_021c3e7c(func_ov000_021c3fa8(1, 10));
        work->unk896++;
        work->unk895--;
        return;
    case 1:
        if (func_ov000_021c3748() == 0) {
            work->unk895--;
            return;
        }
        work->unk895 = 12;
        work->unk896 = 0;
        func_ov000_021c1c6c(0);
        func_ov016_0226050c(1);
        work->unk891 = -1;
        return;
    }
}
