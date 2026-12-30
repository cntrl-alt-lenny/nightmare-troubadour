#include "../game/main_shared.h"
typedef struct Main_02019a88 Main_02019a88;

extern Main_02019a88 *func_02019880(void);
extern int func_02018fa4(int a);

int func_02018f4c(int a) {
    func_02019880();
    if (func_02018fa4(a) == 0) {
        return 0;
    }
    return (func_02018fa4(a) * 4 + 13) / 27 + 1;
}
