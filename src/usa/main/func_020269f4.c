#include "../game/main_shared.h"
extern const char *data_020624d4[];
extern const char data_02068e3c[];
extern const char data_02068e50[];
extern const char data_02068e64[];

extern void func_02026928(void);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006cbc(const char *path, int mode);

void func_020269f4(int index) {
    char path0[32];
    char path1[32];
    char path2[32];
    const char *name;

    func_02026928();
    if (index >= 0) {
        name = data_020624d4[index];
        OS_SPrintf(path0, data_02068e3c, name);
        data_021a99d4->offsets = func_02006cbc(path0, 4);
        OS_SPrintf(path1, data_02068e50, name);
        data_021a99d4->unk4 = func_02006cbc(path1, 4);
        OS_SPrintf(path2, data_02068e64, name);
        data_021a99d4->unk8 = func_02006cbc(path2, 4);
    }
}
