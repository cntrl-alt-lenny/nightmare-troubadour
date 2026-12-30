#include "game/ov000_object.h"

extern int func_ov000_021b90cc(Ov000Texture *texture);
extern void *func_ov000_021ba7b4(int (*callback)(void *), void *arg);

void *func_ov000_021b90b4(void *arg)
{
    return func_ov000_021ba7b4((int (*)(void *))func_ov000_021b90cc, arg);
}
