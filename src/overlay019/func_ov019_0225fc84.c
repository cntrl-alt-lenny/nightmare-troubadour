typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    char unk10[0x80];
    void *unk90;
    void *unk94;
} Unk_021c7b80;

typedef struct {
    const char *unk0[4];
} Unk_0225a494;

extern const Unk_0225a494 data_ov019_0225fe30;
extern const char data_ov019_0225ff10[];

extern void func_ov019_0225fd68(Unk_021c7b80 *arg0);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void func_0201bb2c(int *arg0, int *arg1, void *arg2, int arg3, int arg4, int arg5, char **arg6, int arg7, int arg8, void **arg9);

void func_ov019_0225fc84(Unk_021c7b80 *arg0, const char *arg1, int arg2, int arg3, int arg4) {
    char names[4][0x20];
    char *files[4];
    Unk_0225a494 suffixes;
    int mode;
    int i;

    func_ov019_0225fd68(arg0);
    suffixes = data_ov019_0225fe30;
    for (i = 0; i < 4; i++) {
        OS_SPrintf(names[i], data_ov019_0225ff10, arg1, suffixes.unk0[i]);
        files[i] = names[i];
    }
    mode = arg2 == 1 ? 1 : 2;
    func_0201bb2c(&arg0->unk8, &arg0->unkc, arg0->unk10, arg3, arg4 << 9, mode, files, arg4 > 0 ? 1 : 0, 0x200, &arg0->unk90);
    arg0->unk4 = arg3;
    arg0->unk0 = arg4;
}
