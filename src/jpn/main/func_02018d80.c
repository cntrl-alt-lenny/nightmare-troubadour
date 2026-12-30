#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
void func_02018d80(int id, int value) {
    func_02019880()->entries[id - 1].unke = value;
}
