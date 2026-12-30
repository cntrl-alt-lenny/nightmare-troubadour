typedef struct {
    char pad0[0x20];
    int unk20;
    int unk24;
    char pad28[0x1c];
} File;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

extern const char *data_02060954[5][2];
extern const char data_02067c78[];
extern HeapInfo data_02096f64;
extern void *data_02093dc8[9][2];

extern void func_02005be4(void);
extern void FS_InitFile(void *file);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern int FS_OpenFile(void *file, const char *name);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *block, int group);
extern int func_0204e3a0(void *file, void *dst, int length);
extern int FS_CloseFile(void *arg);

void func_02005c1c(int mask) {
    int i;
    int j;
    int size;
    void *block;
    File file;
    char path[0x20];

    func_02005be4();
    for (i = 0; i < 5; i++) {
        if ((mask >> i) & 1) {
            for (j = 0; j < 2; j++) {
                FS_InitFile(&file);
                OS_SPrintf(path, data_02067c78, data_02060954[i][j]);
                if (FS_OpenFile(&file, path)) {
                    size = file.unk24 - file.unk20;
                    block = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, size, 4);
                    if (block != 0) {
                        func_02007564(block, 2);
                    }
                    if (block != 0) {
                        func_0204e3a0(&file, block, size);
                        data_02093dc8[i][j] = block;
                    }
                    FS_CloseFile(&file);
                }
            }
        }
    }
}
