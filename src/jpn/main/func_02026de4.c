#include "../game/card_data.h"

extern const char data_02068e78[];
extern const char data_02068e8c[];

extern void func_02026d34(void);
extern void *func_02006c8c(const char *path, int mode);

/* The callers pass a language, which is not used here. */
void func_02026de4(int unusedLanguage) {
    func_02026d34();
    gCardData->gameOffsets = func_02006c8c(data_02068e78, 4);
    gCardData->gameText = func_02006c8c(data_02068e8c, 4);
}
