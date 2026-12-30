#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern int func_020136dc(Main_020192dc *a);

int func_0201362c(void) {
    Main_020192dc buf;

    func_02019880();
    func_020136dc(&buf);
    return buf.unk10_8 != 0 || buf.unkc != 0;
}
