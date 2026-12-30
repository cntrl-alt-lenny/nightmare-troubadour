#include "../game/ov000_object.h"
#include "../game/ov000_shared.h"
#include "../game/ov011_shared.h"

extern int func_ov000_021b9140(Ov000Object *obj);
extern int func_ov000_021b9024(Ov000_021bb0d0 *owner);

static inline void UpdateObjects(Ov000Object *objs, u32 count)
{
    u32 i;

    for (i = 0; i < count; i++) {
        func_ov000_021b9140(&objs[i]);
    }
}

void func_ov011_0227be50(void)
{
    Ov011_02279a78 *data = &data_ov011_022908b8;
    u32 i;

    func_ov000_021b9140(&data->unk0);
    UpdateObjects(data->unk108, 4);
    UpdateObjects(data->unk478, 10);
    UpdateObjects(data->unkd10, 4);
    UpdateObjects(data->unk1080, 2);
    UpdateObjects(data->unk1238, 7);
    func_ov000_021b9140(&data->unk183c);
    for (i = 0; i < 3; i++) {
        func_ov000_021b9024(&data->unk1984[i]);
    }
}
