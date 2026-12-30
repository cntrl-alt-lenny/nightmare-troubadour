#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct TextState TextState;
typedef struct CellAnimation CellAnimation;

typedef struct {
    int unk0;
    int unk4;
    char pad8[8];
    CellAnimation *unk10;
} Unk_021c7a10;

typedef struct {
    char pad0[8];
    u16 value;
    u16 total;
    u32 unkC_0 : 17;
    u32 unkC_17 : 9;
    signed int unkC_26 : 4;
} Ov000Curve;

typedef struct {
    int unk0;
    char pad4[0x44];
    int unk48;
    char pad4c[4];
    int unk50;
    char pad54[0x1130];
    int unk1184;
    int unk1188;
    int unk118c;
    int unk1190;
    int unk1194;
    int unk1198[6];
    Ov000Curve unk11b0;
    char pad11c0[0x1980];
    Unk_021c7a10 unk2b40;
} UnkOv022_02267e44;

typedef struct {
    char pad0[4];
    u32 language : 3;
} Struct_02096fa8;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern TextState data_02093df0;
extern Struct_02096fa8 data_02096fa8;

extern int func_ov022_02264c3c(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern void *Vram_GetSubBg1TileBase(void);
extern int func_ov022_02264b38(int row);
extern void Text_SetWidthModeForLanguage(int language);
extern char *func_ov022_02264b94(int row);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern int func_ov022_02264a38(int row);
extern unsigned short *G2S_GetBG1ScrPtr(void);
extern unsigned short *G2S_GetBG0ScrPtr(void);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern int func_ov022_02264ad4(int row);
extern void func_ov022_0225f3e4(Unk_021c7a10 *arg0, void *arg1, int x, int y, int arg4, int frame);
extern u32 func_ov000_021b6cbc(Ov000Curve *bar);
extern void func_ov000_021b6bc0(Ov000Curve *bar, int value);

void func_ov022_0226361c(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    int count = func_ov022_02264c3c();
    int i;
    int row;

    if (count > 6) {
        count = 6;
    }
    if (scene->unk1188 != scene->unk1184) {
        Text_InitArea(&data_02093df0, 16, 2);
        for (i = 0; i < count; i++) {
            row = scene->unk1184 + i;

            if (row < scene->unk1188 || row >= scene->unk1188 + 6) {
                char *tiles;
                int slot = row % 6;

                MI_CpuClearFast(tiles = (char *)Vram_GetSubBg1TileBase() + 0x20 + (slot + 1) * 0x400, 0x400);
                Text_SetWidthModeForLanguage(func_ov022_02264b38(row));
                Text_Draw(&data_02093df0, func_ov022_02264b94(row), tiles, 0, 1, 12);
                scene->unk1198[slot] = func_ov022_02264a38(row);
            }
        }
        Text_SetWidthModeForLanguage(data_02096fa8.language);
        for (i = 0; i < count; i++) {
            u16 *map;
            row = scene->unk1184 + i;

            if (i % 2 == 0) {
                map = G2S_GetBG1ScrPtr() + ((i / 2 + 1) * 5 << 5) + 6;
            } else {
                map = G2S_GetBG0ScrPtr() + (i / 2 * 5 + 7) * 32 + 6;
            }
            Text_WriteMap(&data_02093df0, map, (row % 6 + 1) * 32 + 1, 1);
        }
    }

    for (i = 0; i < count; i++) {
        int row = scene->unk1184 + i;
        int frame = 0;
        int noValue = 0;
        int offset;

        switch (func_ov022_02264ad4(row)) {
        case 0:
            frame = 13;
            noValue = 1;
            break;
        case 4:
            frame = 33;
            noValue = 1;
            break;
        case 1:
            frame = 15;
            break;
        case 2:
            frame = 16;
            break;
        case 3:
            frame = 17;
            break;
        }
        offset = frame == 33 ? 1 : 0;
        func_ov022_0225f3e4(&scene->unk2b40, (void *)2, 0x20 - offset * 2,
                            (frame == 13 ? 1 : 0) + 0x24 + i * 20, 1, frame);
        if (!noValue) {
            int value;

            func_ov022_0225f3e4(&scene->unk2b40, (void *)2, 0xc2, i * 20 + 0x24, 1, 0x13);
            value = scene->unk1198[row % 6];
            if (value >= 100) {
                func_ov022_0225f3e4(&scene->unk2b40, (void *)2, 0xc3, i * 20 + 0x23, 1, value / 100 % 10 + 0x14);
            }
            if (value >= 10) {
                func_ov022_0225f3e4(&scene->unk2b40, (void *)2, 0xc8, i * 20 + 0x23, 1, value / 10 % 10 + 0x14);
            }
            func_ov022_0225f3e4(&scene->unk2b40, (void *)2, 0xcd, i * 20 + 0x23, 1, value % 10 + 0x14);
        }
    }

    if (scene->unk48 > 9 && !(scene->unk0 & 8)) {
        scene->unk50 = 1;
    }
    if (scene->unk50 == 0 && scene->unk118c >= scene->unk1188 && scene->unk118c < scene->unk1188 + 6) {
        int y = (scene->unk118c - scene->unk1188) * 20;
        int frame;
        int top, bottom;

        func_ov022_0225f3e4(&scene->unk2b40, (void *)2, 0x63, y + 0x24, 2, 0x20);
        frame = scene->unk48 != 9 ? 7 : 3;
        top = y + 0x21;
        func_ov022_0225f3e4(&scene->unk2b40, (void *)2, 0x18, top, 1, frame);
        bottom = y + 0x2f;
        func_ov022_0225f3e4(&scene->unk2b40, (void *)2, 0x18, bottom, 1, frame + 1);
        func_ov022_0225f3e4(&scene->unk2b40, (void *)2, 0xdb, top, 1, frame + 2);
        func_ov022_0225f3e4(&scene->unk2b40, (void *)2, 0xdb, bottom, 1, frame + 3);
    }
    if (scene->unk1190 >= 0) {
        func_ov022_0225f3e4(&scene->unk2b40, (void *)2, 0x40, 0xa6, 1, scene->unk1190 + 0x1e);
    } else {
        func_ov022_0225f3e4(&scene->unk2b40, (void *)2, 0x40, 0xa6, 1, 0x23);
    }
    if (func_ov022_02264c3c() > 6) {
        func_ov022_0225f3e4(&scene->unk2b40, (void *)2, 0xef, 0x26, 1, 0x22);
        func_ov022_0225f3e4(&scene->unk2b40, (void *)2, 0xee, (scene->unk11b0.unkC_26 == 1) + 0x16, 1, 0);
        func_ov022_0225f3e4(&scene->unk2b40, (void *)2, 0xee, func_ov000_021b6cbc(&scene->unk11b0), 1, 1);
        func_ov022_0225f3e4(&scene->unk2b40, (void *)2, 0xee, (scene->unk11b0.unkC_26 == 5) + 0x97, 1, 2);
    }
    scene->unk1188 = scene->unk1184;
    func_ov000_021b6bc0(&scene->unk11b0, scene->unk1188);
}
