#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Sprite Sprite;
typedef struct SpriteMatrix SpriteMatrix;
typedef struct SpriteCell SpriteCell;

typedef struct {
    char pad0[0x2c];
    const SpriteCell *cell;
} CellAnimation;

typedef struct {
    char pad0[0xc];
    int y;
    char pad10[0x10];
    u32 cursor : 9;
    u32 startY : 9;
    u32 unk20_18 : 14;
    char pad24[8];
    void *tiles;
} TextState;

typedef struct {
    char pad0[0xc];
    CellAnimation *unkC;
    char pad10[0x64];
    TextState text;
    char padA4[0x88];
    u32 unk12c_0 : 2;
    u32 phase : 8;
    u32 timer : 8;
    u32 textRuns : 1;
    u32 hurry : 1;
    u32 waitsForKey : 1;
    u32 unk12c_21 : 11;
} Story;

typedef struct {
    char pad0[4];
    u32 language : 3;
    u32 unk4_3 : 29;
} Struct_02096fa8;

extern Story data_ov000_0225cf5c;
extern Struct_02096fa8 data_02096fa8;
extern void func_ov000_021c0460(void);
extern void func_ov000_021b7c58(int screen, int first, int second);
extern void func_ov000_021b7ce8(int screen, int first, int second);
extern void Ov000_ShowPlanes(int screen, int planes);
extern void Ov000_HidePlanes(int screen, int planes);
extern int func_02000b40(TextState *text);
extern u32 Text_IsFull(TextState *text);
extern int Text_IsFinished(TextState *text);
extern void func_02005a54(TextState *text, int delay);
extern void func_ov000_021c0a04(void);
extern void NNS_G2dTickCellAnimation(CellAnimation *animation, int step);
extern Sprite *func_0201c010(int engine, const SpriteCell *cell, const int *position, u16 affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);

void func_ov000_021c0134(void)
{
    int typing;
    Story *story = &data_ov000_0225cf5c;
    int phase = story->phase;
    int time = -1;

    func_ov000_021c0460();
    switch (phase) {
    case 1:
        time = 1;
        /* fall through */
    case 3: {
        int x, y;
        time = story->timer + time * 16;
        if (time > 255) {
            time = 255;
        } else if (time < 0) {
            time = 0;
        }
        func_ov000_021b7c58(1, 12, 4);
        func_ov000_021b7ce8(1, 4, 0x33);
        Ov000_ShowPlanes(1, 4);
        x = time >> 1;
        y = ((x * 128 - x * x / 2) * 64) / 8192 - 64;
        *(volatile u32 *)0x4001018 = ((u32)y << 16) & 0x1ff0000;
        *(volatile u32 *)0x400101c = ((u32)y << 16) & 0x1ff0000;
        story->timer = (u8)time;
        if (time == 255) {
            phase++;
        } else if (time == 0) {
            Ov000_HidePlanes(1, 12);
            phase = 0;
        }
        break;
    }
    case 2: {
        TextState *text = &story->text;
        Ov000_ShowPlanes(1, 12);
        func_02000b40(text);
        if (!Text_IsFull(text) && !Text_IsFinished(text)) {
            story->textRuns = 1;
        } else {
            story->textRuns = 0;
        }
        typing = !Text_IsFull(text) && !Text_IsFinished(text);
        if (!typing) {
            story->hurry = 0;
            func_02005a54(text, data_02096fa8.language == 0 ? 5 : 2);
        }
        func_ov000_021c0a04();
        if (story->hurry) {
            if (typing) {
                func_02005a54(text, 0);
            } else if (!Text_IsFinished(text)) {
                MI_CpuClearFast(text->tiles, 0x1880);
                text->cursor = 0;
                text->y = text->startY;
            }
        } else {
            func_02005a54(text, 5);
        }
        if (story->waitsForKey && (Text_IsFull(text) || Text_IsFinished(text))) {
            int position[2];
            CellAnimation *icon;

            position[0] = 231 << 12;
            position[1] = 168 << 12;
            icon = story->unkC;
            NNS_G2dTickCellAnimation(icon, 0x1000);
            func_0201c010(2, icon->cell, position, 0, 0, 0, 17, 0, 0x1f800, 0x400, 0, 0);
        }
        break;
    }
    }
    story->phase = (u8)phase;
}
