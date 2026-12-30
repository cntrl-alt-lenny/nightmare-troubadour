#include "game/main_shared.h"
#include "game/save.h"


/* The result of func_02019a88 is not used here. */
extern Main_02019a88 *func_02019a88(void);
void func_02018af0(int count) {
    func_02019a88();
    gSave.points += count;
}
