typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
} UnkStruct_021ab294;

extern UnkStruct_021ab294 *data_021ab294;
extern const char *data_020631c0[];
extern const char data_02069a7c[];
extern const char data_02069a90[];
extern const char data_02069aa4[];

extern void func_02026ad0(void);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006d98(const char *path, int mode);

void func_02026b9c(int index) {
    char path0[32];
    char path1[32];
    char path2[32];
    const char *name;

    func_02026ad0();
    if (index >= 0) {
        name = data_020631c0[index];
        OS_SPrintf(path0, data_02069a7c, name);
        data_021ab294->unk0 = func_02006d98(path0, 4);
        OS_SPrintf(path1, data_02069a90, name);
        data_021ab294->unk4 = func_02006d98(path1, 4);
        OS_SPrintf(path2, data_02069aa4, name);
        data_021ab294->unk8 = func_02006d98(path2, 4);
    }
}
