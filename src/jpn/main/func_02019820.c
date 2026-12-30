#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
void func_02019820(int place) {
    func_02019880()->unk48c |= 1u << (place - 1);
}
