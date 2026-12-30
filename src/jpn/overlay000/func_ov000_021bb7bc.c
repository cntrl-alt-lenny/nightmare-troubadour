#include "../game/ov000_shared.h"

extern void func_ov000_021bb234(NamedDeck *arg0, int arg1);

extern void func_ov000_021bbc78(int arg0, int arg1, int arg2);

void func_ov000_021bb7bc(NamedDeck *arg0, int arg1) {
    func_ov000_021bb234(arg0, arg1);
    func_ov000_021bbc78(1, 0, 0);
    func_ov000_021bbc78(7, 1, 0);
    func_ov000_021bbc78(7, 2, 0);
}
