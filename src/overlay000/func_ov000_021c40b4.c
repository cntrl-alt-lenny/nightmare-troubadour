extern const char *data_020631c0[];
extern const char data_ov000_0225a240[];
extern const char data_ov000_0225a254[];
extern int *data_ov000_0225dcbc;
extern char *data_ov000_0225dcc0;
extern void func_ov000_021c4134(void);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006d98(const char *path, int mode);

void func_ov000_021c40b4(int language) {
    const char *name;
    char offsetsPath[32];
    char textsPath[32];

    func_ov000_021c4134();
    name = data_020631c0[language];
    OS_SPrintf(offsetsPath, data_ov000_0225a240, name);
    data_ov000_0225dcbc = func_02006d98(offsetsPath, 4);
    OS_SPrintf(textsPath, data_ov000_0225a254, name);
    data_ov000_0225dcc0 = func_02006d98(textsPath, 4);
}
