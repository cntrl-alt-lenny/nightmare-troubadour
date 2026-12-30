#include "../game/main_shared.h"
typedef struct Main_02019a88 Main_02019a88;

extern Main_02019a88 *func_020198c8(void);
extern int func_02018fec(int a);

int func_02018f94(int a) {
    func_020198c8();
    if (func_02018fec(a) == 0) {
        return 0;
    }
    return (func_02018fec(a) * 4 + 13) / 27 + 1;
}
