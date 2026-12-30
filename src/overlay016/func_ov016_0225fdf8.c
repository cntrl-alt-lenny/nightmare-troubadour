typedef unsigned int u32;

typedef struct {
    int unk0;
} Struct_020192dc;

typedef struct {
    char pad0[0x890];
    int unk890 : 8;
    int unk891 : 8;
    int unk892 : 8;
    int unk893_0 : 4;
    int unk893_4 : 4;
    char pad894;
    unsigned char unk895;
    unsigned char unk896;
    u32 unk898_0 : 28;
    u32 unk898_28 : 1;
    u32 unk898_29 : 3;
} Ov016Work;

typedef struct {
    char pad0[0x30];
    int unk30;
} Struct_02094160;

extern Ov016Work data_ov016_02269080;
extern Struct_02094160 gSharedState;
extern Struct_020192dc *func_020192dc(void);
extern void func_ov016_0226045c(int index);
extern int func_ov000_021c3fe0(int row, int column);
extern void func_ov000_021c3e7c(int arg0);
extern int func_ov016_02260354(void);
extern void func_020141cc(void);
extern int func_020189c8(int id);
extern int func_ov016_022602ac(void);
extern int func_0201345c(int id);
extern int *func_0201312c(void);
extern int func_ov000_021c3fa8(int arg0, int arg1);

void func_ov016_0225fdf8(void) {
    Ov016Work *work = &data_ov016_02269080;

    switch (work->unk893_0) {
    case 0:
        switch (work->unk890) {
        case 0:
            work->unk895 = 5;
            return;
        case 1:
            switch (work->unk896) {
            case 0: {
                Struct_020192dc *entry = func_020192dc();

                func_ov016_0226045c(work->unk890);
                entry->unk0 = func_ov000_021c3fe0(0, 0x79);
                if (entry->unk0 != 0) {
                    func_ov000_021c3e7c(entry->unk0);
                }
                work->unk896++;
                work->unk895--;
                return;
            }
            case 1:
                if (func_ov016_02260354() == 0) {
                    return;
                }
                work->unk893_0 = 1;
                work->unk891 = -1;
                return;
            }
            return;
        case 2:
            switch (work->unk896) {
            case 0: {
                Struct_020192dc *entry = func_020192dc();

                func_ov016_0226045c(work->unk890);
                entry->unk0 = func_ov000_021c3fe0(0, 0x76);
                if (entry->unk0 != 0) {
                    func_ov000_021c3e7c(entry->unk0);
                }
                work->unk896++;
                work->unk895--;
                return;
            }
            case 1:
                if (func_ov016_02260354() == 0) {
                    return;
                }
                work->unk893_0 = 1;
                work->unk891 = -1;
                return;
            }
            return;
        default:
            switch (work->unk896) {
            case 0: {
                int unk0;

                func_020141cc();
                switch (work->unk890) {
                case 3:
                    func_020189c8(0x19);
                    break;
                case 5:
                    func_020189c8(0x11);
                    break;
                case 4:
                    func_020189c8(0x12);
                    break;
                }
                func_0201345c(func_ov016_022602ac());
                unk0 = *func_0201312c();
                if (unk0 != 0) {
                    func_ov000_021c3e7c(unk0);
                }
                work->unk896++;
                work->unk895--;
                return;
            }
            case 1:
                if (func_ov016_02260354() != 0) {
                    work->unk891 = -1;
                }
                return;
            }
            return;
        }
    case 1:
        if (work->unk892 == 0) {
            switch (work->unk896) {
            case 0: {
                Struct_020192dc *entry = func_020192dc();

                func_ov016_0226045c(0);
                entry->unk0 = func_ov000_021c3fe0(0, 0x7a);
                if (entry->unk0 != 0) {
                    func_ov000_021c3e7c(entry->unk0);
                }
                work->unk896++;
                work->unk895--;
                return;
            }
            case 1:
                if (func_ov016_02260354() == 0) {
                    return;
                }
                work->unk893_0 = 0;
                work->unk891 = -1;
                work->unk895 = 12;
                return;
            }
            return;
        }
        if (work->unk890 != 1 && work->unk890 != 2) {
            return;
        }
        switch (work->unk896) {
        case 0: {
            int unk0;
            int skip = 0;

            func_020141cc();
            switch (work->unk890) {
            case 1:
                switch (work->unk892) {
                case 1:
                    gSharedState.unk30 = 0x33;
                    work->unk895 = 11;
                    skip = 1;
                    break;
                case 2:
                    func_ov000_021c3e7c(func_ov000_021c3fa8(1, 5));
                    work->unk898_28 = 1;
                    skip = 1;
                    break;
                case 3:
                    gSharedState.unk30 = 0x35;
                    work->unk895 = 11;
                    skip = 1;
                    break;
                }
                break;
            case 2:
                switch (work->unk892) {
                case 1:
                    func_020189c8(0x13);
                    break;
                case 2:
                    func_020189c8(0x14);
                    break;
                }
                break;
            }
            func_0201345c(func_ov016_022602ac());
            if (skip == 0) {
                unk0 = *func_0201312c();
                if (unk0 != 0) {
                    func_ov000_021c3e7c(unk0);
                }
            }
            work->unk896++;
            work->unk895--;
            return;
        }
        case 1:
            func_ov016_02260354();
            return;
        }
        return;
    }
}
