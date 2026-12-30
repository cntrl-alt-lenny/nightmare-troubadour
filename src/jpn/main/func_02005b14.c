#include <nitro/fs.h>
#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"

typedef struct {
    char pad0[0x20];
    int unk20;
    int unk24;
    char pad28[0x1c];
} File;

extern const char *data_0205fc28[5][2];
extern const char data_02066ff8[];
#include "../game/text.h"

extern void func_02005adc(void);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern int FS_OpenFile(void *file, const char *name);
extern void func_02007458(void *block, int group);
extern int FS_ReadFile(void *file, void *dst, int length);
extern int FS_CloseFile(void *arg);

void func_02005b14(int mask) {
    int i;
    int j;
    int size;
    void *block;
    File file;
    char path[0x20];

    func_02005adc();
    for (i = 0; i < 5; i++) {
        if ((mask >> i) & 1) {
            for (j = 0; j < 2; j++) {
                FS_InitFile(&file);
                OS_SPrintf(path, data_02066ff8, data_0205fc28[i][j]);
                if (FS_OpenFile(&file, path)) {
                    size = file.unk24 - file.unk20;
                    block = NNS_FndAllocFromExpHeapEx(data_02095644.unk2c, size, 4);
                    if (block != 0) {
                        func_02007458(block, 2);
                    }
                    if (block != 0) {
                        FS_ReadFile(&file, block, size);
                        data_020924a8[i][j] = block;
                    }
                    FS_CloseFile(&file);
                }
            }
        }
    }
}
