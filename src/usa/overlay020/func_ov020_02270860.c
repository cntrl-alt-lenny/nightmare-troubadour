#include "../game/main_shared.h"

extern Main_0206c0e0 *func_ov020_0227412c(int cardId);
extern int Card_IsMonster(int id);

Main_0206c0e0 *func_ov020_02270860(void *unused, int id, int allowFallback) {
    Main_0206c0e0 *result = func_ov020_0227412c(id);

    if (allowFallback == 0) {
        return result;
    }
    if (result != 0) {
        return result;
    }
    return func_ov020_0227412c((Card_IsMonster(id) != 0) ? 0xfe0 : 0x1362);
}
