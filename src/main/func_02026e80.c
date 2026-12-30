typedef struct {
    char pad0[0x18];
    int *gameOffsets;
    char *gameText;
    int *unk20;
    char *unk24;
    char *unk28;
} CardData;

extern CardData *gCardData;
extern const char data_02069abc[];
extern const char data_02069ad0[];
extern const char data_02069ae4[];

extern void func_02026db4(void);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006d98(const char *path, int mode);

void func_02026e80(const char *name) {
    char path0[32];
    char path1[32];
    char path2[32];

    func_02026db4();
    OS_SPrintf(path0, data_02069abc, name);
    gCardData->unk20 = func_02006d98(path0, 4);
    OS_SPrintf(path1, data_02069ad0, name);
    gCardData->unk24 = func_02006d98(path1, 4);
    OS_SPrintf(path2, data_02069ae4, name);
    gCardData->unk28 = func_02006d98(path2, 4);
}
