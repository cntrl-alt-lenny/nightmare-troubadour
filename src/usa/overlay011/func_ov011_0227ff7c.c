#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} UnkRect;

typedef struct {
    UnkRect unk0[5];
} UnkStruct_0226c078;

extern const UnkStruct_0226c078 data_ov011_02282ec4;
extern void func_ov000_021b7f5c(Ov000Object *model, Ov000Texture *res);
extern void func_ov000_021b957c(Ov000Object *model, int x, int y, int width, int height);
extern void func_ov000_021b9514(Ov000Object *model, int width, int height);
extern int func_ov011_022762e4(Ov000Object *model, int, int, int);

void func_ov011_0227ff7c(Ov000Object *model, unsigned int index, int arg2) {
    UnkStruct_0226c078 rects = data_ov011_02282ec4;
    int width;
    int height;
    Ov011_0227b6c8 *work = &data_ov011_02292508;

    if (arg2 == 0 || index <= 1) {
        func_ov000_021b7f5c(model, work->unk22b0[0]);
        height = rects.unk0[index].unk3 << 12;
        width = rects.unk0[index].unk2 << 12;
        func_ov000_021b957c(model, rects.unk0[index].unk0 << 12, rects.unk0[index].unk1 << 12, width, height);
        func_ov000_021b9514(model, width, height);
        return;
    }
    switch (index) {
    case 2:
    case 4:
        func_ov011_022762e4(model, 0, 0x1f, 0);
        return;
    case 3:
        func_ov011_022762e4(model, 0, 0x20, 0);
        return;
    }
}
