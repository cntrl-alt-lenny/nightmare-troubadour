#include "../game/card_data.h"

extern const char data_02068e3c[];
extern const char data_02068e50[];
extern const char data_02068e64[];

extern void func_02026bc4(void);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006c8c(const char *path, int mode);

void func_02026c90(const char *name) {
    char path0[32];
    char path1[32];
    char path2[32];

    func_02026bc4();
    OS_SPrintf(path0, data_02068e3c, name);
    gCardData->unk20 = func_02006c8c(path0, 4);
    OS_SPrintf(path1, data_02068e50, name);
    gCardData->unk24 = func_02006c8c(path1, 4);
    OS_SPrintf(path2, data_02068e64, name);
    gCardData->unk28 = func_02006c8c(path2, 4);
}
