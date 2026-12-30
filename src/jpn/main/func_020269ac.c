#include "../game/main_shared.h"
extern const char *data_02062494[];
extern const char data_02068dfc[];
extern const char data_02068e10[];
extern const char data_02068e24[];

extern void func_020268e0(void);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006c8c(const char *path, int mode);

void func_020269ac(int index) {
    char path0[32];
    char path1[32];
    char path2[32];
    const char *name;

    func_020268e0();
    if (index >= 0) {
        name = data_02062494[index];
        OS_SPrintf(path0, data_02068dfc, name);
        data_021a98d4->offsets = func_02006c8c(path0, 4);
        OS_SPrintf(path1, data_02068e10, name);
        data_021a98d4->unk4 = func_02006c8c(path1, 4);
        OS_SPrintf(path2, data_02068e24, name);
        data_021a98d4->unk8 = func_02006c8c(path2, 4);
    }
}
