#include "../game/save.h"

extern const char data_02067138[];

extern unsigned char *func_02058290(unsigned char *dst, const unsigned char *src, unsigned int n);

void func_02009008(void) {
    func_02058290((unsigned char *)data_020956dc.unk0, (const unsigned char *)data_02067138, 8);
    data_020956dc.unk8 = 0x10;
}
