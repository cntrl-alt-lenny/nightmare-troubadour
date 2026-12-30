#include "../game/main_shared.h"
#include "../game/save.h"


/* The result of func_020198c8 is not used here. */
extern Main_02019a88 *func_020198c8(void);
void func_02018930(int count) {
    func_020198c8();
    gSave.points += count;
}
