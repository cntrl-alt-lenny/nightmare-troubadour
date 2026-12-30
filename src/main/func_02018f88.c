#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
void func_02018f88(int id, int value) {
    func_02019a88()->entries[id - 1].unke = value;
}
