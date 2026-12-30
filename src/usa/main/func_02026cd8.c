#include "../game/card_data.h"

extern const char data_02068e7c[];
extern const char data_02068e90[];
extern const char data_02068ea4[];

extern void func_02026c0c(void);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006cbc(const char *path, int mode);

void func_02026cd8(const char *name) {
    char path0[32];
    char path1[32];
    char path2[32];

    func_02026c0c();
    OS_SPrintf(path0, data_02068e7c, name);
    gCardData->unk20 = func_02006cbc(path0, 4);
    OS_SPrintf(path1, data_02068e90, name);
    gCardData->unk24 = func_02006cbc(path1, 4);
    OS_SPrintf(path2, data_02068ea4, name);
    gCardData->unk28 = func_02006cbc(path2, 4);
}
