#include "game/save.h"

extern void *func_02019a88(void);

/* The result of func_02019a88 is not used here. */
void func_02018af0(int count) {
    func_02019a88();
    gSave.titles[0] += count;
}
