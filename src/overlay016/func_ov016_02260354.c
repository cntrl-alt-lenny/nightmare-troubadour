typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    char pad0[0x890];
    int unk890_0 : 8;
    int unk890_8 : 8;
    int unk890_16 : 8;
    int unk890_24 : 4;
    int unk890_28 : 4;
    u8 unk894;
    u8 unk895;
    u8 unk896;
    u8 unk897;
    int unk898_0 : 8;
    u32 unk898_8 : 20;
    u32 unk898_28 : 1;
    u32 unk898_29 : 1;
    u32 unk898_30 : 1;
    u32 unk898_31 : 1;
} Ov016Work;

typedef struct {
    int unk0;
    int unk4;
} Struct_020192dc;

extern Ov016Work data_ov016_02269080;
extern int func_ov000_021c3748(void);
extern int func_ov016_02260300(void);
extern int func_0201345c(int id);
extern int func_ov000_021c384c(void);
extern Struct_020192dc *func_020192dc(void);
extern void func_ov016_0225f7a0(void);
extern int func_02013968(void);
extern int func_02013834(void);
extern void func_ov000_021c1c6c(int value);
extern void func_ov016_022612f4(int index);
extern void func_02013610(void);

int func_ov016_02260354(void) {
    Ov016Work *work = &data_ov016_02269080;

    work->unk895--;
    if (func_ov000_021c3748() != 0) {
        func_0201345c(func_ov016_02260300());
        if (func_ov000_021c384c() != 0 || func_020192dc()->unk4 != 0) {
            func_ov016_0225f7a0();
            work->unk895 = 10;
        } else if ((func_02013968() != 0 || func_02013834() != 0) && work->unk898_28 == 0) {
            work->unk896--;
        } else {
            work->unk895 = 5;
            work->unk896 = 0;
            func_ov000_021c1c6c(0);
            if (work->unk890_24 == 0 || work->unk890_16 != 0) {
                func_ov016_022612f4(work->unk890_24 != 0 ? work->unk890_16 : work->unk890_0);
            }
            work->unk890_8 = -1;
        }
        work->unk898_28 = 0;
        func_02013610();
        return 1;
    }
    return 0;
}
