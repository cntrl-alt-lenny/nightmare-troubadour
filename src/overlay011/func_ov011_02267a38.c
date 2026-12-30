#include "game/ov000_object.h"
#include "game/text.h"

#define ARRAY_COUNT(array) (sizeof(array) / sizeof((array)[0]))

typedef struct {
    Ov000Object unk0;
    Ov000Object unkdc;
    Ov000Texture *unk1b8;
    u32 unk1bc_0 : 8;
    u32 unk1bc_8 : 1;
    u32 unk1bc_9 : 23;
} UnkStruct_0227cf08;

typedef struct {
    Ov000Object unk0[4];
    u32 unk370_0 : 1;
    u32 unk370_1 : 4;
    u32 unk370_5 : 4;
    int unk370_9 : 8;
    u32 unk370_17 : 15;
    int unk374;
    int unk378;
    u32 unk37c;
    int unk380;
} UnkStruct_0227d0cc;

typedef struct {
    u8 pad0[0x334];
    u8 unk334;
} UnkStruct_0227d6c8;

typedef struct {
    u8 pad0[0x1840];
    UnkStruct_0227cf08 unk1840[1];
    u8 pad1a00[4];
    UnkStruct_0227d0cc unk1a04;
    u8 pad1d88[0x5a4];
    u32 unk232c_0 : 19;
    u32 unk232c_19 : 8;
    u32 unk232c_27 : 5;
    u8 unk2330;
    u8 pad2331[3];
    u8 unk2334;
} UnkStruct_0227b6c8;

typedef struct {
    u8 unk0[4];
} UnkStruct_0226bfec;

typedef struct {
    u8 unk0[6];
} UnkStruct_0226bff4;

typedef void (*DrawText)(TextState *text, const char *string, char *tiles, int x, int y, int size);

extern UnkStruct_0227d6c8 data_ov011_0227d6c8;
extern UnkStruct_0227cf08 data_ov011_0227cf08[1];
extern UnkStruct_0227b6c8 data_ov011_0227b6c8;
extern const UnkStruct_0226bfec data_ov011_0226bfec;
extern const UnkStruct_0226bff4 data_ov011_0226bff4;

