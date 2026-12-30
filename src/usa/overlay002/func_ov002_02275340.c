#include "../game/scene2d.h"

typedef unsigned short u16;

extern void func_020061d0(int);
extern void func_020073dc(void);

int func_ov002_02275340(void)
{
    REG_POWCNT1 &= ~0x8000;
    func_020061d0(1);
    func_020061d0(2);
    func_020073dc();
    return 1;
}
