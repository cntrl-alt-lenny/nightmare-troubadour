typedef unsigned int u32;

typedef struct {
    char pad0[0x54];
    void *unk54;
    int *unk58;
    char pad5c[0x58];
    int unkb4;
} Model;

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

extern const UnkStruct_0226bc78 data_ov011_0226bc78;
extern const UnkStruct_0226bc3c data_ov011_0226bc3c;
extern const UnkStruct_0226bc04 data_ov011_0226bc04;

extern int *func_ov011_0225f5bc(int index);
extern void func_ov000_021ba008(Model *model, int *res);
extern void func_ov000_021bb628(Model *model, int x, int y, int width, int height);
/* Defined with (void); it passes r0-r2 on to its callee. */
extern void func_ov000_021bb5c0(Model *model, int width, int height);

int func_ov011_0225f2c4(Model *model, int arg1, int index, int arg3) {
    UnkStruct_0226bc78 rects0 = data_ov011_0226bc78;
    UnkStruct_0226bc3c rects1 = data_ov011_0226bc3c;
    UnkStruct_0226bc04 rects2 = data_ov011_0226bc04;
    TexRect *rects;
    u32 x;
    u32 y;
    u32 column;
    u32 width;
    int *res = func_ov011_0225f5bc(arg1);
    int offsetY = 0;
    int offsetHeight = 0;

    func_ov000_021ba008(model, res);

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

    func_ov000_021bb628(model, x << 12, (y << 12) + offsetY, rects[index].width << 12, rects[index].height << 12);
    func_ov000_021bb5c0(model, rects[index].width << 12, (rects[index].height << 12) + offsetHeight);
    return 1;
}