extern unsigned int func_ov011_02269e94(void *self);
extern void func_ov011_022680e4(u32 value);
extern int func_ov011_02268128(void);
extern char *GameText_GetCardAttribute(int id);
extern char *GameText_GetCardType(int id);
extern char *func_02026c94(int id);
extern char *func_02026cbc(int id);
extern char *func_02026ca4(int id);
extern int func_02000d5c(const char *text, int size);
extern unsigned int func_ov000_021bacec(int index);
extern void func_0200125c(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern Ov000Texture *func_ov000_021ba414(int, int, const char *, int, int, int, int, unsigned int, unsigned int, int, DrawText);
extern int func_ov000_021b92ac(Ov000Texture *arg0);
extern Ov000Texture *func_ov000_021ba390(Ov000Object *self);
extern int func_ov011_0225f2c4(Ov000Object *model, int arg1, int index, int arg3);
extern void func_ov000_021bb5c0(Ov000Object *obj, int x, int y);
extern void func_ov000_021bb670(Ov000Object *self, int x, int y);
extern void func_ov000_021bb6b4(Ov000Object *obj, int value);
extern void func_ov000_021bb5d8(Ov000Object *obj, int z);
extern void func_ov000_021ba008(Ov000Object *model, Ov000Texture *texture);
extern int func_ov000_021b90cc(Ov000Texture *texture);
extern void func_ov000_021bb628(Ov000Object *model, int x, int y, int width, int height);
extern void func_ov000_021bb654(Ov000Object *self, int x, int y);
extern void func_ov000_021b9fdc(Ov000Object *obj);
extern void *func_ov000_021b90b4(void *arg);

int func_ov011_02267a38(void) {
    int state = data_ov011_0227d6c8.unk334;
    UnkStruct_0227cf08 *obj = data_ov011_0227cf08;
    UnkStruct_0227b6c8 *ptr = &data_ov011_0227b6c8;

    switch (state) {
    case 1: {
        u32 column = ptr->unk1a04.unk370_5;
        u32 row = ptr->unk1a04.unk370_1;
        char *text;
        int i;

        if (func_ov011_02269e94(&ptr->unk1a04)) {
            func_ov011_022680e4(0);
            break;
        }
        switch (row) {
        case 0:
            break;
        case 1:
            if (column == 0) {
                func_ov011_022680e4(0);
                ptr->unk232c_19 = 0;
                return 1;
            }
            text = GameText_Get(func_ov011_02268128() + 0x11f);
            break;
        case 2:
            if (ptr->unk2330 == 5) {
                UnkStruct_0226bfec ids = data_ov011_0226bfec;

                text = GameText_Get(ids.unk0[column - 1] + 0x120);
            } else {
                if (ptr->unk1a04.unk370_9 == 0) {
                    func_ov011_022680e4(0);
                    ptr->unk232c_19 = 0;
                    return 1;
                }
                switch (ptr->unk1a04.unk370_5 - 1) {
                case 0:
                    text = GameText_GetCardAttribute(func_ov011_02268128());
                    break;
                case 1:
                    text = GameText_GetCardType(func_ov011_02268128());
                    break;
                case 2:
                    text = func_02026c94(func_ov011_02268128());
                    break;
                case 3:
                    text = func_02026cbc(func_ov011_02268128());
                    break;
                }
            }
            break;
        case 3:
        case 4:
            text = func_02026ca4(func_ov011_02268128());
            break;
        }
        if (column == 0) {
            if (row == 0) {
                text = GameText_Get(0x11f);
            } else {
                text = GameText_Get(row + 0x126);
            }
        }
        for (i = 0; i < ARRAY_COUNT(data_ov011_0227cf08); i++) {
            Ov000Texture *texture;
            int width;
            int size;

            ptr->unk1840[i].unk1bc_0 = func_02000d5c(text, 12);
            width = ptr->unk1840[i].unk1bc_0 > 0x80 ? 0x20 : 0x10;
            size = ptr->unk1840[i].unk1bc_0 > 0x80 ? 5 : 4;
            texture = func_ov000_021ba414(size, 1, text, width, 2, 12, 1, func_ov000_021bacec(0), 0x2d28, 0x40, func_0200125c);
            func_ov000_021b92ac(texture);
            obj[i].unk1b8 = texture;
        }
        state++;
        break;
    }
    case 2: {
        UnkStruct_0226bff4 indices = data_ov011_0226bff4;
        int i;

        for (i = 0; i < ARRAY_COUNT(data_ov011_0227cf08); i++, obj++) {
            Ov000Object *frame;
            int x = ptr->unk1a04.unk374 + ptr->unk1a04.unk37c / 2 + 4;
            int y = ptr->unk1a04.unk378 + ptr->unk1a04.unk380 + 0x14;
            Ov000Texture *texture = func_ov000_021ba390(&obj->unk0);
            int index;

            switch (ptr->unk1a04.unk370_1) {
            case 2:
            case 3:
            case 4:
                if (ptr->unk1840[i].unk1bc_0 < 0x44) {
                    index = 0x27;
                } else if (ptr->unk1840[i].unk1bc_0 < 0x5c) {
                    index = 0x25;
                } else {
                    index = 0x26;
                }
                break;
            default:
                index = indices.unk0[ptr->unk1a04.unk370_1];
                break;
            }
            frame = &obj->unkdc;
            if (ptr->unk1a04.unk370_1 == 1) {
                if (ptr->unk1840[i].unk1bc_0 >= 0x24) {
                    index = 0x2a;
                }
                if (ptr->unk1840[i].unk1bc_0 >= 0x34) {
                    index = 0x27;
                }
            }
            func_ov011_0225f2c4(frame, 0, index, 0);
            if (ptr->unk1840[i].unk1bc_0 > 0x74) {
                int width = ptr->unk1840[i].unk1bc_0 + 6;

                if (x + width / 2 + 8 >= 0x100) {
                    x = 0xf8 - width / 2;
                }
                func_ov000_021bb5c0(frame, width << 12, 0x10000);
                func_ov000_021bb670(frame, x << 12, y << 12);
            } else {
                if (x + (obj->unkdc.unk5c >> 13) + 8 >= 0x100) {
                    x = 0xf8 - (obj->unkdc.unk5c >> 13);
                }
                func_ov000_021bb670(frame, x << 12, y << 12);
            }
            func_ov000_021bb6b4(frame, 1);
            func_ov000_021bb5d8(frame, 2);
            func_ov000_021ba008(&obj->unk0, obj->unk1b8);
            if (obj->unk1bc_8) {
                func_ov000_021b90cc(texture);
            }
            if (ptr->unk1840[i].unk1bc_0 > 0x80) {
                func_ov000_021bb628(&obj->unk0, 0, 0, 0x100000, 0x10000);
                func_ov000_021bb5c0(&obj->unk0, 0x100000, 0x10000);
            } else {
                func_ov000_021bb628(&obj->unk0, 0, 0, 0x80000, 0x10000);
                func_ov000_021bb5c0(&obj->unk0, 0x80000, 0x10000);
            }
            func_ov000_021bb654(&obj->unk0, (x - ptr->unk1840[i].unk1bc_0 / 2) << 12, (y - 7) << 12);
            func_ov000_021bb6b4(&obj->unk0, 1);
            func_ov000_021bb5d8(&obj->unk0, 1);
            obj->unk1bc_8 = 1;
        }
        state = 0;
        break;
    }
    case 10: {
        int i;

        for (i = 0; i < ARRAY_COUNT(data_ov011_0227cf08); i++, obj++) {
            Ov000Object *frame = &obj->unkdc;
            Ov000Texture *texture = func_ov000_021ba390(&obj->unk0);

            func_ov000_021b9fdc(&obj->unk0);
            func_ov000_021b9fdc(frame);
            if (texture != 0) {
                func_ov000_021b90b4(texture);
            }
            if (func_ov000_021ba390(frame) != 0) {
                func_ov000_021b90b4(func_ov000_021ba390(frame));
            }
            obj->unk1bc_8 = 0;
        }
        state = 0;
        break;
    }
    default:
        state = 0;
        break;
    }
    ptr->unk2334 = state;
    return 0;
}
