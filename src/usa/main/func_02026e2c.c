#include "../game/card_data.h"

extern const char data_02068eb8[];
extern const char data_02068ecc[];

extern void func_02026d7c(void);
extern void *func_02006cbc(const char *path, int mode);

/* The callers pass a language, which is not used here. */
void func_02026e2c(int unusedLanguage) {
    func_02026d7c();
    gCardData->gameOffsets = func_02006cbc(data_02068eb8, 4);
    gCardData->gameText = func_02006cbc(data_02068ecc, 4);
}
