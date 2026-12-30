typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    void *unk10[2];
    void *unk18;
    void *unk1c;
} Unk_021c7b80;

typedef struct {
    int unk0[4];
} Unk_ov021_02262108;

extern const Unk_ov021_02262108 data_ov021_02262108;
extern const char data_ov021_022622cc[];
extern void func_ov021_02262028(Unk_021c7b80 *arg0);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void func_0201bb2c(int *arg0, int *arg1, void *arg2, int arg3, int arg4, int arg5, char **arg6, int arg7, int arg8, void **arg9);

void func_ov021_02261f40(Unk_021c7b80 *arg0, const char *name, int arg2, int arg3, int arg4) {
    char names[4][0x20];
    char *files[4];
    Unk_ov021_02262108 ids;
    int size;
    int scale;
    int i;

    func_ov021_02262028(arg0);
    ids = data_ov021_02262108;
    for (i = 0; i < 4; i++) {
        OS_SPrintf(names[i], data_ov021_022622cc, name, ids.unk0[i]);
        files[i] = names[i];
    }
    size = arg4 < 0 ? 0x20 : 0x200;
    scale = arg4 < 0 ? -arg4 << 5 : arg4 << 9;
    func_0201bb2c(&arg0->unk8, &arg0->unkc, arg0->unk10, arg3, scale, arg2, files, arg4 < 0 ? 0 : 1, size, &arg0->unk18);
    arg0->unk4 = arg3;
    arg0->unk0 = arg4;
}
