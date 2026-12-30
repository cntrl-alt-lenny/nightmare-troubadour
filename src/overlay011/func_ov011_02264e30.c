#include "game/ov000_object.h"

typedef struct {
    int unk0;
    Ov000Object unk4;
    int unke0;
} Owner;

typedef struct {
    Ov000Object unk0;
    u8 paddc[0x24];
    int unk100;
    u32 unk104_0 : 1;
    u32 unk104_1 : 4;
    u32 unk104_5 : 27;
    Ov000Object unk108[4];
    Ov000Object unk478[10];
    Ov000Object unkd10[4];
    Ov000Object unk1080[2];
    Ov000Object unk1238[7];
    Ov000Object unk183c;
    u8 pad1918[0x6c];
    Owner unk1984[3];
} Ov011_02279a78;

extern Ov011_02279a78 data_ov011_02279a78;
extern int func_ov000_021bb1ec(Ov000Object *obj);
extern int func_ov000_021bb0d0(Owner *owner);

static inline void UpdateObjects(Ov000Object *objs, u32 count)
{
    u32 i;

    for (i = 0; i < count; i++) {
        func_ov000_021bb1ec(&objs[i]);
    }
}

void func_ov011_02264e30(void)
{
    Ov011_02279a78 *data = &data_ov011_02279a78;
    u32 i;

    func_ov000_021bb1ec(&data->unk0);
    UpdateObjects(data->unk108, 4);
    UpdateObjects(data->unk478, 10);
    UpdateObjects(data->unkd10, 4);
    UpdateObjects(data->unk1080, 2);
    UpdateObjects(data->unk1238, 7);
    func_ov000_021bb1ec(&data->unk183c);
    for (i = 0; i < 3; i++) {
        func_ov000_021bb0d0(&data->unk1984[i]);
    }
}
