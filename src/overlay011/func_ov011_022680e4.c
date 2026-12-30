#include "game/ov000_object.h"

typedef struct {
    Ov000Object unk0;
    Ov000Object unkdc;
    unsigned char pad1b8[8];
} UnkStruct_0227cf08;

extern UnkStruct_0227cf08 data_ov011_0227cf08[1];
extern void func_ov000_021bb6b4(Ov000Object *obj, unsigned int value);

void func_ov011_022680e4(u32 value) {
    int i;

    for (i = 0; i < sizeof(data_ov011_0227cf08) / sizeof(data_ov011_0227cf08[0]); i++) {
        func_ov000_021bb6b4(&data_ov011_0227cf08[i].unk0, value);
        func_ov000_021bb6b4(&data_ov011_0227cf08[i].unkdc, value);
    }
}
