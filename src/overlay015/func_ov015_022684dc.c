#include "game/ov015_shared.h"
#include <nitro/g2.h>
#include "game/save.h"
#include "game/ov000_curve.h"
#include "game/scene2d.h"

typedef struct {
    u8 x;
    u8 y;
} BytePair;

typedef struct {
    BytePair unk0[3];
} BytePairs;

typedef struct {
    char *unk0[6];
} Strings;

extern const BytePairs data_ov015_0226a110;
extern const Strings data_ov015_0226a1ec;
extern char data_02097575[];
extern const char data_ov015_0226a474[];
extern const char data_ov015_0226a478[];
extern const char data_ov015_0226a47c[];
extern const char data_ov015_0226a480[];

extern int func_02018640(int arg0);
extern int func_020191d8(int arg0);
extern int func_02012c4c(int arg0, int arg1);
extern char *GameText_Get(int id);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern int func_02019154(int arg0);
extern void Text_DrawMixed4bpp(TextState *text, char *string, char *tiles, int x, int y, int size);
extern int func_02000d5c(const char *text, int size);
extern int func_020190d8(int id);
extern int func_02018a04(int arg0, int arg1);
extern void Text_SetSpacing(TextState *text, int advance, int lineHeight);
extern int sprintf(char *dst, const char *fmt, ...);
extern void func_02001698(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern unsigned char *func_02058f7c(unsigned char *dst, const unsigned char *src, unsigned int n);

void func_ov015_022684dc(int flags, int first, int selected, int keep) {
    Ov015_0226ba90 *work = &data_ov015_0226ba90;
    int count;
    int offset;
    char *unknown;
    char *centered;
    int i;

    if (flags & 2) {
        BytePairs sizes = data_ov015_0226a110;
        BytePairs positions = {0};
        Strings names = data_ov015_0226a1ec;
        char *string;
        u32 j;
        char *tiles;
        TextState *text = work->unkac0;
        int id = work->unk610[work->unkBC4_17];

        offset = 0x20;
        func_02018640(id);
        for (j = 0; j < 3; text++, j++) {
            string = 0;
            /* Pointer addition reverses the operands of the tile address calculation. */
            tiles = (char *)(offset + (u32)Vram_GetSubBg0TileBase());

            switch (j) {
            case 0:
                if (func_020191d8(id) == 0) {
                    int title = func_02012c4c(id, 0);

                    Text_Draw(text, title != 0 ? GameText_Get(title + 0x65) : GameText_Get(0x13a), tiles, 0x10, 0x10, 12);
                    string = id == 0 ? data_02097575 : GameText_Get(id + 0x33);
                } else {
                    Text_Draw(text, GameText_Get(0x13a), tiles, 0x10, 0x10, 12);
                    string = GameText_Get(0x13a);
                }
                break;
            case 1: {
                int kind = func_02019154(id);

                if (func_020191d8(id) == 0) {
                    Text_DrawMixed4bpp(text, names.unk0[kind], tiles, positions.unk0[j].x, positions.unk0[j].y, 12);
                } else {
                    int x;

                    unknown = GameText_Get(0x13a);
                    x = positions.unk0[j].x + 0x1e - func_02000d5c(unknown, 12) / 2;
                    if (x < 0) {
                        x = 0;
                    }
                    Text_Draw(text, unknown, tiles, x, positions.unk0[j].y, 12);
                }
                break;
            }
            case 2:
                if (gSave.language == 0) {
                    if (func_020191d8(id) == 0) {
                        string = GameText_Get(func_020190d8(id) + 0xfb);
                    } else {
                        string = GameText_Get(0x13a);
                    }
                } else {
                    int x;

                    centered = GameText_Get(0x13a);
                    if (func_020191d8(id) == 0) {
                        centered = GameText_Get(func_020190d8(id) + 0xfb);
                    }
                    x = 0x26 - func_02000d5c(centered, 12) / 2;
                    if (x < 0) {
                        x = 0;
                    }
                    Text_Draw(text, centered, tiles, x, positions.unk0[j].y, 12);
                }
                break;
            }
            if (string != 0) {
                Text_Draw(text, string, tiles, positions.unk0[j].x, positions.unk0[j].y, 12);
            }
            offset += sizes.unk0[j].x * 32 * sizes.unk0[j].y;
        }
    }
    count = work->unkBCC_0 >= 6 ? 6 : work->unkBCC_0;
    if (flags & 4) {
        char buffer[0x20];
        int value2;
        int value1;
        int id;
        int value0;
        char *tiles;
        TextState *text = &work->unkb5c;

        tiles = (char *)G2_GetBG1CharPtr() + 0x20;
        for (i = 0; i < count; i++) {
            id = work->unk610[i + func_ov000_021b6bc8(&work->scroll)];
            value0 = func_02018a04(id, 0);
            value1 = func_02018a04(id, 1);
            value2 = func_02018a04(id, 2);
            if (value0 >= 99) {
                value0 = 99;
            }
            if (value1 >= 99) {
                value1 = 99;
            }
            if (value2 >= 99) {
                value2 = 99;
            }
            if (gSave.language == 0) {
                Text_SetSpacing(text, 0, 12);
                Text_Draw(text, data_ov015_0226a474, tiles, 0x10, i * 20, 12);
                Text_Draw(text, data_ov015_0226a478, tiles, 0x2c, i * 20, 12);
                Text_Draw(text, data_ov015_0226a47c, tiles, 0x48, i * 20, 12);
                Text_SetSpacing(text, 8, 12);
                sprintf(buffer, data_ov015_0226a480, value0);
                func_02001698(text, buffer, tiles, 0, i * 20, 12);
                sprintf(buffer, data_ov015_0226a480, value1);
                func_02001698(text, buffer, tiles, 0x1c, i * 20, 12);
                sprintf(buffer, data_ov015_0226a480, value2);
                func_02001698(text, buffer, tiles, 0x38, i * 20, 12);
            } else {
                Text_SetSpacing(text, 8, 12);
                sprintf(buffer, data_ov015_0226a480, value0);
                func_02001698(text, buffer, tiles, 12, i * 20, 12);
                sprintf(buffer, data_ov015_0226a480, value1);
                func_02001698(text, buffer, tiles, 0x28, i * 20, 12);
                sprintf(buffer, data_ov015_0226a480, value2);
                func_02001698(text, buffer, tiles, 0x44, i * 20, 12);
            }
        }
    }
    if (flags & 8) {
        char name[0x18];
        char *string;
        char *tiles;
        TextState *text = &work->unkb90;
        int id;

        tiles = (char *)G2_GetBG1CharPtr() + 0x1ba0;
        for (i = 0; i < count; i++) {
            id = work->unk610[i + func_ov000_021b6bc8(&work->scroll)];
            string = id == 0 ? data_02097575 : GameText_Get(id + 0x33);
            func_02018640(id);
            if (func_020191d8(id) != 0) {
                string = GameText_Get(0x13a);
            }
            func_02058f7c((unsigned char *)name, (const unsigned char *)string, 0x10);
            name[0x10] = 0;
            Text_Draw(text, name, tiles, 0, i * 20, 12);
        }
    }
    REG_BG1OFS = 0x1fe0000;
    REG_DB_BG0OFS = 0x1fd0000;
}
