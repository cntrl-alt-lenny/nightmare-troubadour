#include "game/card_data.h"

extern const char data_02069af8[];
extern const char data_02069b0c[];

extern void func_02026f24(void);
extern void *func_02006d98(const char *path, int mode);

/* The callers pass a language, which is not used here. */
void func_02026fd4(int unusedLanguage) {
    func_02026f24();
    gCardData->gameOffsets = func_02006d98(data_02069af8, 4);
    gCardData->gameText = func_02006d98(data_02069b0c, 4);
}
