#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} UnkRect;

typedef struct {
    UnkRect unk0[4];
} UnkStruct_0226c054;

extern const UnkStruct_0226c054 data_ov011_02282ea0;
extern void func_ov000_021b7f5c(Ov000Object *model, Ov000Texture *res);
extern void func_ov000_021b957c(Ov000Object *model, int x, int y, int width, int height);
extern void func_ov000_021b9514(Ov000Object *model, int width, int height);

void func_ov011_0227fed0(Ov000Object *model, int index) {
    UnkStruct_0226c054 rects = data_ov011_02282ea0;
    int width;
    int height;

    func_ov000_021b7f5c(model, (Ov000Texture *)data_ov011_02294508.unk2b0);
    index--;
    height = rects.unk0[index].unk3 << 12;
    width = rects.unk0[index].unk2 << 12;
    func_ov000_021b957c(model, rects.unk0[index].unk0 << 12, rects.unk0[index].unk1 << 12, width, height);
    func_ov000_021b9514(model, width, height);
}
