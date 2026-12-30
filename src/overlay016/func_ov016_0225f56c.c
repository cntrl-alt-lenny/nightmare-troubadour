typedef unsigned int u32;

typedef struct {
    char pad0[0x494];
    u32 unk494_0 : 19;
    u32 unk494_19 : 1;
    u32 unk494_20 : 12;
} UnkStruct_02019a88;

typedef struct {
    char pad0[0x890];
    signed char unk890;
    signed char unk891;
    char pad892[3];
    unsigned char unk895;
    unsigned char unk896;
} Ov016Work;

extern Ov016Work data_ov016_02269080;
extern UnkStruct_02019a88 *func_02019a88(void);
extern int func_02018ba4(void);
extern int func_ov000_021c3fa8(int arg0, int arg1);
extern void func_ov000_021c3e7c(int arg0);
extern int func_ov000_021c3748(void);
extern void func_ov000_021c1c6c(int value);
extern void func_ov016_0226050c(int arg0);

void func_ov016_0225f56c(void) {
    Ov016Work *work = &data_ov016_02269080;

    switch (work->unk890) {
    case 3:
        switch (work->unk896) {
        case 0:
            if (func_02019a88()->unk494_19) {
                func_ov000_021c3e7c(func_ov000_021c3fa8(1, 7));
            } else {
                func_ov000_021c3e7c(func_ov000_021c3fa8(1, 4));
            }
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
            work->unk891 = -1;
            func_ov016_0226050c(1);
            return;
        }
        return;
    case 2:
        switch (work->unk896) {
        case 0:
            func_ov000_021c3e7c(func_ov000_021c3fa8(1, 5));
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
            work->unk891 = -1;
            func_ov016_0226050c(1);
            return;
        }
        return;
    case 0:
        switch (work->unk896) {
        case 0:
            if (func_02019a88()->unk494_19) {
                return;
            }
            if (func_02018ba4() != 0xff) {
                return;
            }
            func_ov000_021c3e7c(func_ov000_021c3fa8(1, 9));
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
            work->unk891 = -1;
            return;
        }
        return;
    }
}
