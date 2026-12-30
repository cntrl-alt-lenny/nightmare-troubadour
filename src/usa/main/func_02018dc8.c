#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
void func_02018dc8(int id, int value) {
    func_020198c8()->entries[id - 1].unke = value;
}
