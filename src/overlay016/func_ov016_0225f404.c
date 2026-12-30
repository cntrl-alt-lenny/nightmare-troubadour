typedef struct {
    char pad0[0x890];
    int unk890_0 : 8;
    int unk890_8 : 16;
    int unk890_24 : 4;
    int unk890_28 : 4;
    char pad894[4];
    signed char unk898;
} Ov016Work;

extern Ov016Work data_ov016_02269080;
extern int func_ov016_022604cc(void);

int func_ov016_0225f404(int arg0) {
    Ov016Work *work = &data_ov016_02269080;
    int state = work->unk898;

    if (state != 2 && state != 3) {
        return arg0;
    }
    if (work->unk890_24 != 0) {
        return arg0;
    }
    if (arg0 != 0) {
        return arg0;
    }
    return func_ov016_022604cc();
}
