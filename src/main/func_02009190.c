#include "game/save.h"

extern const char data_02067d78[];

extern unsigned char *func_02058f7c(unsigned char *dst, const unsigned char *src, unsigned int n);

void func_02009190(void) {
    func_02058f7c((unsigned char *)data_02096f9c.unk0, (const unsigned char *)data_02067d78, 8);
    data_02096f9c.unk8 = 0x10;
}
