#include "game/ov000_object.h"

typedef struct Obj Obj;

extern Obj data_ov011_0226c2ec;
extern void func_ov000_021bb6b4(Ov000Object *obj, int value);

void func_ov011_0225ea6c(int value)
{
    func_ov000_021bb6b4((Ov000Object *)&data_ov011_0226c2ec, value);
}
