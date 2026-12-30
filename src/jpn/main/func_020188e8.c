#include "../game/main_shared.h"
#include "../game/save.h"


/* The result of func_02019880 is not used here. */
extern Main_02019a88 *func_02019880(void);
void func_020188e8(int count) {
    func_02019880();
    gSave.points += count;
}
