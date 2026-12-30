typedef struct {
    char pad0[0x890];
    signed char unk890;
    signed char unk891;
    char pad892[3];
    unsigned char unk895;
    unsigned char unk896;
} Ov016Work;

typedef struct {
    char pad0[4];
    unsigned int unk4;
    char pad8[8];
    unsigned char unk10;
} Struct_020192dc;

typedef struct {
    char pad0[0x30];
    int unk30;
    int unk34;
    int unk38;
} Struct_02094160;

extern Ov016Work data_ov016_02269080;
extern Struct_02094160 gSharedState;
extern int func_ov000_021c384c(void);
extern int func_ov000_021c383c(void);
extern Struct_020192dc *func_020192dc(void);

void func_ov016_0225f7a0(void) {
    Ov016Work *work = &data_ov016_02269080;

    switch (func_ov000_021c384c()) {
    case 1:
        gSharedState.unk30 = 0x32;
        gSharedState.unk38 = func_ov000_021c383c();
        return;
    case 0x100:
        gSharedState.unk30 = 0x33;
        return;
    case 0x200:
        work->unk890 = 0;
        gSharedState.unk30 = 0x34;
        work->unk895 = 11;
        return;
    case 0x1000:
        work->unk890 = 0;
        gSharedState.unk30 = 0x36;
        work->unk895 = 11;
        return;
    case 0x80:
        gSharedState.unk30 = 0x14;
        gSharedState.unk38 = func_ov000_021c383c();
        work->unk895 = 11;
        return;
    }

    switch (func_020192dc()->unk4) {
    case 1:
        gSharedState.unk30 = 0x32;
        gSharedState.unk38 = func_020192dc()->unk10;
        return;
    case 0x100:
        gSharedState.unk30 = 0x33;
        return;
    case 0x200:
        work->unk890 = 0;
        gSharedState.unk30 = 0x34;
        work->unk895 = 11;
        return;
    case 0x1000:
        work->unk890 = 0;
        gSharedState.unk30 = 0x36;
        work->unk895 = 11;
        return;
    case 0x80:
        gSharedState.unk30 = 0x14;
        gSharedState.unk34 = func_ov000_021c383c();
        work->unk895 = 11;
        return;
    }
}
