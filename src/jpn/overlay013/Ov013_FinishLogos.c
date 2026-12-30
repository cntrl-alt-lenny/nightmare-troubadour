#include "../game/scene2d.h"
#include "../game/memory.h"

#pragma explicit_zero_data on       /* the original has it in .data, not in .bss */
#pragma explicit_zero_data off

/* Last step */
int Ov013_FinishLogos(void) {
    func_020061a0(ENGINE_MAIN);
    func_020061a0(ENGINE_SUB);
    func_020073ac();
    return 1;
}
