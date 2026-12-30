#include "../game/main_shared.h"
typedef struct Main_02019a88 Main_02019a88;

extern Main_02019a88 *func_02019880(void);
extern unsigned int func_02018920(int index);

int func_02018c74(int index) {
    unsigned int current;

    func_02019880();
    current = func_02018920(0);
    if (current != 0 && current == func_02018920(index)) {
        return 1;
    }
    return 0;
}
