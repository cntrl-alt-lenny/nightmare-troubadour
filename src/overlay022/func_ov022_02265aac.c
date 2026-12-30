#include "game/ov022_shared.h"

extern int func_02020990(void);
extern void func_ov022_0225f320(Ov022_0225f320 *arg0);

int func_ov022_02265aac(void) {
    func_02020990();
    func_ov022_0225f320(&data_ov022_0226aa2c);
    func_ov022_0225f320(&data_ov022_0226aa90);
    return 1;
}
