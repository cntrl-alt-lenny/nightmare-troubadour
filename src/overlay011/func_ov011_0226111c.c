#include "game/ov011_shared.h"
#include "game/ov000_shared.h"

extern Ov000_02279324 data_ov011_02279324;
extern Ov011_0226d06c data_ov011_0226d06c;
extern Ov011_0227996c data_ov011_0227996c;
extern int func_ov000_021b6bc8(void *);

void func_ov011_0226111c(void)
{
    Ov000_02279324 *list = &data_ov011_02279324;
    Ov011_0226d06c *work = &data_ov011_0226d06c;

    if (data_ov011_0227996c.unkea < func_ov000_021b6bc8(list)) {
        work->unkc9ea = func_ov000_021b6bc8(list);
        work->unkc9ec = 0;
    } else if (work->unkc9ea >= func_ov000_021b6bc8(list) + 5) {
        work->unkc9ea = func_ov000_021b6bc8(list) + 4;
        work->unkc9ec = 0;
    }
}
