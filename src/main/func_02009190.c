#include "game/save.h"

extern const char data_02067d78[];

extern void func_02058f7c(char *dst, const char *src, int size);

void func_02009190(void) {
    func_02058f7c(data_02096f9c.unk0, data_02067d78, 8);
    data_02096f9c.unk8 = 0x10;
}
