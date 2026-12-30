#include "../game/save.h"

extern const char data_020670f8[];

extern unsigned char *func_02058250(unsigned char *dst, const unsigned char *src, unsigned int n);

void func_02008fd4(void) {
    func_02058250((unsigned char *)data_0209567c.unk0, (const unsigned char *)data_020670f8, 8);
    data_0209567c.unk8 = 0x10;
}
