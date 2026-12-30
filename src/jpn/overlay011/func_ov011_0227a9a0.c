#include "../game/ov000_object.h"
#include "../game/save.h"
#include "../game/text.h"
#include "../game/object3d.h"
#include "../game/ov000_shared.h"
#include "../game/ov011_shared.h"

typedef void (*DrawText)(TextState *text, const char *string, char *tiles, int x, int y, int size);

extern Ov000Texture *func_ov000_021b81e4(Ov000Object *self);
extern void func_ov000_021b7e30(Ov000Object *obj);
extern unsigned int func_ov000_021b8b40(int index);
extern Ov000Texture *func_ov000_021b8268(int, int, const char *, int, int, int, int, unsigned int, unsigned int, int, DrawText);
extern int func_ov000_021b7100(Ov000Texture *arg0);
extern void func_ov000_021b7f14(Ov000Object *model, Ov000Texture *res);
extern void func_ov000_021b94a8(Ov000Object *self, int x, int y);
extern void func_02038a68(Model *model, int value);
extern void func_020011f4(TextState *text, const char *string, char *tiles, int x, int y, int size);

int func_ov011_0227a9a0(int value) {
    Ov011_02279a78 *data = &data_ov011_0228e6d8;
    Ov000Texture *texture;
    unsigned int first;

    switch (value) {
    case 1:
        texture = func_ov000_021b81e4(&data->unk0);
        func_ov000_021b7e30(&data->unk0);
        if (data->unk104_0) {
            func_ov000_021b6f20(texture);
        }
        Text_SetWidthModeForLanguage(data->unk100);
        first = func_ov000_021b8b40(0);
        texture = func_ov000_021b8268(4, 1, data->unke0, 0x10, 2, 0xc, 1, first,
                                      func_ov000_021b8b40(2), 0x40, func_020011f4);
        func_ov000_021b7100(texture);
        data->unkdc = texture;
        Text_SetWidthModeForLanguage(gSave.language);
        break;
    case 2:
        func_ov000_021b81e4(&data->unk0);
        func_ov000_021b7f14(&data->unk0, data->unkdc);
        func_ov000_021b94a8(&data->unk0, 0x4000, 0x1000);
        func_ov000_021b942c(&data->unk0, data->unk1c30);
        func_ov000_021b9508(&data->unk0, 1);
        func_02038a68(data->unk0.unk54, 0x7fff);
        data->unk104_0 = 1;
        return 1;
    default:
        return 1;
    }
    return 0;
}
