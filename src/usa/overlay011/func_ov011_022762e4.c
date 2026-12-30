#include "../game/ov000_object.h"

typedef struct {
    u32 x : 9;
    u32 y : 9;
    u32 width : 7;
    u32 height : 7;
} TexRect;

typedef struct {
    TexRect unk0[55];
} UnkStruct_0226bc78;

typedef struct {
    TexRect unk0[7];
} UnkStruct_0226bc3c;

typedef struct {
    TexRect unk0[4];
} UnkStruct_0226bc04;

extern const UnkStruct_0226bc78 data_ov011_02282ab8;
extern const UnkStruct_0226bc3c data_ov011_02282a7c;
extern const UnkStruct_0226bc04 data_ov011_02282a44;

extern Ov000Texture *func_ov011_022765dc(int index);
extern void func_ov000_021b7f5c(Ov000Object *model, Ov000Texture *res);
extern void func_ov000_021b957c(Ov000Object *model, int x, int y, int width, int height);
extern void func_ov000_021b9514(Ov000Object *model, int width, int height);

int func_ov011_022762e4(Ov000Object *model, int arg1, int index, int arg3) {
    UnkStruct_0226bc78 rects0 = data_ov011_02282ab8;
    UnkStruct_0226bc3c rects1 = data_ov011_02282a7c;
    UnkStruct_0226bc04 rects2 = data_ov011_02282a44;
    TexRect *rects;
    u32 x;
    u32 y;
    u32 column;
    u32 width;
    int *res = (int *)func_ov011_022765dc(arg1);
    int offsetY = 0;
    int offsetHeight = 0;

    func_ov000_021b7f5c(model, (Ov000Texture *)res);

    switch (arg1) {
    case 0:
        rects = rects0.unk0;
        y = rects[index].y + arg3 * rects[index].height;
        width = rects[index].width;
        column = y / 256;
        y %= 256;
        x = rects[index].x + width * column;
        switch (index) {
        case 1:
            if (arg3 == -1) {
                x -= 0x10;
                y = (rects[index].y + rects[index].height * 6) % 256;
            }
            break;
        case 3:
            break;
        case 10:
            offsetY = 0x400;
            offsetHeight = -0x800;
            break;
        case 12:
            offsetHeight = offsetY = -0x800;
            break;
        case 0x31:
        case 0x32:
            break;
        }
        break;
    case 1:
        if (arg3 == 0) {
            rects = rects1.unk0;
        } else {
            rects = rects2.unk0;
        }
        switch (index) {
        case 0:
            y = rects[index].y + (arg3 - 1) % 3 * rects[index].height;
            x = rects[index].x + (arg3 - 1) / 3 * rects[index].width;
            break;
        case 1:
            y = rects[index].y + (arg3 - 1) % 4 * rects[index].height;
            x = rects[index].x + (arg3 - 1) / 4 * rects[index].width;
            break;
        case 2:
        case 3:
            y = rects[index].y + (arg3 - 1) * rects[index].height;
            x = rects[index].x;
            break;
        case 4:
        case 5:
        case 6:
            y = rects[index].y + arg3 / 4 * rects[index].height;
            x = rects[index].x + arg3 % 4 * rects[index].width;
            break;
        }
        break;
    }

    func_ov000_021b957c(model, x << 12, (y << 12) + offsetY, rects[index].width << 12, rects[index].height << 12);
    func_ov000_021b9514(model, rects[index].width << 12, (rects[index].height << 12) + offsetHeight);
    return 1;
}
