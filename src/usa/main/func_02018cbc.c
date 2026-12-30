#include "../game/main_shared.h"
typedef struct Main_02019a88 Main_02019a88;

extern Main_02019a88 *func_020198c8(void);
extern unsigned int func_02018968(int index);

int func_02018cbc(int index) {
    unsigned int current;

    func_020198c8();
    current = func_02018968(0);
    if (current != 0 && current == func_02018968(index)) {
        return 1;
    }
    return 0;
}
