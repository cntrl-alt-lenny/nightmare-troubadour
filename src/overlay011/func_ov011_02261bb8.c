#include "game/ov011_shared.h"

extern char data_ov011_02279324[];
extern Ov011_0227996c data_ov011_0227996c;
extern int func_ov000_021b6bc8(void *);

int func_ov011_02261bb8(void)
{
    return data_ov011_0227996c.unkea - func_ov000_021b6bc8(data_ov011_02279324) + 1;
}
