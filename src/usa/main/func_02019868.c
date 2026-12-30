#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
void func_02019868(int place) {
    func_020198c8()->unk48c |= 1u << (place - 1);
}
