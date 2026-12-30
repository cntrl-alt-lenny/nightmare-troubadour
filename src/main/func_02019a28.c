#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
void func_02019a28(int place) {
    func_02019a88()->unk48c |= 1u << (place - 1);
}
