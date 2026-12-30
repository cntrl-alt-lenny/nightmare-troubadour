#include "../game/scene2d.h"

typedef unsigned short u16;

extern void func_020061a0(int);
extern void func_020073ac(void);

int func_ov002_02273160(void)
{
    REG_POWCNT1 &= ~0x8000;
    func_020061a0(1);
    func_020061a0(2);
    func_020073ac();
    return 1;
}
